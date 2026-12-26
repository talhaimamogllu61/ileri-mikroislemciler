# TM4C123GH6PM İleri Mikroişlemciler Uygulamaları

- **Öğrenci:** Talha İmamoğlu
- **Numara:** G210100068
- **Hedef Kart:** TI Tiva C Series LaunchPad (`EK-TM4C123GXL` / `TM4C123GH6PM`)
- **Geliştirme Araçları:** Code Composer Studio (TivaWare DriverLib) ve Visual Studio (C# Windows Forms)

---

## Genel Bakış

Bu çalışma dizini, ARM Cortex-M4F tabanlı **TM4C123GH6PM** mikrodenetleyicisi üzerinde geliştirilen dört gömülü sistem uygulamasını ve seri haberleşme gerektiren uygulamalar için yazılmış iki adet masaüstü kontrol arayüzünü barındırır. Tüm gömülü projelerde sistem saati 16 MHz harici kristal ve PLL üzerinden **40 MHz** olarak yapılandırılmıştır.

```text
ileri-mikroislemciler/
├── Odev1_LCD/                # Karakter LCD sürme ve kayan yazı (CCS)
├── Odev2_LED/                # Buton kontrollü değişken hızlı LED (CCS)
├── Odev3_LCD/                # UART ve Timer0 tabanlı saat/metin ekranı (CCS)
├── Odev3_TivaSaatKontrol/    # Ödev 3 için C# seri port arayüzü (WinForms)
├── Odev4_ADC/                # Dahili sıcaklık ADC okuma + çift yönlü UART (CCS)
└── Odev4_TivaSaatKontrol/    # Ödev 4 için C# izleme ve kontrol arayüzü (WinForms)
```

---

## Ödev Detayları

### 1. Karakter LCD Sürücü ve Kayan Metin (`Odev1_LCD`)
Harici kütüphane kullanılmadan `Port B` üzerinden 4-bit veri yoluyla HD44780 uyumlu 16x2 LCD ekran sürülür:
- Başlangıçta ad-soyad ve öğrenci numarası satırlara ortalanarak yazdırılır.
- İmleç açma/kapama ve ekranı sağa/sola kaydırma komutları sırayla çalıştırılır.
- Alt satırda pencereleme yöntemiyle metin sağdan sola doğru akıcı biçimde kaydırılır.

### 2. Butonlarla Hızı Ayarlanabilir LED (`Odev2_LED`)
LaunchPad üzerindeki `Port F` çevre birimi kullanılarak dahili kırmızı LED (`PF1`) yakılıp söndürülür:
- Varsayılan yanma/sönme süresi `500 ms` olarak başlar; `100 ms` ile `2000 ms` aralığında `100 ms` adımlarla değiştirilebilir.
- `SW1` (`PF4`) süreyi artırırken, donanımsal kilidi (`GPIO_O_LOCK`) açılan `SW2` (`PF0`) süreyi azaltır.
- Buton arklarını (bounce) engellemek için 10 ms periyotlu yazılımsal doğrulama yapısı kullanılmıştır.

### 3. UART Üzerinden Saat Eşitleme ve Mesaj Gösterimi (`Odev3_LCD` & `Odev3_TivaSaatKontrol`)
Bilgisayar arayüzü ile mikrodenetleyici arasında `UART0` üzerinden haberleşme kurulur:
- **Gömülü Taraf (`Odev3_LCD`):** `Timer0A` periyodik kesmesi her saniye tetiklenerek gün içi zamanı ilerletir ve üst satırda `HH:mm:ss` biçiminde gösterir. Seri porttan gelen yeni saat veya metin paketleri kesme/tampon üzerinden ayrıştırılarak alt satıra yansıtılır.
- **Masaüstü Arayüzü (`Odev3_TivaSaatKontrol`):** Bilgisayarın güncel sistem saatini veya kullanıcının girdiği metni seri port üzerinden karta iletir.

### 4. Dahili Sıcaklık Sensörü (ADC) ve Çift Yönlü Telemetri (`Odev4_ADC` & `Odev4_TivaSaatKontrol`)
Üçüncü ödevdeki saat ve metin altyapısı genişletilerek analog veri okuma ve bilgisayara geri bildirim eklenmiştir:
- **Gömülü Taraf (`Odev4_ADC`):** `ADC0` modülü (Sequencer 3) 64x donanımsal ortalama (*hardware oversampling*) ile çip içi sıcaklık sensörünü okur ve sonucu 4-bitlik (`0–15`) bir değere ölçekler. 16 karakteri aşan mesajlar alt satırda otomatik olarak kaydırılır. Her saniye güncel saat ve 4-bit ADC değeri UART üzerinden bilgisayara gönderilir.
- **Masaüstü Arayüzü (`Odev4_TivaSaatKontrol`):** Karttan gelen `HH:mm:ss;ADC` verisini arka plan seri port olayında yakalar; kart saatini ve 4-bitlik ADC değerini hem onluk hem de ikilik (`0000–1111`) tabanda canlı olarak ekranda gösterir.

---

## Pin Eşleşmeleri ve Seri Port Yapısı

- **16x2 LCD (Port B - 4 Bit Mod):**
  - `PB0` → `RS` (Komut / Veri seçimi)
  - `PB1` → `E` (Enable darbesi)
  - `PB4 .. PB7` → `D4 .. D7` veri pinleri (`RW` pini toprağa bağlıdır)
- **Kart Üzeri GPIO (Port F):**
  - `PF1` → Kırmızı LED
  - `PF4` → `SW1` butonu (Dahili pull-up)
  - `PF0` → `SW2` butonu (Kilit açmalı, dahili pull-up)
- **Seri Kanal (`UART0`):**
  - `PA0` (`U0RX`) ve `PA1` (`U0TX`), `9600 baud`, `8-N-1` ayarlarıyla ICDI sanal COM portu üzerinden çalışır.
  - Saat paketi `#HH:mm:ss`, metin paketi `*mesaj\n`, Ödev 4 geri dönüş paketi ise `HH:mm:ss;ADC\n` formatındadır.

---

## Derleme Notları

1. **Gömülü Projeler (CCS):** Code Composer Studio içerisinden `File > Import > CCS Projects` adımıyla istenen ödev klasörü seçilir. TivaWare dizini varsayılan olarak `C:\ti\TivaWare_C_Series-2.2.0.295` yoluna ayarlıdır; farklı bir dizin kullanılıyorsa proje ayarlarındaki *Include* ve *Linker* yolları güncellenmelidir.
2. **Masaüstü Uygulamaları (Visual Studio):** `Odev3_TivaSaatKontrol` veya `Odev4_TivaSaatKontrol` içindeki `.slnx` / `.csproj` dosyası açılarak derlenir. Kartın bilgisayarda aldığı COM port numarası `COM3`'ten farklıysa form üzerindeki `serialPort1` bileşeninden ilgili port seçilmelidir.
