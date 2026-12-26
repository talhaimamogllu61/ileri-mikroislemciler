// Ödev 4 - Saat, kayan metin ve dahili sıcaklık sensöründen 4 bit ADC değeri
// Talha İmamoğlu - G210100068

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "driverlib/uart.h"
#include "driverlib/pin_map.h"
#include "driverlib/adc.h"

// LCD bağlantıları (Port B)
#define PORT_LCD   GPIO_PORTB_BASE
#define PIN_RS     GPIO_PIN_0
#define PIN_EN     GPIO_PIN_1
#define PIN_VERI   (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

#define SATIR1         0x80
#define SATIR2         0xC0
#define LCD_GENISLIK   16

#define METIN_SINIRI   64
#define KAYMA_BOSLUGU  3        // Kayan metnin sonu ile başı arasındaki boşluk

#define GUN_YARIM_SN   172800UL // Bir gündeki yarım saniye sayısı

// ADC ham değerini 0-15 aralığına çekmek için
#define ADC_TABAN      1750
#define ADC_BOLEN      20
#define ADC_SIRA       3

// Gece yarısından beri geçen yarım saniye sayısı
static volatile uint32_t yarimSaniye = 0;
static volatile bool saatDegisti = false;
static volatile bool kaydirmaVakti = false;

static char metin[METIN_SINIRI + 1] = "TALHA";
static uint8_t kaymaBasi = 0;

// ---------------- Gecikme ----------------

static void gecikmeMs(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

static void gecikmeUs(uint32_t us)
{
    SysCtlDelay((SysCtlClockGet() / 3000000) * us);
}

// ---------------- LCD ----------------

// Üst 4 biti hatta koyup E pinine darbe verir
static void lcdDarbe(uint8_t ustBitler)
{
    GPIOPinWrite(PORT_LCD, PIN_VERI, ustBitler & 0xF0);
    GPIOPinWrite(PORT_LCD, PIN_EN, PIN_EN);
    gecikmeUs(50);
    GPIOPinWrite(PORT_LCD, PIN_EN, 0);
    gecikmeUs(50);
}

// rs = 0 komut, rs = PIN_RS karakter
static void lcdBayt(uint8_t rs, uint8_t bayt)
{
    GPIOPinWrite(PORT_LCD, PIN_RS, rs);
    lcdDarbe(bayt);
    lcdDarbe((uint8_t)(bayt << 4));
    gecikmeUs(100);
}

static void lcdSatirYaz(uint8_t satirAdresi, const char *yazi)
{
    lcdBayt(0, satirAdresi);
    for (; *yazi != '\0'; yazi++)
    {
        lcdBayt(PIN_RS, (uint8_t)*yazi);
    }
}

static void lcdKur(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB))
    {
    }

    GPIOPinTypeGPIOOutput(PORT_LCD, PIN_RS | PIN_EN | PIN_VERI);
    GPIOPinWrite(PORT_LCD, PIN_RS | PIN_EN | PIN_VERI, 0);
    gecikmeMs(20);

    // Başlangıç dizisi
    lcdDarbe(0x30);
    gecikmeMs(5);
    lcdDarbe(0x30);
    gecikmeUs(200);
    lcdDarbe(0x30);
    gecikmeUs(200);
    lcdDarbe(0x20);         // 4 bit mod
    gecikmeUs(100);

    lcdBayt(0, 0x28);       // 4 bit, 2 satır
    lcdBayt(0, 0x0C);       // Ekran açık, imleç kapalı
    lcdBayt(0, 0x06);       // İmleç sağa ilerler
    lcdBayt(0, 0x01);       // Temizle
    gecikmeMs(4);
}

// Alt satırı yazar; 16 karakterden uzun metni her çağrıda bir adım kaydırır
static void metniGoster(void)
{
    char pencere[LCD_GENISLIK + 1];
    uint8_t boy = (uint8_t)strlen(metin);
    uint8_t tur = boy + KAYMA_BOSLUGU;
    bool kayacak = (boy > LCD_GENISLIK);
    uint8_t i;

    for (i = 0; i < LCD_GENISLIK; i++)
    {
        uint8_t k = kayacak ? (uint8_t)((kaymaBasi + i) % tur) : i;
        pencere[i] = (k < boy) ? metin[k] : ' ';
    }
    pencere[LCD_GENISLIK] = '\0';

    if (kayacak)
    {
        kaymaBasi = (kaymaBasi + 1) % tur;
    }

    lcdSatirYaz(SATIR2, pencere);
}

// ---------------- ADC ----------------

