#include "Pelanggan.h"

#include <algorithm>
#include <iostream>

Pelanggan::Pelanggan(const std::string& idPelanggan,
                     const std::string& nama,
                     const std::string& noHP,
                     const std::string& alamat)
    : idPelanggan(idPelanggan), nama(nama), noHP(noHP), alamat(alamat),
      member(false), transaksiSejakDiskon(0), diskonMenungguSelesai(false) {}

const std::string& Pelanggan::getIdPelanggan() const {
    return idPelanggan;
}

const std::string& Pelanggan::getNama() const {
    return nama;
}

const std::string& Pelanggan::getNoHP() const {
    return noHP;
}

const std::string& Pelanggan::getAlamat() const {
    return alamat;
}

bool Pelanggan::getMember() const {
    return member;
}

int Pelanggan::getTransaksiSejakDiskon() const {
    return transaksiSejakDiskon;
}

bool Pelanggan::getDiskonMenungguSelesai() const {
    return diskonMenungguSelesai;
}

void Pelanggan::setStatusMembership(bool memberBaru, int transaksiBaru,
                                    bool diskonMenungguSelesaiBaru) {
    member = memberBaru;
    transaksiSejakDiskon = transaksiBaru;
    diskonMenungguSelesai = diskonMenungguSelesaiBaru;
}

void Pelanggan::tampilData() const {
    std::cout << "  ID pelanggan      : " << idPelanggan << '\n'
              << "  Nama              : " << nama << '\n'
              << "  No. HP            : " << noHP << '\n'
              << "  Alamat            : " << alamat << '\n'
              << "  Membership        : "
              << (member ? "Member" : "Belum member") << '\n'
              << "  Transaksi ke diskon berikutnya: "
              << std::max(0, TRANSAKSI_UNTUK_DISKON_MEMBER -
                                 transaksiSejakDiskon) << '\n'
              << "  Status diskon berikutnya     : "
              << (diskonMenungguSelesai
                      ? "menunggu transaksi diskon diambil"
                      : (member &&
                                 transaksiSejakDiskon >=
                                     TRANSAKSI_UNTUK_DISKON_MEMBER
                             ? "tersedia pada transaksi berikutnya"
                             : "belum tersedia")) << '\n';
}
