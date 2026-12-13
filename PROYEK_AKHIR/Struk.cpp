#include "Struk.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>

namespace {
void tulisIsiStruk(std::ostream& output, const Transaksi& transaksi,
                   const Pembayaran& pembayaran, const std::string& nomorStruk) {
    const Pelanggan& pelanggan = transaksi.getPelanggan();
    output << "========================================\n"
           << "             LAUNDRY\n"
           << "========================================\n"
           << "Nomor struk     : " << nomorStruk << '\n'
           << "ID transaksi    : " << transaksi.getIdTransaksi() << '\n'
           << "Tanggal         : " << transaksi.getTanggalTransaksi() << '\n'
           << "Nama pelanggan  : " << pelanggan.getNama() << '\n'
           << "No. HP          : " << pelanggan.getNoHP() << '\n'
           << "Layanan         : " << transaksi.getNamaLayanan() << '\n'
           << "Berat           : " << std::fixed << std::setprecision(2)
           << transaksi.getBerat() << " kg\n"
           << "Harga per kg    : Rp " << transaksi.getHargaPerKg() << '\n'
           << "Status member   : "
           << (transaksi.getMemberSaatTransaksi() ? "Member" : "Bukan member") << '\n'
           << "Diskon member   : Rp " << transaksi.getDiskonMembership() << '\n'
           << "Kompensasi telat: Rp " << transaksi.getKompensasiTerlambat() << '\n'
           << "Total tagihan   : Rp " << pembayaran.getTotalTagihan() << '\n'
           << "Metode bayar    : " << pembayaran.getMetode() << '\n'
           << "Waktu bayar     : " << pembayaran.getWaktuBayar() << '\n'
           << "Pembayaran      : ";
    if (pembayaran.getLunas()) {
        output << "Rp " << (pembayaran.getMetode() == "QRIS"
                                ? pembayaran.getTotalTagihan()
                                : pembayaran.getJumlahBayar())
               << '\n';
    } else {
        output << (pembayaran.getMetode() == "QRIS"
                       ? "Menunggu konfirmasi QRIS\n"
                       : "Belum dibayar\n");
    }
    if (pembayaran.getMetode() == "Tunai") {
        output << "Kembalian       : Rp " << pembayaran.getKembalian() << '\n';
    } else if (pembayaran.getMetode() == "QRIS") {
        output << "Kembalian       : Tidak ada (pembayaran non-tunai)\n";
    }
    output << "Status bayar    : "
           << (pembayaran.getLunas() ? "LUNAS" : "BELUM LUNAS") << '\n'
           << "Status laundry  : " << transaksi.getStatus() << '\n'
           << "----------------------------------------\n"
           << "Estimasi selesai: " << transaksi.getEstimasiSelesai() << '\n'
           << "Simpan struk ini. Struk asli wajib\n"
           << "ditunjukkan saat pengambilan laundry.\n"
           << "========================================\n";
}
}

Struk::Struk(const std::string& nomorStruk, const std::string& idTransaksi,
             const std::string& tanggal)
    : nomorStruk(nomorStruk), idTransaksi(idTransaksi), tanggal(tanggal) {}

void Struk::tampilStruk(const Transaksi& transaksi,
                        const Pembayaran& pembayaran) const {
    tulisIsiStruk(std::cout, transaksi, pembayaran, nomorStruk);
}

bool Struk::simpanStrukKeFile(const Transaksi& transaksi,
                              const Pembayaran& pembayaran) const {
    std::error_code error;
    std::filesystem::create_directories("struk", error);
    if (error) {
        std::cerr << "Folder struk gagal dibuat: " << error.message() << '\n';
        return false;
    }

    std::ofstream file("struk/" + idTransaksi + ".txt");
    if (!file) {
        std::cerr << "File struk gagal dibuat.\n";
        return false;
    }
    tulisIsiStruk(file, transaksi, pembayaran, nomorStruk);
    return true;
}
