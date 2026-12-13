// src/KHS.cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include "../include/KHS.h"
#include "../include/MataKuliah.h"
#include "../include/NilaiMK.h"

using namespace std;

// Fungsi untuk membersihkan baris dari \r dan BOM
string bersihkanBaris(string baris) {
    // Hapus BOM UTF-8 di awal (ef bb bf)
    if (baris.size() >= 3 && 
        (unsigned char)baris[0] == 0xEF &&
        (unsigned char)baris[1] == 0xBB &&
        (unsigned char)baris[2] == 0xBF) {
        baris.erase(0, 3);
    }
    // Hapus \r di akhir (Windows line ending)
    if (!baris.empty() && baris.back() == '\r')
        baris.pop_back();
    return baris;
}

void cetakKHS(string nim, int semester) {
    vector<MataKuliah> daftarMK = loadDataMataKuliah();
    ifstream fileNilai("data_nilai.csv");
    string baris;

    double totalBobot = 0;
    int totalSKS = 0;
    bool adaData = false;

    cout << "\n============================================" << endl;
    cout << "         KARTU HASIL STUDI (KHS)" << endl;
    cout << "         NIM      : " << nim << endl;
    cout << "         Semester : " << semester << endl;
    cout << "============================================" << endl;
    cout << left << setw(10) << "Kode" 
         << setw(30) << "Mata Kuliah" 
         << setw(5)  << "SKS" 
         << setw(8)  << "Nilai" 
         << setw(8)  << "Bobot" << endl;
    cout << string(61, '-') << endl;

    getline(fileNilai, baris); // Lewati header

    while (getline(fileNilai, baris)) {
        baris = bersihkanBaris(baris);
        if (baris.empty()) continue;

        stringstream ss(baris);
        string nMim, kode, nilaiStr, semStr;

        getline(ss, nMim, ',');
        getline(ss, kode, ',');
        getline(ss, nilaiStr, ',');
        getline(ss, semStr, ',');

        if (nMim == nim && stoi(semStr) == semester) {
            NilaiMK n(nMim, kode, stod(nilaiStr), stoi(semStr));
            
            string namaMK = "-";
            int sks = 0;
            for (MataKuliah mk : daftarMK) {
                if (mk.kodeMK == kode) {
                    namaMK = mk.namaMK;
                    sks = mk.sks;
                    break;
                }
            }

            cout << left << setw(10) << kode 
                 << setw(30) << namaMK 
                 << setw(5)  << sks 
                 << setw(8)  << n.getNilaiHuruf() 
                 << setw(8)  << fixed << setprecision(1) << n.getBobot() << endl;

            totalBobot += (sks * n.getBobot());
            totalSKS += sks;
            adaData = true;
        }
    }
    fileNilai.close();

    cout << string(61, '-') << endl;
    if (adaData) {
        double ip = (totalSKS > 0) ? (totalBobot / totalSKS) : 0;
        cout << "Total SKS    : " << totalSKS << endl;
        cout << "IP Semester  : " << fixed << setprecision(2) << ip << endl;
    } else {
        cout << "Belum ada nilai untuk semester ini." << endl;
    }
    cout << "============================================" << endl;
}