static void adcKur(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0))
    {
    }

    // Dahili sıcaklık sensörü, yazılımla tetikleme, 64 örnek ortalaması
    ADCSequenceDisable(ADC0_BASE, ADC_SIRA);
    ADCHardwareOversampleConfigure(ADC0_BASE, 64);
    ADCSequenceConfigure(ADC0_BASE, ADC_SIRA, ADC_TRIGGER_PROCESSOR, 0);
    ADCSequenceStepConfigure(ADC0_BASE, ADC_SIRA, 0,
                             ADC_CTL_TS | ADC_CTL_IE | ADC_CTL_END);
    ADCSequenceEnable(ADC0_BASE, ADC_SIRA);
}

// Sıcaklık sensörünü okuyup 0-15 arası değere çevirir
static uint8_t adc4Bit(void)
{
    uint32_t ham = 0;

    ADCIntClear(ADC0_BASE, ADC_SIRA);
    ADCProcessorTrigger(ADC0_BASE, ADC_SIRA);
    while (!ADCIntStatus(ADC0_BASE, ADC_SIRA, false))
    {
    }
    ADCSequenceDataGet(ADC0_BASE, ADC_SIRA, &ham);

    if (ham <= ADC_TABAN)
    {
        return 0;
    }

    ham = (ham - ADC_TABAN) / ADC_BOLEN;
    return (ham > 15) ? 15 : (uint8_t)ham;
}

// ---------------- Zamanlayıcı ----------------

// 500 ms'de bir çalışır: her seferinde metin kayar, iki seferde bir saat ilerler
static void yarimSaniyeKesmesi(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    kaydirmaVakti = true;
    yarimSaniye = (yarimSaniye + 1) % GUN_YARIM_SN;

    if (yarimSaniye % 2 == 0)
    {
        saatDegisti = true;
    }
}

static void zamanlayiciKur(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0))
    {
    }

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() / 2 - 1);
    TimerIntRegister(TIMER0_BASE, TIMER_A, yarimSaniyeKesmesi);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);
    IntMasterEnable();
    TimerEnable(TIMER0_BASE, TIMER_A);
}

// ---------------- UART ----------------

static void uartKur(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA) ||
           !SysCtlPeripheralReady(SYSCTL_PERIPH_UART0))
    {
    }

    // PA0 = RX, PA1 = TX, 9600 baud, 8N1
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
                        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
                        UART_CONFIG_PAR_NONE);
}

static char uartOku(void)
{
    return (char)UARTCharGet(UART0_BASE);
}

static void uartGonder(const char *yazi)
{
    for (; *yazi != '\0'; yazi++)
    {
        UARTCharPut(UART0_BASE, *yazi);
    }
}

// "14:35:09" biçimindeki 8 karakteri alır
static void saatAl(void)
{
    char g[8];
    uint32_t toplam;
    uint8_t i;

    for (i = 0; i < 8; i++)
    {
        g[i] = uartOku();
    }

    toplam = ((g[0] - '0') * 10 + (g[1] - '0')) * 3600UL
           + ((g[3] - '0') * 10 + (g[4] - '0')) * 60UL
           + ((g[6] - '0') * 10 + (g[7] - '0'));

    yarimSaniye = toplam * 2;
    saatDegisti = true;
}

// Satır sonuna kadar metin alır, sınırdan fazlasını atar
static void metinAl(void)
{
    uint8_t boy = 0;
    char c = uartOku();

    while (c != '\n' && c != '\r')
    {
        if (boy < METIN_SINIRI)
        {
            metin[boy++] = c;
        }
        c = uartOku();
    }

    metin[boy] = '\0';
    kaymaBasi = 0;
    metniGoster();
}

static void uartDinle(void)
{
    if (!UARTCharsAvail(UART0_BASE))
    {
        return;
    }

    switch (uartOku())
    {
        case '#':
            saatAl();
            break;
        case '*':
            metinAl();
            break;
        default:
            break;
    }
}

// Saat ve ADC değerini hem LCD'ye hem bilgisayara yazar
static void durumuBildir(void)
{
    char saatYazi[16];
    char satir[24];
    uint32_t t = yarimSaniye / 2;
    int adc = adc4Bit();

    snprintf(saatYazi, sizeof(saatYazi), "%02d:%02d:%02d",
             (int)(t / 3600), (int)((t / 60) % 60), (int)(t % 60));

    snprintf(satir, sizeof(satir), "%s  ADC:%02d", saatYazi, adc);
    lcdSatirYaz(SATIR1, satir);

    snprintf(satir, sizeof(satir), "%s;%02d\n", saatYazi, adc);
    uartGonder(satir);
}

int main(void)
{
    // 16 MHz kristal + PLL ile 40 MHz
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    lcdKur();
    uartKur();
    adcKur();
    metniGoster();
    zamanlayiciKur();

    while (1)
    {
        uartDinle();

        if (kaydirmaVakti)
        {
            kaydirmaVakti = false;
            if (strlen(metin) > LCD_GENISLIK)
            {
                metniGoster();
            }
        }

        if (saatDegisti)
        {
            saatDegisti = false;
            durumuBildir();
        }
    }
}
