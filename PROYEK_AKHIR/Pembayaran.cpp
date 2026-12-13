#include "Pembayaran.h"

#include <algorithm>
#include <iostream>

Pembayaran::Pembayaran(const std::string& idPembayaran,
                       const std::string& idTransaksi,
                       long long totalTagihan,
                       const std::string& metode,
                       const std::string& waktuBayar)
    : idPembayaran(idPembayaran),
      idTransaksi(idTransaksi),
      totalTagihan(totalTagihan),
      jumlahBayar(0),
      kembalian(0),
      lunas(false),
      metode(metode),
      waktuBayar(waktuBayar) {}

bool Pembayaran::prosesPembayaran(long long jumlahBayarBaru) {
    if (jumlahBayarBaru < totalTagihan) {
        return false;
    }
    jumlahBayar = jumlahBayarBaru;
    kembalian = jumlahBayar - totalTagihan;
    lunas = true;
    return true;
}

void Pembayaran::konfirmasiQris() {
    if (metode == "QRIS" && !lunas) {
        jumlahBayar = totalTagihan;
        kembalian = 0;
        lunas = true;
    }
}

void Pembayaran::pilihMetode(const std::string& metodeBaru) {
    if (!lunas && waktuBayar == "Akhir" &&
        (metodeBaru == "Tunai" || metodeBaru == "QRIS")) {
        metode = metodeBaru;
    }
}

void Pembayaran::pulihkanData(long long jumlahBayarBaru,
                              long long kembalianBaru, bool lunasBaru) {
    jumlahBayar = jumlahBayarBaru;
    kembalian = kembalianBaru;
    lunas = lunasBaru;
}

void Pembayaran::ubahTotalTagihan(long long totalTagihanBaru) {
    totalTagihan = totalTagihanBaru;
    if (lunas) {
        kembalian = std::max(0LL, jumlahBayar - totalTagihan);
    }
}

const std::string& Pembayaran::getIdPembayaran() const { return idPembayaran; }
const std::string& Pembayaran::getIdTransaksi() const { return idTransaksi; }
const std::string& Pembayaran::getMetode() const { return metode; }
const std::string& Pembayaran::getWaktuBayar() const { return waktuBayar; }
long long Pembayaran::getTotalTagihan() const { return totalTagihan; }
long long Pembayaran::getJumlahBayar() const { return jumlahBayar; }
long long Pembayaran::getKembalian() const { return kembalian; }
bool Pembayaran::getLunas() const { return lunas; }

void Pembayaran::tampilPembayaran() const {
    std::cout << "\n  RINCIAN PEMBAYARAN\n"
              << "  ID pembayaran    : " << idPembayaran << '\n'
              << "  Total tagihan    : Rp " << totalTagihan << '\n'
              << "  Metode           : " << metode << '\n'
              << "  Waktu bayar      : " << waktuBayar << '\n'
              << "  Pembayaran       : ";
    if (lunas) {
        std::cout << "Rp "
                  << (metode == "QRIS" ? totalTagihan : jumlahBayar) << '\n';
    } else {
        std::cout << (metode == "QRIS"
                          ? "Menunggu konfirmasi QRIS\n"
                          : "Belum dibayar\n");
    }
    if (metode == "Tunai") {
        std::cout << "  Kembalian        : Rp " << kembalian << '\n';
    } else if (metode == "QRIS") {
        std::cout << "  Kembalian        : Tidak ada (non-tunai)\n";
    }
    std::cout << "  Status           : " << (lunas ? "LUNAS" : "BELUM LUNAS")
              << '\n';
}
