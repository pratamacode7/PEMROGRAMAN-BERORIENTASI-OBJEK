#include "Transaksi.h"

#include <iomanip>
#include <iostream>

Transaksi::Transaksi(const std::string& idTransaksi,
                     const Pelanggan& pelanggan,
                     const Layanan& layanan,
                     double berat,
                     const std::string& tanggalTransaksi)
    : idTransaksi(idTransaksi),
      pelanggan(pelanggan),
      namaLayanan(layanan.getNamaLayanan()),
      hargaPerKg(layanan.getHargaPerKg()),
      berat(berat),
      totalHarga(layanan.hitungHarga(berat)),
      estimasi(layanan.getEstimasi()),
      rincianProses(layanan.getRincianProses()),
      status("Diproses"),
      tanggalTransaksi(tanggalTransaksi),
      estimasiSelesai(tanggalTransaksi),
      diskonMembership(0),
      kompensasiTerlambat(0),
      memberSaatTransaksi(false) {}

const std::string& Transaksi::getIdTransaksi() const {
    return idTransaksi;
}

const Pelanggan& Transaksi::getPelanggan() const {
    return pelanggan;
}

const std::string& Transaksi::getNamaLayanan() const {
    return namaLayanan;
}

long long Transaksi::getHargaPerKg() const {
    return hargaPerKg;
}

double Transaksi::getBerat() const {
    return berat;
}

long long Transaksi::getTotalHarga() const {
    return totalHarga;
}

const std::string& Transaksi::getEstimasi() const {
    return estimasi;
}

const std::string& Transaksi::getRincianProses() const {
    return rincianProses;
}

const std::string& Transaksi::getStatus() const {
    return status;
}

const std::string& Transaksi::getTanggalTransaksi() const {
    return tanggalTransaksi;
}

const std::string& Transaksi::getEstimasiSelesai() const {
    return estimasiSelesai;
}

const std::string& Transaksi::getWaktuSelesai() const {
    return waktuSelesai;
}

const std::string& Transaksi::getWaktuDiambil() const {
    return waktuDiambil;
}

long long Transaksi::getDiskonMembership() const {
    return diskonMembership;
}

long long Transaksi::getKompensasiTerlambat() const {
    return kompensasiTerlambat;
}

bool Transaksi::getMemberSaatTransaksi() const {
    return memberSaatTransaksi;
}

void Transaksi::pulihkanData(const std::string& statusBaru,
                             const std::string& estimasiBaru,
                             const std::string& waktuSelesaiBaru,
                             const std::string& waktuDiambilBaru,
                             long long diskonBaru,
                             long long kompensasiBaru,
                             bool memberBaru) {
    status = statusBaru;
    estimasiSelesai = estimasiBaru;
    waktuSelesai = waktuSelesaiBaru;
    waktuDiambil = waktuDiambilBaru;
    diskonMembership = diskonBaru;
    kompensasiTerlambat = kompensasiBaru;
    memberSaatTransaksi = memberBaru;
}

void Transaksi::tandaiSelesai(const std::string& waktuSelesaiBaru,
                              long long kompensasiBaru) {
    if (status != "Diproses") {
        return;
    }
    status = "Selesai";
    waktuSelesai = waktuSelesaiBaru;
    kompensasiTerlambat = kompensasiBaru;
}

void Transaksi::tandaiDiambil(const std::string& waktuDiambilBaru) {
    if (status == "Selesai") {
        status = "Sudah Diambil";
        waktuDiambil = waktuDiambilBaru;
    }
}

void Transaksi::tampilDetail() const {
    std::cout << "  ID transaksi      : " << idTransaksi << '\n'
              << "  Pelanggan         : " << pelanggan.getNama() << '\n'
              << "  No. HP            : " << pelanggan.getNoHP() << '\n'
              << "  Layanan           : " << namaLayanan << '\n'
              << "  Berat             : " << std::fixed << std::setprecision(2)
              << berat << " kg\n"
              << "  Harga per kg      : Rp " << hargaPerKg << '\n'
              << "  Total harga       : Rp " << totalHarga << '\n'
              << "  Status member     : "
              << (memberSaatTransaksi ? "Member" : "Bukan member") << '\n'
              << "  Diskon member     : Rp " << diskonMembership << '\n'
              << "  Kompensasi telat  : Rp " << kompensasiTerlambat << '\n'
              << "  Estimasi          : " << estimasi << '\n'
              << "  Estimasi selesai  : " << estimasiSelesai << '\n'
              << "  Waktu selesai     : "
              << (waktuSelesai.empty() ? "-" : waktuSelesai) << '\n'
              << "  Waktu diambil     : "
              << (waktuDiambil.empty() ? "-" : waktuDiambil) << '\n'
              << "  Rincian proses    : " << rincianProses << '\n'
              << "  Status            : " << status << '\n'
              << "  Tanggal           : " << tanggalTransaksi << '\n';
}

void Transaksi::ubahStatus(const std::string& statusBaru) {
    if (statusBaru == "Diproses" || statusBaru == "Selesai") {
        status = statusBaru;
    }
}
