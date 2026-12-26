# İleri Mikroişlemciler Dönem Ödevleri

**Hazırlayan:** Talha İmamoğlu  
**Öğrenci No:** G210100068  
**Platform:** Texas Instruments Tiva C Series `TM4C123GH6PM` (Code Composer Studio / TivaWare) & C# Windows Forms (Visual Studio)

Bu depo, İleri Mikroişlemciler dersi kapsamında **Tiva C Serisi TM4C123GH6PM** geliştirme kartı ve **C# Windows Forms** masaüstü arayüzleri kullanılarak geliştirilen ödev projelerini içermektedir.

---

## Proje Klasörleri ve İçerikleri

| Klasör | Konu ve Açıklama | Kullanılan Ortam |
|---|---|---|
| `Odev1_LCD` | **16x2 Karakter LCD Uygulaması:** 4-bit modda sürülen LCD ekranda ad-soyad ve öğrenci numarasının ortalanarak gösterilmesi, imleç/ekran kontrol komutları ve kayan yazı uygulaması. | Code Composer Studio |
| `Odev2_LED` | **GPIO ve Kesme/Buton Kontrollü LED Uygulaması:** Kart üzerindeki dahili kırmızı LED'in yanıp sönme (blink) hızının `SW1` ve `SW2` butonları ile kademeli olarak değiştirilmesi. | Code Composer Studio |
| `Odev3_LCD` | **UART Seri Haberleşmeli Saat ve Metin Gösterimi:** Bilgisayardan UART üzerinden gönderilen başlangıç saati ve metin mesajlarının Tiva üzerinde işlenerek 16x2 LCD ekranda gerçek zamanlı gösterilmesi. | Code Composer Studio + Visual Studio |
| `Odev3_TivaSaatKontrol` | **Ödev 3 Bilgisayar Arayüzü (C# WinForms):** Seri port (`UART`) üzerinden Tiva kartına güncel saat (`#HH:mm:ss`) ve özel metin (`*metin`) gönderen masaüstü kontrol arayüzü. | Visual Studio |
| `Odev4_ADC` | **ADC Sıcaklık/Veri Okuma ve Çift Yönlü UART Haberleşmesi:** Saat ve kayan metin gösterimine ek olarak dahili sıcaklık sensöründen ADC okuması yapılması ve saat ile 4-bit ADC verisinin saniyede bir bilgisayara geri gönderilmesi. | Code Composer Studio + Visual Studio |
| `Odev4_TivaSaatKontrol` | **Ödev 4 Bilgisayar Arayüzü (C# WinForms):** Tiva kartına saat ve metin gönderen, aynı zamanda karttan gelen gerçek zamanlı saat ve ADC sensör değerlerini (`HH:mm:ss;ADC`) ekranda izleyen arayüz. | Visual Studio |

---

## Donanım Bağlantıları

### 16x2 LCD (4-Bit Mod)

| LCD Pini | Tiva TM4C123GH6PM Pini | Açıklama |
|---|---|---|
| `RS` | `PB0` | Register Select (Komut / Veri seçimi) |
| `E` | `PB1` | Enable (Tetikleme pini) |
| `D4 - D7` | `PB4 - PB7` | 4-bit veri hattı |
| `RW` | `GND` | Yazma modu |

### Seri Haberleşme (UART)
- **Modül:** `UART0` (`PA0`: RX, `PA1`: TX — USB üzerinden sanal COM port)
- **Baud Rate:** `9600` (8 veri biti, 1 stop biti, eşlik biti yok — `8N1`)

---

## Seri Haberleşme Protokolü

| Yön | Veri Biçimi | Örnek | Açıklama |
|---|---|---|---|
| Bilgisayar → Tiva (Saat) | `#HH:mm:ss` | `#14:35:09` | Kart üzerindeki saati eşitler |
| Bilgisayar → Tiva (Metin) | `*metin\n` | `*Merhaba\n` | LCD alt satırda gösterilecek metni günceller |
| Tiva → Bilgisayar (Ödev 4) | `HH:mm:ss;ADC\n` | `14:35:09;07\n` | Güncel saat ve okunan ADC değerini arayüze bildirir |

---

## Kurulum ve Çalıştırma

1. **Code Composer Studio (CCS):**
   - `File > Import > CCS Projects` menüsünden ilgili ödev klasörünü (`Odev1_LCD`, `Odev2_LED`, `Odev3_LCD`, `Odev4_ADC`) içe aktarın.
   - TivaWare kütüphane yolu projelerde `C:\ti\TivaWare_C_Series-2.2.0.295` olarak tanımlıdır; bilgisayarınızdaki kurulum yolu farklıysa proje özelliklerinden (*Include Options* ve *File Search Path*) güncelleyin.
   - Projeyi derleyip (**Build**) **Debug / Flash** ile TM4C123GH6PM kartına yükleyin.
2. **Visual Studio (C# Arayüzleri):**
   - Ödev 3 ve Ödev 4 için ilgili `Odev3_TivaSaatKontrol` veya `Odev4_TivaSaatKontrol` klasöründeki `TivaSaatKontrol.slnx` (veya `.csproj`) dosyasını Visual Studio ile açın.
   - Varsayılan seri port `COM3` olarak ayarlanmıştır; Aygıt Yöneticisi'nde görünen Tiva sanal COM portuna göre gerekirse port adını güncelleyip uygulamayı başlatın.
