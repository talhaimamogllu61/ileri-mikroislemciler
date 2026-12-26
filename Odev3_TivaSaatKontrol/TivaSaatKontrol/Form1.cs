using System;
using System.Windows.Forms;

namespace TivaSaatKontrol
{
    // Ödev 3 bilgisayar arayüzü - Talha İmamoğlu, G210100068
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
