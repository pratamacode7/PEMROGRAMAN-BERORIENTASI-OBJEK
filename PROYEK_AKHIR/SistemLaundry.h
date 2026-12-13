#ifndef SISTEM_LAUNDRY_H
#define SISTEM_LAUNDRY_H

#include "Komplain.h"
#include "Layanan.h"
#include "Pembayaran.h"
#include "Struk.h"
#include "Transaksi.h"

#include <string>
#include <vector>

class SistemLaundry {
private:
    struct ArsipBarang {
        std::string idTransaksi;
        std::string namaBarang;
        int jumlah;
    };

    std::vector<Pelanggan> daftarPelanggan;
    std::vector<Transaksi> daftarTransaksi;
    std::vector<Pembayaran> daftarPembayaran;
    std::vector<Komplain> daftarKomplain;
    std::vector<ArsipBarang> arsipBarang;
    CuciKering cuciKering;
    CuciSetrika cuciSetrika;
    Express express;
    int counterPelanggan;
    int counterTransaksi;
    int counterPembayaran;
    int counterKomplain;

    std::string buatId(const std::string& awalan, int nomor) const;
    std::string tanggalHariIni() const;
    Pelanggan* cariPelanggan(const std::string& id);
    Transaksi* cariTransaksi(const std::string& id);
    const Transaksi* cariTransaksi(const std::string& id) const;
    Pembayaran* cariPembayaran(const std::string& idTransaksi);
    const Pembayaran* cariPembayaran(const std::string& idTransaksi) const;
    Komplain* cariKomplain(const std::string& id);
    void muatData();
    bool simpanData() const;
    void menuPelanggan();
    void tambahPelanggan();
    void tampilDaftarPelanggan() const;
    void buatTransaksi();
    void tampilDaftarTransaksi() const;
    void cariTransaksiMenu() const;
    void ubahStatusLaundry();
    void menuPengambilan();
    void menuArsipBarang();
    void tambahArsipBarang();
    void tampilArsipBarang() const;
    void menuKomplain();
    void buatKomplain();
    void selesaikanKomplain();
    void tampilDaftarKomplain() const;
    void tampilLaporan() const;

public:
    SistemLaundry();
    void jalankan();
    void menuUtama() const;
};

#endif
