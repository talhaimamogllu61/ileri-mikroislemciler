using System;
using System.IO.Ports;
using System.Windows.Forms;

namespace TivaSaatKontrol
{
    // Ödev 4 bilgisayar arayüzü - Talha İmamoğlu, G210100068
    public partial class Form1 : Form
    {
        public Form1()
        {
            InitializeComponent();
        }

        private void Form1_Load(object sender, EventArgs e)
        {
            try
            {
                PortuHazirla();
            }
            catch (Exception hata)
            {
                MessageBox.Show("Port açılamadı: " + hata.Message);
            }
        }

        // Saat: # işareti ve HH:mm:ss
        private void btnSaatGonder_Click(object sender, EventArgs e)
        {
            string saat = DateTime.Now.ToString("HH':'mm':'ss");

            if (TivayaGonder("#" + saat))
                txtSaat.Text = saat;
        }

        // Metin: * işareti, metin ve satır sonu
        private void btnMetinGonder_Click(object sender, EventArgs e)
        {
            TivayaGonder("*" + txtMetin.Text + "\n");
        }

        // Tiva'dan gelen satır: HH:mm:ss;ADC
        private void serialPort1_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                string[] alanlar = serialPort1.ReadLine().Trim().Split(';');
                int adc;

                // Yarım gelen paketi atla
                if (alanlar.Length != 2 || !int.TryParse(alanlar[1], out adc))
                    return;

                // Bu olay ayrı bir iş parçacığında çalışır, ekrana Invoke ile yazılır
                Invoke(new Action(() => DegerleriGoster(alanlar[0], adc)));
            }
            catch (Exception)
            {
                // Port veya form kapanırken gelen veri önemsenmez
            }
        }

        private void DegerleriGoster(string saat, int adc)
        {
            string ikilik = Convert.ToString(adc, 2).PadLeft(4, '0');

            labelSaat.Text = "Tiva Saat: " + saat;
            labelAdc.Text = string.Format("ADC (4-bit): {0}  ({1})", adc, ikilik);
        }

        private void PortuHazirla()
        {
            if (!serialPort1.IsOpen)
                serialPort1.Open();
        }

        // Gönderim başarılıysa true döner
        private bool TivayaGonder(string paket)
        {
            try
            {
                PortuHazirla();
                serialPort1.Write(paket);
                return true;
            }
            catch (Exception hata)
            {
                MessageBox.Show("Port hatası: " + hata.Message);
                return false;
            }
        }
    }
}
