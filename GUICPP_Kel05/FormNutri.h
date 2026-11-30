// Tugas Modul 8 - NutriCek | Kelompok 05 | Shift 1
#pragma once
#include "DataKesehatan.h"
#include <msclr/marshal_cppstd.h>
using namespace std;

namespace NutriCek {
    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Globalization;

    inline string KeStd(String^ s) {
        return msclr::interop::marshal_as<string>(s);
    }
    inline String^ KeNet(const string& s) {
        return gcnew String(s.c_str());
    }
    inline String^ Fmt(double nilai, String^ format) {
        return nilai.ToString(format);
    }

    public ref class FormNutri : public Form
    {
    private:
        DataKesehatan* riwayat;   // array riwayat (maksimal 20 data)
        int jumlah;

        TextBox^ txtNama;
        TextBox^ txtBerat;
        TextBox^ txtTinggi;
        NumericUpDown^ numUsia;
        RadioButton^ rdoPria;
        RadioButton^ rdoWanita;
        ComboBox^ cmbAktivitas;
        Button^ btnHitung;
        Button^ btnReset;
        DataGridView^ dgvRiwayat;
        Label^ lblHasil;
        Label^ lblRata;
        Label^ lblWatermark;

    public:
        FormNutri()
        {
            riwayat = new DataKesehatan[20];
            jumlah = 0;
            BuatTampilan();
        }

        ~FormNutri()
        {
            delete[] riwayat;
        }

    private:
        Label^ BuatLabel(String^ teks, int x, int y)
        {
            Label^ l = gcnew Label();
            l->Text = teks;
            l->Location = Point(x, y);
            l->AutoSize = true;
            this->Controls->Add(l);
            return l;
        }

        TextBox^ BuatTextBox(int x, int y, int w)
        {
            TextBox^ t = gcnew TextBox();
            t->Location = Point(x, y);
            t->Width = w;
            this->Controls->Add(t);
            return t;
        }

        void BuatTampilan()
        {
            this->Text = "NutriCek - Kelompok 05 Shift 1";
            this->ClientSize = System::Drawing::Size(740, 560);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Font = gcnew System::Drawing::Font("Segoe UI", 9.5f);

            BuatLabel("Nama", 20, 23);
            txtNama = BuatTextBox(130, 20, 200);
            BuatLabel("Berat badan (kg)", 20, 58);
            txtBerat = BuatTextBox(130, 55, 100);
            BuatLabel("Tinggi badan (cm)", 20, 93);
            txtTinggi = BuatTextBox(130, 90, 100);

            BuatLabel("Usia (tahun)", 380, 23);
            numUsia = gcnew NumericUpDown();
            numUsia->Location = Point(490, 20);
            numUsia->Width = 70;
            numUsia->Minimum = 10;
            numUsia->Maximum = 100;
            numUsia->Value = 20;
            this->Controls->Add(numUsia);

            BuatLabel("Jenis kelamin", 380, 58);
            rdoPria = gcnew RadioButton();
            rdoPria->Text = "Pria";
            rdoPria->Location = Point(490, 56);
            rdoPria->AutoSize = true;
            rdoPria->Checked = true;
            this->Controls->Add(rdoPria);
            rdoWanita = gcnew RadioButton();
            rdoWanita->Text = "Wanita";
            rdoWanita->Location = Point(550, 56);
            rdoWanita->AutoSize = true;
            this->Controls->Add(rdoWanita);

            BuatLabel("Aktivitas", 380, 93);
            cmbAktivitas = gcnew ComboBox();
            cmbAktivitas->Location = Point(490, 90);
            cmbAktivitas->Width = 220;
            cmbAktivitas->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbAktivitas->Items->Add("Sangat ringan (x1,2)");
            cmbAktivitas->Items->Add("Ringan (x1,375)");
            cmbAktivitas->Items->Add("Sedang (x1,55)");
            cmbAktivitas->Items->Add("Berat (x1,725)");
            cmbAktivitas->SelectedIndex = 0;
            this->Controls->Add(cmbAktivitas);

            btnHitung = gcnew Button();
            btnHitung->Text = "Hitung";
            btnHitung->Location = Point(20, 130);
            btnHitung->Size = System::Drawing::Size(120, 32);
            btnHitung->Click += gcnew EventHandler(this, &FormNutri::btnHitung_Click);
            this->Controls->Add(btnHitung);

            btnReset = gcnew Button();
            btnReset->Text = "Reset";
            btnReset->Location = Point(150, 130);
            btnReset->Size = System::Drawing::Size(120, 32);
            btnReset->Click += gcnew EventHandler(this, &FormNutri::btnReset_Click);
            this->Controls->Add(btnReset);

            lblHasil = BuatLabel("Hasil perhitungan akan tampil di sini.", 20, 175);
            lblHasil->AutoSize = false;
            lblHasil->Size = System::Drawing::Size(700, 70);

            dgvRiwayat = gcnew DataGridView();
            dgvRiwayat->Location = Point(20, 255);
            dgvRiwayat->Size = System::Drawing::Size(700, 230);
            dgvRiwayat->Columns->Add("colNama", "Nama");
            dgvRiwayat->Columns->Add("colBmi", "BMI");
            dgvRiwayat->Columns->Add("colKategori", "Kategori");
            dgvRiwayat->Columns->Add("colKalori", "Kalori harian (kkal)");
            dgvRiwayat->ReadOnly = true;
            dgvRiwayat->AllowUserToAddRows = false;
            dgvRiwayat->RowHeadersVisible = false;
            dgvRiwayat->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->Controls->Add(dgvRiwayat);

            lblRata = BuatLabel("Rata-rata BMI: -", 20, 497);
            lblWatermark = BuatLabel("Kelompok05 Shift1", 560, 530);
            lblWatermark->ForeColor = Color::Gray;
        }

        // function dengan perulangan: rata-rata BMI seluruh riwayat
        double HitungRataRataBMI()
        {
            if (jumlah == 0) return 0;
            double total = 0;
            for (int i = 0; i < jumlah; i++) {
                total += riwayat[i].hitungBMI();
            }
            return total / jumlah;
        }

        // function dengan perulangan: isi tabel dari array riwayat
        void TampilkanRiwayat()
        {
            dgvRiwayat->Rows->Clear();
            for (int i = 0; i < jumlah; i++) {
                cli::array<Object^>^ baris = gcnew cli::array<Object^>(4);
                baris[0] = KeNet(riwayat[i].getNama());
                baris[1] = Fmt(riwayat[i].hitungBMI(), "F1");
                baris[2] = KeNet(riwayat[i].kategoriBMI());
                baris[3] = Fmt(riwayat[i].hitungKalori(), "F0");
                dgvRiwayat->Rows->Add(baris);
            }
            lblRata->Text = "Rata-rata BMI: " + Fmt(HitungRataRataBMI(), "F1");
        }

        void btnHitung_Click(Object^ sender, EventArgs^ e)
        {
            String^ namaText = txtNama->Text->Trim();
            double berat, tinggi;

            if (namaText->Length == 0) {
                MessageBox::Show("Nama wajib diisi!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            if (!Double::TryParse(txtBerat->Text->Replace(",", ".")->Trim(),
                NumberStyles::Float, CultureInfo::InvariantCulture, berat) || berat <= 0) {
                MessageBox::Show("Berat badan harus berupa angka lebih dari 0!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            if (!Double::TryParse(txtTinggi->Text->Replace(",", ".")->Trim(),
                NumberStyles::Float, CultureInfo::InvariantCulture, tinggi) || tinggi <= 0) {
                MessageBox::Show("Tinggi badan harus berupa angka lebih dari 0!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            if (jumlah >= 20) {
                MessageBox::Show("Riwayat penuh (maksimal 20 data)!", "Peringatan",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            DataKesehatan data(KeStd(namaText), berat, tinggi,
                Convert::ToInt32(numUsia->Value), rdoPria->Checked,
                cmbAktivitas->SelectedIndex);
            riwayat[jumlah] = data;
            jumlah++;

            lblHasil->Text = "Nama: " + namaText
                + "\nBMI: " + Fmt(data.hitungBMI(), "F1") + " (" + KeNet(data.kategoriBMI()) + ")"
                + "\nKebutuhan kalori harian: " + Fmt(data.hitungKalori(), "F0") + " kkal";
            TampilkanRiwayat();
        }

        void btnReset_Click(Object^ sender, EventArgs^ e)
        {
            txtNama->Clear();
            txtBerat->Clear();
            txtTinggi->Clear();
            numUsia->Value = 20;
            rdoPria->Checked = true;
            cmbAktivitas->SelectedIndex = 0;
            lblHasil->Text = "Hasil perhitungan akan tampil di sini.";
            txtNama->Focus();
        }
    };
}

