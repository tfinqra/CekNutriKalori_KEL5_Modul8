// Tugas Modul 8 - NutriCek | Kelompok 05 | Shift 01
#pragma once
#include <string>
using namespace std;

class DataKesehatan {
private:
    string nama;
    double berat;      // kilogram
    double tinggi;     // sentimeter
    int usia;          // tahun
    bool pria;
    int aktivitas;     // 0 sampai 3

public:
    DataKesehatan() : berat(0), tinggi(0), usia(0), pria(true), aktivitas(0) {}

    DataKesehatan(string n, double b, double t, int u, bool p, int a)
        : nama(n), berat(b), tinggi(t), usia(u), pria(p), aktivitas(a) {
    }

    string getNama() const { return nama; }

    double hitungBMI() const {
        double meter = tinggi / 100.0;
        return berat / (meter * meter);
    }

    string kategoriBMI() const {
        double bmi = hitungBMI();
        if (bmi < 18.5) return "Berat badan kurang";
        else if (bmi < 25.0) return "Normal";
        else if (bmi < 30.0) return "Berat badan lebih";
        else return "Obesitas";
    }

    double hitungBMR() const {
        double dasar = 10 * berat + 6.25 * tinggi - 5 * usia;
        if (pria) return dasar + 5;
        return dasar - 161;
    }

    double hitungKalori() const {
        double faktor[4] = { 1.2, 1.375, 1.55, 1.725 };
        return hitungBMR() * faktor[aktivitas];
    }
};

