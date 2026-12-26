// Odev 2 - Kirmizi LED'i yakip sondurme, sureyi SW1 / SW2 ile degistirme
// Talha Imamoglu - G210100068

#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

// Port F pinleri
#define PORT_F      GPIO_PORTF_BASE
#define PIN_LED     GPIO_PIN_1      // Kirmizi LED
#define PIN_ARTIR   GPIO_PIN_4      // SW1
#define PIN_AZALT   GPIO_PIN_0      // SW2

// Yanma/sonme suresi (ms)
#define SURE_ILK    500
#define SURE_ALT    100
#define SURE_UST    2000
#define SURE_ADIM   100

// Butonlar 10 ms'de bir okunur, 2 okuma ayniysa kabul edilir
#define OKUMA_MS    10
#define OKUMA_ADET  2

// Bir butonun ark onleme bilgisi (true = basili)
typedef struct
{
    uint8_t pin;
    bool    sonOkunan;
    bool    basili;
    uint8_t ayniSayisi;
} Buton;

static Buton artir = { PIN_ARTIR, false, false, 0 };
static Buton azalt = { PIN_AZALT, false, false, 0 };

static uint32_t sure = SURE_ILK;

static void gecikme(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

// Butona yeni basildiysa bir kez true dondurur
static bool yeniBasildi(Buton *b)
{
    // Pull-up oldugu icin basili buton 0 okunur
    bool okunan = (GPIOPinRead(PORT_F, b->pin) == 0);

    if (okunan != b->sonOkunan)
    {
        // Durum degisti, saymaya bastan basla
        b->sonOkunan = okunan;
        b->ayniSayisi = 0;
        return false;
    }

    if (okunan == b->basili)
    {
        return false;
    }

    b->ayniSayisi++;
    if (b->ayniSayisi < OKUMA_ADET)
    {
        return false;
    }

    b->basili = okunan;
    return okunan;
}

static void sureyiAyarla(void)
{
    if (yeniBasildi(&artir) && sure < SURE_UST)
    {
        sure += SURE_ADIM;
    }

    if (yeniBasildi(&azalt) && sure > SURE_ALT)
    {
        sure -= SURE_ADIM;
    }
}

// LED'i istenen duruma getirir ve sure bitene kadar butonlari dinler
static void ledTut(uint8_t durum)
{
    // Sure degisirse yeni deger bir sonraki yarida gecerli olur
    uint32_t kalan = sure;

    GPIOPinWrite(PORT_F, PIN_LED, durum);

    while (kalan > 0)
    {
        uint32_t parca = (kalan < OKUMA_MS) ? kalan : OKUMA_MS;

        gecikme(parca);
        sureyiAyarla();
        kalan -= parca;
    }
}

static void donanimKur(void)
{
    // 16 MHz kristal + PLL ile 40 MHz
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF))
    {
    }

    // PF0 (SW2) kilitli gelir, kullanmadan once acilir
    HWREG(PORT_F + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(PORT_F + GPIO_O_CR) |= PIN_AZALT;
    HWREG(PORT_F + GPIO_O_LOCK) = 0;

    GPIOPinTypeGPIOInput(PORT_F, PIN_ARTIR | PIN_AZALT);
    GPIOPadConfigSet(PORT_F, PIN_ARTIR | PIN_AZALT,
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    GPIOPinTypeGPIOOutput(PORT_F, PIN_LED);
    GPIOPinWrite(PORT_F, PIN_LED, 0);
}

int main(void)
{
    donanimKur();

    while (1)
    {
        ledTut(PIN_LED);
        ledTut(0);
    }
}
