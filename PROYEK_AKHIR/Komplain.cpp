#include "Komplain.h"

#include <iostream>

Komplain::Komplain(const std::string& idKomplain,
                const std::string& idTransaksi,
                const std::string& jenisKomplain,
                const std::string& deskripsi)
    : idKomplain(idKomplain),
      idTransaksi(idTransaksi),
      jenisKomplain(jenisKomplain),
      deskripsi(deskripsi),
      status("Diproses"),
      nominalKompensasi(0),
      potonganBiayaLaundry(0) {}

const std::string& Komplain::getIdKomplain() const { return idKomplain; }
const std::string& Komplain::getIdTransaksi() const { return idTransaksi; }
const std::string& Komplain::getJenisKomplain() const { return jenisKomplain; }
const std::string& Komplain::getDeskripsi() const { return deskripsi; }
const std::string& Komplain::getStatus() const { return status; }
const std::string& Komplain::getSolusi() const { return solusi; }
long long Komplain::getNominalKompensasi() const { return nominalKompensasi; }
long long Komplain::getPotonganBiayaLaundry() const {
    return potonganBiayaLaundry;
}

void Komplain::prosesKomplain() {
    status = "Diproses";
}

void Komplain::selesaikanKomplain(const std::string& solusiBaru,
                                  long long kompensasi,
                                  long long potonganBaru) {
    if (kompensasi < 0 || potonganBaru < 0) {
        return;
    }
    solusi = solusiBaru;
    nominalKompensasi = kompensasi;
    potonganBiayaLaundry = potonganBaru;
    status = "Selesai";
}

void Komplain::tampilKomplain() const {
    std::cout << "  ID komplain       : " << idKomplain << '\n'
              << "  ID transaksi      : " << idTransaksi << '\n'
              << "  Jenis             : " << jenisKomplain << '\n'
              << "  Deskripsi         : " << deskripsi << '\n'
              << "  Status            : " << status << '\n'
              << "  Solusi            : "
              << (solusi.empty() ? "-" : solusi) << '\n'
              << "  Potongan laundry  : Rp " << potonganBiayaLaundry << '\n';
}
