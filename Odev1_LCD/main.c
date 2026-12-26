// Odev 1 - 16x2 LCD'ye ad soyad ve numara yazdirma, kayan yazi
// Talha Imamoglu - G210100068

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

// LCD baglantilari (Port B)
#define PORT_LCD    GPIO_PORTB_BASE
#define PIN_RS      GPIO_PIN_0
#define PIN_EN      GPIO_PIN_1
#define PIN_VERI    (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)
#define PIN_HEPSI   (PIN_RS | PIN_EN | PIN_VERI)

// Sik kullanilan LCD komutlari
#define KMT_TEMIZLE      0x01
#define KMT_BASA_DON     0x02
#define KMT_GIRIS_MODU   0x06
#define KMT_IMLEC_KAPALI 0x0C
#define KMT_IMLEC_ACIK   0x0E
#define KMT_SOLA_KAYDIR  0x18
#define KMT_SAGA_KAYDIR  0x1C
#define KMT_4BIT_2SATIR  0x28
#define KMT_SATIR1       0x80
#define KMT_SATIR2       0xC0

#define LCD_GENISLIK     16
#define KAYMA_HIZI_MS    200

// LCD Turkce harfleri gostermedigi icin ASCII yazildi
static const char adSoyad[]   = "TALHA IMAMOGLU";
static const char ogrenciNo[] = "G210100068";
static const char kayanYazi[] = "MERHABALAR";

static void gecikme(uint32_t ms)
{
    SysCtlDelay((SysCtlClockGet() / 3000) * ms);
}

// Ust 4 biti hatta koyup E pinine darbe verir
static void lcdDarbe(uint8_t ustBitler)
{
    GPIOPinWrite(PORT_LCD, PIN_VERI, ustBitler & 0xF0);
    GPIOPinWrite(PORT_LCD, PIN_EN, PIN_EN);
    gecikme(1);
    GPIOPinWrite(PORT_LCD, PIN_EN, 0);
    gecikme(1);
}

// Bir bayti iki parca halinde gonderir
// rs = 0 ise komut, rs = PIN_RS ise karakter
static void lcdBayt(uint8_t rs, uint8_t bayt)
{
    GPIOPinWrite(PORT_LCD, PIN_RS, rs);
    lcdDarbe(bayt);
    lcdDarbe((uint8_t)(bayt << 4));
    gecikme(1);
}

static void lcdKomut(uint8_t komut)
{
    lcdBayt(0, komut);

    // Bu iki komut digerlerinden uzun surer
    if (komut == KMT_TEMIZLE || komut == KMT_BASA_DON)
    {
        gecikme(1);
    }
}

// Metnin en fazla ilk 16 karakterini yazar
static void lcdMetin(const char *metin)
{
    uint8_t i;

    for (i = 0; i < LCD_GENISLIK && metin[i] != '\0'; i++)
    {
        lcdBayt(PIN_RS, (uint8_t)metin[i]);
    }
}

static void lcdKur(void)
{
    static const uint8_t ayarlar[] = {
        KMT_4BIT_2SATIR, KMT_IMLEC_KAPALI, KMT_GIRIS_MODU, KMT_TEMIZLE
    };
    uint8_t i;

    gecikme(20);
    GPIOPinWrite(PORT_LCD, PIN_RS | PIN_EN, 0);

    // LCD'yi bilinen duruma getirmek icin 3 kez 0x30
    for (i = 0; i < 3; i++)
    {
        lcdDarbe(0x30);
        gecikme(5);
    }

    // 4 bit moda gec
    lcdDarbe(0x20);
    gecikme(2);

    for (i = 0; i < sizeof(ayarlar); i++)
    {
        lcdKomut(ayarlar[i]);
    }
}

// Metni verilen satirin ortasina yazar
static void satirOrtala(uint8_t satirAdresi, const char *metin)
{
    size_t boy = strlen(metin);
    uint8_t bosluk = 0;

    if (boy < LCD_GENISLIK)
    {
        bosluk = (uint8_t)((LCD_GENISLIK - boy) / 2);
    }

    lcdKomut(satirAdresi + bosluk);
    lcdMetin(metin);
}

// Metni ikinci satirda sagdan sola gecirir
static void yaziyiKaydir(const char *metin)
{
    char pencere[LCD_GENISLIK + 1];
    int boy = (int)strlen(metin);
    int adim;
    int i;

    pencere[LCD_GENISLIK] = '\0';

    // adim: ekrana simdiye kadar giren karakter sayisi
    for (adim = 0; adim <= LCD_GENISLIK + boy; adim++)
    {
        for (i = 0; i < LCD_GENISLIK; i++)
        {
            int k = i + adim - LCD_GENISLIK;
            pencere[i] = (k >= 0 && k < boy) ? metin[k] : ' ';
        }

        lcdKomut(KMT_SATIR2);
        lcdMetin(pencere);
        gecikme(KAYMA_HIZI_MS);
    }
}

// Imlec ve ekran kaydirma komutlarini sirayla dener
static void komutGosterisi(void)
{
    static const uint8_t sira[] = {
        KMT_IMLEC_ACIK, KMT_IMLEC_KAPALI, KMT_SOLA_KAYDIR, KMT_SAGA_KAYDIR
    };
    uint8_t i;

    for (i = 0; i < sizeof(sira); i++)
    {
        lcdKomut(sira[i]);
        gecikme(250);
    }
}

static void donanimKur(void)
{
    // 16 MHz kristal + PLL ile 40 MHz
    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB))
    {
    }

    GPIOPinTypeGPIOOutput(PORT_LCD, PIN_HEPSI);
    GPIOPinWrite(PORT_LCD, PIN_HEPSI, 0);
}

int main(void)
{
    donanimKur();
    lcdKur();

    while (1)
    {
        // Ad soyad ve numara 2 saniye sabit kalir
        lcdKomut(KMT_TEMIZLE);
        satirOrtala(KMT_SATIR1, adSoyad);
        satirOrtala(KMT_SATIR2, ogrenciNo);
        gecikme(2000);

        komutGosterisi();

        lcdKomut(KMT_TEMIZLE);
        yaziyiKaydir(kayanYazi);
    }
}
