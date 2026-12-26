namespace TivaSaatKontrol
{
    partial class Form1
    {
        /// <summary>
        ///Gerekli tasarımcı değişkeni.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        ///Kullanılan tüm kaynakları temizleyin.
        /// </summary>
        ///<param name="disposing">yönetilen kaynaklar dispose edilmeliyse doğru; aksi halde yanlış.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer üretilen kod

        /// <summary>
        /// Tasarımcı desteği için gerekli metot - bu metodun 
        ///içeriğini kod düzenleyici ile değiştirmeyin.
        /// </summary>
        private void InitializeComponent()
        {
            this.components = new System.ComponentModel.Container();
            this.txtSaat = new System.Windows.Forms.TextBox();
            this.txtMetin = new System.Windows.Forms.TextBox();
            this.btnSaatGonder = new System.Windows.Forms.Button();
            this.serialPort1 = new System.IO.Ports.SerialPort(this.components);
            this.btnMetinGonder = new System.Windows.Forms.Button();
            this.labelSaat = new System.Windows.Forms.Label();
            this.labelAdc = new System.Windows.Forms.Label();
            this.SuspendLayout();
            // 
            // txtSaat
            // 
            this.txtSaat.Location = new System.Drawing.Point(472, 105);
            this.txtSaat.Name = "txtSaat";
            this.txtSaat.Size = new System.Drawing.Size(100, 20);
            this.txtSaat.TabIndex = 0;
            // 
            // txtMetin
            // 
            this.txtMetin.Location = new System.Drawing.Point(571, 155);
            this.txtMetin.Name = "txtMetin";
            this.txtMetin.Size = new System.Drawing.Size(100, 20);
            this.txtMetin.TabIndex = 1;
            // 
            // btnSaatGonder
            // 
            this.btnSaatGonder.Location = new System.Drawing.Point(200, 121);
            this.btnSaatGonder.Name = "btnSaatGonder";
            this.btnSaatGonder.Size = new System.Drawing.Size(111, 23);
            this.btnSaatGonder.TabIndex = 2;
            this.btnSaatGonder.Text = "Saati Gönder";
            this.btnSaatGonder.UseVisualStyleBackColor = true;
            this.btnSaatGonder.Click += new System.EventHandler(this.btnSaatGonder_Click);
            // 
            // serialPort1
            // 
            this.serialPort1.PortName = "COM3";
            this.serialPort1.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(this.serialPort1_DataReceived);
            // 
            // btnMetinGonder
            // 
            this.btnMetinGonder.Location = new System.Drawing.Point(219, 173);
            this.btnMetinGonder.Name = "btnMetinGonder";
            this.btnMetinGonder.Size = new System.Drawing.Size(112, 23);
            this.btnMetinGonder.TabIndex = 3;
            this.btnMetinGonder.Text = "Veri Gönder";
            this.btnMetinGonder.UseVisualStyleBackColor = true;
            this.btnMetinGonder.Click += new System.EventHandler(this.btnMetinGonder_Click);
            // 
            // labelSaat
            // 
            this.labelSaat.AutoSize = true;
            this.labelSaat.Location = new System.Drawing.Point(403, 238);
            this.labelSaat.Name = "labelSaat";
            this.labelSaat.Size = new System.Drawing.Size(35, 13);
            this.labelSaat.TabIndex = 4;
            this.labelSaat.Text = "label1";
            // 
            // labelAdc
            // 
            this.labelAdc.AutoSize = true;
            this.labelAdc.Location = new System.Drawing.Point(536, 265);
            this.labelAdc.Name = "labelAdc";
            this.labelAdc.Size = new System.Drawing.Size(35, 13);
            this.labelAdc.TabIndex = 5;
            this.labelAdc.Text = "label2";
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(800, 450);
            this.Controls.Add(this.labelAdc);
            this.Controls.Add(this.labelSaat);
            this.Controls.Add(this.btnMetinGonder);
            this.Controls.Add(this.btnSaatGonder);
            this.Controls.Add(this.txtMetin);
            this.Controls.Add(this.txtSaat);
            this.Name = "Form1";
            this.Text = "Form1";
            this.Load += new System.EventHandler(this.Form1_Load);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.TextBox txtSaat;
        private System.Windows.Forms.TextBox txtMetin;
        private System.Windows.Forms.Button btnSaatGonder;
        private System.Windows.Forms.Button btnMetinGonder;
        private System.IO.Ports.SerialPort serialPort1;
        private System.Windows.Forms.Label labelSaat;
        private System.Windows.Forms.Label labelAdc;
    }
}

