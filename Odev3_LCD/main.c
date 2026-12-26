// Odev 3 - Bilgisayardan UART ile gelen saat ve metni LCD'de gosterme
// Talha Imamoglu - G210100068

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"

#ifndef PART_TM4C123GH6PM
#define PART_TM4C123GH6PM
#endif
#include "driverlib/pin_map.h"

// LCD baglantilari (Odev 1 ile ayni)
#define PORT_LCD   GPIO_PORTB_BASE
#define PIN_RS     GPIO_PIN_0
#define PIN_EN     GPIO_PIN_1
#define PIN_VERI   (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define PIN_HEPSI  (PIN_RS | PIN_EN | PIN_VERI)

#define SATIR1        0x80
#define SATIR2        0xC0
#define LCD_GENISLIK  16

#define GUN_SANIYE    86400UL   // 24 * 60 * 60

// Saat, gece yarisindan beri gecen saniye olarak tutulur
static volatile uint32_t gunSaniyesi = 0;
static volatile bool saatDegisti = true;

static char metin[LCD_GENISLIK + 1] = "TALHA";
static bool metinDegisti = true;

static void gecikme(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

// ---------------- LCD ----------------

static void lcdDarbe(uint8_t ustBitler)
{
    GPIOPinWrite(PORT_LCD, PIN_VERI, ustBitler & 0xF0);
    GPIOPinWrite(PORT_LCD, PIN_EN, PIN_EN);
    gecikme(1);
    GPIOPinWrite(PORT_LCD, PIN_EN, 0);
    gecikme(1);
}

// rs = 0 komut, rs = PIN_RS karakter
static void lcdBayt(uint8_t rs, uint8_t bayt)
{
    GPIOPinWrite(PORT_LCD, PIN_RS, rs);
    lcdDarbe(bayt);
    lcdDarbe((uint8_t)(bayt << 4));
    gecikme(1);
}

// Satiri bastan yazar, kalan yerleri boslukla doldurur
static void lcdSatirYaz(uint8_t satirAdresi, const char *yazi)
{
    uint8_t i;

    lcdBayt(0, satirAdresi);
    for (i = 0; i < LCD_GENISLIK; i++)
    {
        lcdBayt(PIN_RS, (*yazi != '\0') ? (uint8_t)*yazi++ : ' ');
    }
}

static void lcdKur(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB))
    {
    }

    GPIOPinTypeGPIOOutput(PORT_LCD, PIN_HEPSI);
    GPIOPinWrite(PORT_LCD, PIN_HEPSI, 0);
    gecikme(50);

    // Baslangic dizisi
    lcdDarbe(0x30);
    gecikme(5);
    lcdDarbe(0x30);
    gecikme(1);
    lcdDarbe(0x30);
    gecikme(1);
    lcdDarbe(0x20);         // 4 bit mod
    gecikme(1);

    lcdBayt(0, 0x28);       // 4 bit, 2 satir, 5x8
    lcdBayt(0, 0x0C);       // Ekran acik, imlec kapali
    lcdBayt(0, 0x06);       // Imlec saga ilerler
    lcdBayt(0, 0x01);       // Temizle
    gecikme(3);
}

// ---------------- Saat ----------------

// Timer0 kesmesi: saniyede bir calisir
static void saniyeKesmesi(void)
{
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);

    gunSaniyesi = (gunSaniyesi + 1) % GUN_SANIYE;
    saatDegisti = true;
}

static void ikiHane(char *hedef, uint32_t sayi)
{
    hedef[0] = (char)('0' + sayi / 10);
    hedef[1] = (char)('0' + sayi % 10);
}

static void saatiGoster(void)
{
    char yazi[9] = "00:00:00";
    uint32_t t = gunSaniyesi;

    ikiHane(&yazi[0], t / 3600);
    ikiHane(&yazi[3], (t / 60) % 60);
    ikiHane(&yazi[6], t % 60);

    lcdSatirYaz(SATIR1, yazi);
}

static void zamanlayiciKur(void)
{
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0))
    {
    }

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
    TimerIntRegister(TIMER0_BASE, TIMER_A, saniyeKesmesi);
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

// "14:35:09" bicimindeki 8 karakteri alir
static void saatAl(void)
{
    char g[8];
    uint8_t i;

    for (i = 0; i < 8; i++)
    {
        g[i] = uartOku();
    }

    gunSaniyesi = ((g[0] - '0') * 10 + (g[1] - '0')) * 3600UL
                + ((g[3] - '0') * 10 + (g[4] - '0')) * 60UL
                + ((g[6] - '0') * 10 + (g[7] - '0'));
    saatDegisti = true;
}

// Satir sonuna kadar metin alir, 16 karakterden fazlasini atar
static void metinAl(void)
{
    uint8_t boy = 0;
    char c = uartOku();

    while (c != '\n' && c != '\r')
    {
        if (boy < LCD_GENISLIK)
        {
            metin[boy++] = c;
        }
        c = uartOku();
    }

    metin[boy] = '\0';
    metinDegisti = true;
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

int main(void)
{
    // 16 MHz kristal + PLL ile 40 MHz
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    lcdKur();
    uartKur();
    zamanlayiciKur();

    while (1)
    {
        uartDinle();

        if (saatDegisti)
        {
            saatDegisti = false;
            saatiGoster();
        }

        if (metinDegisti)
        {
            metinDegisti = false;
            lcdSatirYaz(SATIR2, metin);
        }
    }
}
