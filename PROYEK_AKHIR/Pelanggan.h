#ifndef PELANGGAN_H
#define PELANGGAN_H

#include <string>

inline constexpr int TRANSAKSI_UNTUK_DISKON_MEMBER = 3;

class Pelanggan {
private:
    std::string idPelanggan;
    std::string nama;
    std::string noHP;
    std::string alamat;
    bool member;
    int transaksiSejakDiskon;
    bool diskonMenungguSelesai;

public:
    Pelanggan(const std::string& idPelanggan, const std::string& nama,
              const std::string& noHP, const std::string& alamat);

    const std::string& getIdPelanggan() const;
    const std::string& getNama() const;
    const std::string& getNoHP() const;
    const std::string& getAlamat() const;
    bool getMember() const;
    int getTransaksiSejakDiskon() const;
    bool getDiskonMenungguSelesai() const;
    void setStatusMembership(bool member, int transaksiSejakDiskon,
                             bool diskonMenungguSelesai = false);
    void tampilData() const;
};

#endif
