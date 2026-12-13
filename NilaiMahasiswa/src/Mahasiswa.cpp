// src/Mahasiswa.cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "../include/Mahasiswa.h"

using namespace std;

vector<Mahasiswa> loadDataMahasiswa() {
    vector<Mahasiswa> daftarMahasiswa;
    ifstream file("data_mahasiswa.csv");
    string baris;

    // Lewati baris pertama (header)
    getline(file, baris);

    while (getline(file, baris)) {
        // Hapus karakter \r (Windows line ending) jika ada
        if (!baris.empty() && baris.back() == '\r')
            baris.pop_back();

        stringstream ss(baris);
        string nim, nama, password, jurusan;

        getline(ss, nim, ',');
        getline(ss, nama, ',');
        getline(ss, password, ',');
        getline(ss, jurusan, ',');

        daftarMahasiswa.push_back(Mahasiswa(nim, nama, password, jurusan));
    }
    file.close();
    return daftarMahasiswa;
}

bool loginMahasiswa(string inputNIM, string inputPass, Mahasiswa &hasilLogin) {
    vector<Mahasiswa> daftar = loadDataMahasiswa();
    
    for (Mahasiswa m : daftar) {
        if (m.nim == inputNIM && m.password == inputPass) {
            hasilLogin = m;
            return true;
        }
    }
    return false;
}