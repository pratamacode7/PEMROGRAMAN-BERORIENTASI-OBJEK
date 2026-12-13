#ifndef PEMBAYARAN_H
#define PEMBAYARAN_H

#include <string>

class Pembayaran {
private:
    std::string idPembayaran;
    std::string idTransaksi;
    long long totalTagihan;
    long long jumlahBayar;
    long long kembalian;
    bool lunas;
    std::string metode;
    std::string waktuBayar;

public:
    Pembayaran(const std::string& idPembayaran,
               const std::string& idTransaksi, long long totalTagihan,
               const std::string& metode = "Tunai",
               const std::string& waktuBayar = "Awal");
    bool prosesPembayaran(long long jumlahBayar);
    void konfirmasiQris();
    void pilihMetode(const std::string& metode);
    void pulihkanData(long long jumlahBayar, long long kembalian,
                      bool lunas);
    void ubahTotalTagihan(long long totalTagihan);
    const std::string& getIdPembayaran() const;
    const std::string& getIdTransaksi() const;
    const std::string& getMetode() const;
    const std::string& getWaktuBayar() const;
    long long getTotalTagihan() const;
    long long getJumlahBayar() const;
    long long getKembalian() const;
    bool getLunas() const;
    void tampilPembayaran() const;
};

#endif
