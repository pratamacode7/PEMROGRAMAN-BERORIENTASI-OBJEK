#include "SistemLaundry.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace {
const int lebarTampilan = 62;

void tampilPemisah(char karakter = '-') {
    std::cout << std::string(lebarTampilan, karakter) << '\n';
}

void tampilJudul(const std::string& judul) {
    std::cout << '\n';
    tampilPemisah('=');
    std::cout << "  " << judul << '\n';
    tampilPemisah('=');
}

void tampilBarisLaporan(const std::string& label, long long nilai,
                        const std::string& awalan = "") {
    std::cout << "  " << std::left << std::setw(44) << label << " : "
              << awalan << nilai << '\n';
    std::cout << std::right;
}

std::vector<std::string> bungkusTeks(const std::string& teks,
                                    std::size_t lebar) {
    std::vector<std::string> barisTeks;
    std::istringstream paragraf(teks.empty() ? "-" : teks);
    std::string segmen;
    while (std::getline(paragraf, segmen)) {
        std::istringstream kataStream(segmen);
        std::string kata;
        std::string baris;
        while (kataStream >> kata) {
            while (kata.size() > lebar) {
                if (!baris.empty()) {
                    barisTeks.push_back(baris);
                    baris.clear();
                }
                barisTeks.push_back(kata.substr(0, lebar));
                kata.erase(0, lebar);
            }
            if (!baris.empty() && baris.size() + kata.size() + 1 > lebar) {
                barisTeks.push_back(baris);
                baris.clear();
            }
            if (!baris.empty()) {
                baris += ' ';
            }
            baris += kata;
        }
        if (!baris.empty() || segmen.empty()) {
            barisTeks.push_back(baris);
        }
    }
    if (barisTeks.empty()) {
        barisTeks.push_back("-");
    }
    return barisTeks;
}

void bersihkanInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string rapikanTeks(const std::string& teks) {
    const std::string spasi = " \t\r\n";
    const std::size_t awal = teks.find_first_not_of(spasi);
    if (awal == std::string::npos) {
        return "";
    }
    return teks.substr(awal, teks.find_last_not_of(spasi) - awal + 1);
}

std::string bacaTeks(const std::string& label, bool wajib = true) {
    std::string nilai;
    do {
        std::cout << label;
        std::getline(std::cin, nilai);
        nilai = rapikanTeks(nilai);
        if (wajib && nilai.empty()) {
            std::cout << "Input tidak boleh kosong.\n";
        }
    } while (wajib && nilai.empty());
    return nilai;
}

long long bacaNominal(const std::string& label) {
    long long nilai;
    while (true) {
        std::cout << label;
        if (std::cin >> nilai && nilai >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return nilai;
        }
        std::cout << "Masukkan nominal bilangan bulat yang valid.\n";
        bersihkanInput();
    }
}

double bacaBerat() {
    double berat;
    while (true) {
        std::cout << "Berat pakaian (kg): ";
        if (std::cin >> berat && berat > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return berat;
        }
        std::cout << "Berat harus berupa angka lebih dari 0.\n";
        bersihkanInput();
    }
}

bool konfirmasi(const std::string& pertanyaan) {
    std::string jawaban;
    while (true) {
        std::cout << pertanyaan << " (y/n): ";
        std::getline(std::cin, jawaban);
        if (jawaban == "y" || jawaban == "Y") {
            return true;
        }
        if (jawaban == "n" || jawaban == "N") {
            return false;
        }
        std::cout << "Jawab dengan y atau n.\n";
    }
}

std::string waktuKeTeks(const std::tm& waktu) {
    std::ostringstream hasil;
    hasil << std::put_time(&waktu, "%Y-%m-%d %H:%M");
    return hasil.str();
}

std::string waktuSekarang() {
    const std::time_t sekarang = std::time(nullptr);
    std::tm waktu = {};
#ifdef _WIN32
    localtime_s(&waktu, &sekarang);
#else
    localtime_r(&sekarang, &waktu);
#endif
    return waktuKeTeks(waktu);
}

bool parseWaktu(const std::string& teks, std::tm& waktu) {
    std::istringstream input(teks);
    input >> std::get_time(&waktu, "%Y-%m-%d %H:%M");
    return !input.fail();
}

std::string tambahHari(const std::string& tanggal, int jumlahHari) {
    std::tm waktu = {};
    if (!parseWaktu(tanggal, waktu)) {
        return tanggal;
    }
    waktu.tm_mday += jumlahHari;
    const std::time_t hasil = std::mktime(&waktu);
    if (hasil == static_cast<std::time_t>(-1)) {
        return tanggal;
    }
#ifdef _WIN32
    localtime_s(&waktu, &hasil);
#else
    localtime_r(&hasil, &waktu);
#endif
    return waktuKeTeks(waktu);
}

bool waktuLewat(const std::string& aktual, const std::string& estimasi) {
    std::tm waktuAktual = {};
    std::tm waktuEstimasi = {};
    if (!parseWaktu(aktual, waktuAktual) ||
        !parseWaktu(estimasi, waktuEstimasi)) {
        return false;
    }
    const std::time_t waktuAktualUnix = std::mktime(&waktuAktual);
    const std::time_t waktuEstimasiUnix = std::mktime(&waktuEstimasi);
    return waktuAktualUnix > waktuEstimasiUnix;
}

std::string escapeCsv(const std::string& nilai) {
    std::string hasil = "\"";
    for (char karakter : nilai) {
        if (karakter == '"') {
            hasil += "\"\"";
        } else {
            hasil += karakter;
        }
    }
    hasil += '"';
    return hasil;
}

std::string buatBarisCsv(const std::vector<std::string>& kolom) {
    std::ostringstream hasil;
    for (std::size_t i = 0; i < kolom.size(); ++i) {
        if (i != 0) {
            hasil << ',';
        }
        hasil << escapeCsv(kolom[i]);
    }
    return hasil.str();
}

std::vector<std::string> parseBarisCsv(const std::string& baris) {
    std::vector<std::string> kolom;
    std::string nilai;
    bool diDalamKutipan = false;
    for (std::size_t i = 0; i < baris.size(); ++i) {
        const char karakter = baris[i];
        if (karakter == '"') {
            if (diDalamKutipan && i + 1 < baris.size() &&
                baris[i + 1] == '"') {
                nilai += '"';
                ++i;
            } else {
                diDalamKutipan = !diDalamKutipan;
            }
        } else if (karakter == ',' && !diDalamKutipan) {
            kolom.push_back(nilai);
            nilai.clear();
        } else {
            nilai += karakter;
        }
    }
    kolom.push_back(nilai);
    return kolom;
}

int nomorId(const std::string& id) {
    const std::size_t awal = id.find_first_of("0123456789");
    return awal == std::string::npos ? 0 : std::stoi(id.substr(awal));
}

std::string hurufKecil(std::string teks) {
    std::transform(teks.begin(), teks.end(), teks.begin(),
                   [](unsigned char karakter) {
                       return static_cast<char>(std::tolower(karakter));
                   });
    return teks;
}

bool hanyaAngka(const std::string& teks) {
    return !teks.empty() &&
           std::all_of(teks.begin(), teks.end(), [](unsigned char karakter) {
               return std::isdigit(karakter) != 0;
           });
}
}

SistemLaundry::SistemLaundry()
    : counterPelanggan(1),
      counterTransaksi(1),
      counterPembayaran(1),
      counterKomplain(1) {
    muatData();
}

std::string SistemLaundry::buatId(const std::string& awalan, int nomor) const {
    std::ostringstream hasil;
    hasil << awalan << std::setfill('0') << std::setw(3) << nomor;
    return hasil.str();
}

std::string SistemLaundry::tanggalHariIni() const {
    return waktuSekarang();
}

Pelanggan* SistemLaundry::cariPelanggan(const std::string& id) {
    for (Pelanggan& pelanggan : daftarPelanggan) {
        if (pelanggan.getIdPelanggan() == id) {
            return &pelanggan;
        }
    }
    return nullptr;
}

Transaksi* SistemLaundry::cariTransaksi(const std::string& id) {
    for (Transaksi& transaksi : daftarTransaksi) {
        if (transaksi.getIdTransaksi() == id) {
            return &transaksi;
        }
    }
    return nullptr;
}

const Transaksi* SistemLaundry::cariTransaksi(const std::string& id) const {
    for (const Transaksi& transaksi : daftarTransaksi) {
        if (transaksi.getIdTransaksi() == id) {
            return &transaksi;
        }
    }
    return nullptr;
}

Pembayaran* SistemLaundry::cariPembayaran(const std::string& idTransaksi) {
    for (Pembayaran& pembayaran : daftarPembayaran) {
        if (pembayaran.getIdTransaksi() == idTransaksi) {
            return &pembayaran;
        }
    }
    return nullptr;
}

const Pembayaran*
SistemLaundry::cariPembayaran(const std::string& idTransaksi) const {
    for (const Pembayaran& pembayaran : daftarPembayaran) {
        if (pembayaran.getIdTransaksi() == idTransaksi) {
            return &pembayaran;
        }
    }
    return nullptr;
}

Komplain* SistemLaundry::cariKomplain(const std::string& id) {
    for (Komplain& komplain : daftarKomplain) {
        if (komplain.getIdKomplain() == id) {
            return &komplain;
        }
    }
    return nullptr;
}

void SistemLaundry::muatData() {
    std::ifstream pelangganFile("data/pelanggan.csv");
    if (pelangganFile) {
        std::string baris;
        std::getline(pelangganFile, baris);
        int nomorBaris = 1;
        while (std::getline(pelangganFile, baris)) {
            ++nomorBaris;
            try {
                const std::vector<std::string> kolom = parseBarisCsv(baris);
                if (kolom.size() != 7) {
                    throw std::runtime_error("jumlah kolom tidak sesuai");
                }
                Pelanggan pelanggan(kolom[0], kolom[1], kolom[2], kolom[3]);
                pelanggan.setStatusMembership(kolom[4] == "1",
                                               std::stoi(kolom[5]),
                                               kolom[6] == "1");
                counterPelanggan =
                    std::max(counterPelanggan, nomorId(kolom[0]) + 1);
                daftarPelanggan.push_back(pelanggan);
            } catch (const std::exception& error) {
                std::cerr << "Gagal membaca data/pelanggan.csv baris "
                          << nomorBaris << ": " << error.what() << '\n';
            }
        }
    } else if (std::filesystem::exists("data/pelanggan.csv")) {
        std::cerr << "Gagal membuka data/pelanggan.csv.\n";
    }

    std::ifstream transaksiFile("data/transaksi.csv");
    if (transaksiFile) {
        std::string baris;
        std::getline(transaksiFile, baris);
        int nomorBaris = 1;
        while (std::getline(transaksiFile, baris)) {
            ++nomorBaris;
            try {
                const std::vector<std::string> kolom = parseBarisCsv(baris);
                if (kolom.size() != 13) {
                    throw std::runtime_error("jumlah kolom tidak sesuai");
                }
                Pelanggan* pelanggan = cariPelanggan(kolom[1]);
                if (pelanggan == nullptr) {
                    throw std::runtime_error("pelanggan tidak ditemukan");
                }
                const Layanan* layanan = nullptr;
                if (kolom[2] == cuciKering.getNamaLayanan()) {
                    layanan = &cuciKering;
                } else if (kolom[2] == cuciSetrika.getNamaLayanan()) {
                    layanan = &cuciSetrika;
                } else if (kolom[2] == express.getNamaLayanan()) {
                    layanan = &express;
                } else {
                    throw std::runtime_error("jenis layanan tidak dikenal");
                }
                Transaksi transaksi(kolom[0], *pelanggan, *layanan,
                                    std::stod(kolom[3]), kolom[4]);
                transaksi.pulihkanData(kolom[8], kolom[5], kolom[6],
                                       kolom[7], std::stoll(kolom[9]),
                                       std::stoll(kolom[10]), kolom[11] == "1");
                counterTransaksi =
                    std::max(counterTransaksi, nomorId(kolom[0]) + 1);
                daftarTransaksi.push_back(transaksi);
            } catch (const std::exception& error) {
                std::cerr << "Gagal membaca data/transaksi.csv baris "
                          << nomorBaris << ": " << error.what() << '\n';
            }
        }
    } else if (std::filesystem::exists("data/transaksi.csv")) {
        std::cerr << "Gagal membuka data/transaksi.csv.\n";
    }

    std::ifstream pembayaranFile("data/pembayaran.csv");
    if (pembayaranFile) {
        std::string baris;
        std::getline(pembayaranFile, baris);
        int nomorBaris = 1;
        while (std::getline(pembayaranFile, baris)) {
            ++nomorBaris;
            try {
                const std::vector<std::string> kolom = parseBarisCsv(baris);
                if (kolom.size() != 8) {
                    throw std::runtime_error("jumlah kolom tidak sesuai");
                }
                Pembayaran pembayaran(kolom[0], kolom[1],
                                      std::stoll(kolom[2]), kolom[5], kolom[6]);
                pembayaran.pulihkanData(std::stoll(kolom[3]),
                                        std::stoll(kolom[4]), kolom[7] == "1");
                counterPembayaran =
                    std::max(counterPembayaran, nomorId(kolom[0]) + 1);
                daftarPembayaran.push_back(pembayaran);
            } catch (const std::exception& error) {
                std::cerr << "Gagal membaca data/pembayaran.csv baris "
                          << nomorBaris << ": " << error.what() << '\n';
            }
        }
    } else if (std::filesystem::exists("data/pembayaran.csv")) {
        std::cerr << "Gagal membuka data/pembayaran.csv.\n";
    }

    std::ifstream komplainFile("data/komplain.csv");
    if (komplainFile) {
        std::string baris;
        std::getline(komplainFile, baris);
        int nomorBaris = 1;
        while (std::getline(komplainFile, baris)) {
            ++nomorBaris;
            try {
                const std::vector<std::string> kolom = parseBarisCsv(baris);
                if (kolom.size() != 7 && kolom.size() != 8) {
                    throw std::runtime_error("jumlah kolom tidak sesuai");
                }
                Komplain komplain(kolom[0], kolom[1], kolom[2], kolom[3]);
                if (kolom[4] == "Selesai") {
                    komplain.selesaikanKomplain(kolom[5],
                                                std::stoll(kolom[6]),
                                                kolom.size() == 8
                                                    ? std::stoll(kolom[7])
                                                    : 0);
                }
                counterKomplain =
                    std::max(counterKomplain, nomorId(kolom[0]) + 1);
                daftarKomplain.push_back(komplain);
            } catch (const std::exception& error) {
                std::cerr << "Gagal membaca data/komplain.csv baris "
                          << nomorBaris << ": " << error.what() << '\n';
            }
        }
    } else if (std::filesystem::exists("data/komplain.csv")) {
        std::cerr << "Gagal membuka data/komplain.csv.\n";
    }

    std::ifstream arsipFile("data/arsip_barang.csv");
    if (arsipFile) {
        std::string baris;
        std::getline(arsipFile, baris);
        int nomorBaris = 1;
        while (std::getline(arsipFile, baris)) {
            ++nomorBaris;
            try {
                const std::vector<std::string> kolom = parseBarisCsv(baris);
                if (kolom.size() != 3) {
                    throw std::runtime_error("jumlah kolom tidak sesuai");
                }
                if (cariTransaksi(kolom[0]) == nullptr) {
                    throw std::runtime_error("transaksi tidak ditemukan");
                }
                const int jumlah = std::stoi(kolom[2]);
                if (jumlah <= 0) {
                    throw std::runtime_error("jumlah barang harus lebih dari 0");
                }
                arsipBarang.push_back({kolom[0], kolom[1], jumlah});
            } catch (const std::exception& error) {
                std::cerr << "Gagal membaca data/arsip_barang.csv baris "
                          << nomorBaris << ": " << error.what() << '\n';
            }
        }
    } else if (std::filesystem::exists("data/arsip_barang.csv")) {
        std::cerr << "Gagal membuka data/arsip_barang.csv.\n";
    }
}

bool SistemLaundry::simpanData() const {
    std::error_code error;
    std::filesystem::create_directories("data", error);
    if (error) {
        std::cerr << "Folder data gagal dibuat: " << error.message() << '\n';
        return false;
    }

    std::ofstream pelangganFile("data/pelanggan.csv", std::ios::trunc);
    std::ofstream transaksiFile("data/transaksi.csv", std::ios::trunc);
    std::ofstream pembayaranFile("data/pembayaran.csv", std::ios::trunc);
    std::ofstream komplainFile("data/komplain.csv", std::ios::trunc);
    std::ofstream arsipFile("data/arsip_barang.csv", std::ios::trunc);
    if (!pelangganFile || !transaksiFile || !pembayaranFile || !komplainFile ||
        !arsipFile) {
        std::cerr << "Satu atau lebih file CSV gagal dibuka untuk disimpan.\n";
        return false;
    }

    pelangganFile << "id,nama,no_hp,alamat,member,transaksi_sejak_diskon,"
                     "diskon_menunggu_selesai\n";
    for (const Pelanggan& pelanggan : daftarPelanggan) {
        pelangganFile << buatBarisCsv({
            pelanggan.getIdPelanggan(), pelanggan.getNama(), pelanggan.getNoHP(),
            pelanggan.getAlamat(), pelanggan.getMember() ? "1" : "0",
            std::to_string(pelanggan.getTransaksiSejakDiskon()),
            pelanggan.getDiskonMenungguSelesai() ? "1" : "0"}) << '\n';
    }

    transaksiFile << "id,pelanggan_id,layanan,berat,tanggal,estimasi_selesai,"
                     "waktu_selesai,waktu_diambil,status,diskon,kompensasi,"
                     "member,harga_per_kg\n";
    for (const Transaksi& transaksi : daftarTransaksi) {
        transaksiFile << buatBarisCsv({
            transaksi.getIdTransaksi(),
            transaksi.getPelanggan().getIdPelanggan(),
            transaksi.getNamaLayanan(), std::to_string(transaksi.getBerat()),
            transaksi.getTanggalTransaksi(), transaksi.getEstimasiSelesai(),
            transaksi.getWaktuSelesai(), transaksi.getWaktuDiambil(),
            transaksi.getStatus(),
            std::to_string(transaksi.getDiskonMembership()),
            std::to_string(transaksi.getKompensasiTerlambat()),
            transaksi.getMemberSaatTransaksi() ? "1" : "0",
            std::to_string(transaksi.getHargaPerKg())}) << '\n';
    }

    pembayaranFile << "id,transaksi_id,total_tagihan,jumlah_bayar,kembalian,"
                      "metode,waktu_bayar,lunas\n";
    for (const Pembayaran& pembayaran : daftarPembayaran) {
        pembayaranFile << buatBarisCsv({
            pembayaran.getIdPembayaran(), pembayaran.getIdTransaksi(),
            std::to_string(pembayaran.getTotalTagihan()),
            std::to_string(pembayaran.getJumlahBayar()),
            std::to_string(pembayaran.getKembalian()), pembayaran.getMetode(),
            pembayaran.getWaktuBayar(), pembayaran.getLunas() ? "1" : "0"})
                       << '\n';
    }

    komplainFile << "id,transaksi_id,jenis,deskripsi,status,solusi,"
                    "kompensasi_tunai,potongan_biaya_laundry\n";
    for (const Komplain& komplain : daftarKomplain) {
        komplainFile << buatBarisCsv({
            komplain.getIdKomplain(), komplain.getIdTransaksi(),
            komplain.getJenisKomplain(), komplain.getDeskripsi(),
            komplain.getStatus(), komplain.getSolusi(),
            std::to_string(komplain.getNominalKompensasi()),
            std::to_string(komplain.getPotonganBiayaLaundry())}) << '\n';
    }

    arsipFile << "transaksi_id,nama_barang,jumlah\n";
    for (const ArsipBarang& barang : arsipBarang) {
        arsipFile << buatBarisCsv({
            barang.idTransaksi, barang.namaBarang,
            std::to_string(barang.jumlah)}) << '\n';
    }

    if (!pelangganFile || !transaksiFile || !pembayaranFile || !komplainFile ||
        !arsipFile) {
        std::cerr << "Terjadi kesalahan saat menulis data CSV.\n";
        return false;
    }
    return true;
}

void SistemLaundry::menuUtama() const {
    tampilJudul("SISTEM INFORMASI LAUNDRY");
    std::cout << "  1. Lihat daftar pelanggan\n"
              << "  2. Buat transaksi laundry\n"
              << "  3. Lihat riwayat transaksi\n"
              << "  4. Ubah status laundry\n"
              << "  5. Pengambilan laundry\n"
              << "  6. Komplain\n"
              << "  7. Laporan bulanan\n"
              << "  8. Cari transaksi\n"
              << "  9. Arsip barang laundry\n";
    tampilPemisah();
    std::cout << "  0. Keluar\n";
    tampilPemisah('=');
}

void SistemLaundry::jalankan() {
    int pilihan;
    do {
        menuUtama();
        std::cout << "Pilih menu: ";
        if (!(std::cin >> pilihan)) {
            std::cout << "Pilihan harus berupa angka.\n";
            bersihkanInput();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (pilihan) {
        case 1: tampilDaftarPelanggan(); break;
        case 2: buatTransaksi(); break;
        case 3: tampilDaftarTransaksi(); break;
        case 4: ubahStatusLaundry(); break;
        case 5: menuPengambilan(); break;
        case 6: menuKomplain(); break;
        case 7: tampilLaporan(); break;
        case 8: cariTransaksiMenu(); break;
        case 9: menuArsipBarang(); break;
        case 0:
            simpanData();
            std::cout << "Terima kasih.\n";
            break;
        default: std::cout << "Menu tidak tersedia.\n";
        }
    } while (pilihan != 0);
}

void SistemLaundry::menuPelanggan() {
    tampilJudul("PILIH PELANGGAN");
    std::cout << "  1. Pilih pelanggan yang sudah ada\n"
              << "  2. Tambah pelanggan baru\n";
    tampilPemisah();
}

void SistemLaundry::tambahPelanggan() {
    const std::string nama = bacaTeks("Nama: ");
    std::string noHP;
    while (true) {
        noHP = bacaTeks("No. HP (angka saja): ");
        if (!hanyaAngka(noHP)) {
            std::cout << "Nomor HP hanya boleh berisi angka.\n";
            continue;
        }
        const bool sudahTerdaftar =
            std::any_of(daftarPelanggan.begin(), daftarPelanggan.end(),
                        [&noHP](const Pelanggan& pelanggan) {
                            return pelanggan.getNoHP() == noHP;
                        });
        if (sudahTerdaftar) {
            std::cout << "Nomor HP sudah terdaftar pada pelanggan lain.\n";
            continue;
        }
        break;
    }
    const std::string alamat = bacaTeks("Alamat: ");
    const std::string id = buatId("PLG", counterPelanggan++);
    daftarPelanggan.emplace_back(id, nama, noHP, alamat);
    std::cout << "Pelanggan ditambahkan dengan ID " << id << ".\n";
    simpanData();
}

void SistemLaundry::tampilDaftarPelanggan() const {
    tampilJudul("DAFTAR PELANGGAN");
    if (daftarPelanggan.empty()) {
        std::cout << "Belum ada data pelanggan.\n";
        return;
    }
    int nomor = 1;
    for (const Pelanggan& pelanggan : daftarPelanggan) {
        tampilPemisah();
        std::cout << "Pelanggan " << nomor++ << '\n';
        tampilPemisah();
        pelanggan.tampilData();
        std::cout << "\n  Status barang/laundry:\n";
        bool memilikiTransaksi = false;
        for (const Transaksi& transaksi : daftarTransaksi) {
            if (transaksi.getPelanggan().getIdPelanggan() ==
                pelanggan.getIdPelanggan()) {
                memilikiTransaksi = true;
                std::cout << "  - " << transaksi.getIdTransaksi()
                          << " (" << transaksi.getNamaLayanan() << "): "
                          << transaksi.getStatus() << '\n';
            }
        }
        if (!memilikiTransaksi) {
            std::cout << "  Belum ada transaksi laundry.\n";
        }
    }
    tampilPemisah('=');
}

void SistemLaundry::buatTransaksi() {
    Pelanggan* pelanggan = nullptr;
    if (daftarPelanggan.empty()) {
        std::cout << "Belum ada pelanggan. Masukkan data pelanggan baru.\n";
        tambahPelanggan();
        pelanggan = &daftarPelanggan.back();
    } else {
        menuPelanggan();
        int pilihanPelanggan;
        while (!(std::cin >> pilihanPelanggan) ||
               (pilihanPelanggan != 1 && pilihanPelanggan != 2)) {
            std::cout << "Pilih 1 atau 2: ";
            bersihkanInput();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (pilihanPelanggan == 2) {
            tambahPelanggan();
            pelanggan = &daftarPelanggan.back();
        } else {
            tampilDaftarPelanggan();
            pelanggan = cariPelanggan(bacaTeks("Masukkan ID pelanggan: "));
            if (pelanggan == nullptr) {
                std::cout << "ID pelanggan tidak ditemukan.\n";
                return;
            }
        }
    }

    tampilJudul("PILIH LAYANAN");
    const Layanan* layananPilihan[] = {&cuciKering, &cuciSetrika, &express};
    for (int i = 0; i < 3; ++i) {
        tampilPemisah();
        std::cout << "  " << i + 1 << ". " << layananPilihan[i]->getNamaLayanan()
                  << '\n';
        layananPilihan[i]->tampilInfo();
    }
    tampilPemisah();
    int pilihanLayanan;
    while (!(std::cin >> pilihanLayanan) ||
           pilihanLayanan < 1 || pilihanLayanan > 3) {
        std::cout << "Pilih layanan 1 sampai 3: ";
        bersihkanInput();
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    const Layanan& layanan = *layananPilihan[pilihanLayanan - 1];
    const double berat = bacaBerat();
    const long long totalHarga = layanan.hitungHarga(berat);
    const bool memberSaatIni = pelanggan->getMember();
    const bool gunakanDiskon =
        memberSaatIni &&
        pelanggan->getTransaksiSejakDiskon() >=
            TRANSAKSI_UNTUK_DISKON_MEMBER &&
        !pelanggan->getDiskonMenungguSelesai();
    const long long diskon = gunakanDiskon
                                 ? static_cast<long long>(
                                       std::llround(totalHarga * 0.15))
                                 : 0;
    const long long totalSetelahDiskon = totalHarga - diskon;
    const std::string waktuMasuk = tanggalHariIni();
    const int hariEstimasi = layanan.getNamaLayanan() == "Express" ? 1 : 3;
    const std::string estimasiSelesai = tambahHari(waktuMasuk, hariEstimasi);

    tampilJudul("RINGKASAN PESANAN");
    std::cout << "  Pelanggan         : " << pelanggan->getNama() << '\n'
              << "  Membership        : "
              << (memberSaatIni ? "Member" : "Belum member") << '\n'
              << "  Layanan           : " << layanan.getNamaLayanan() << '\n'
              << "  Berat             : " << std::fixed << std::setprecision(2)
              << berat << " kg\n"
              << "  Total harga       : Rp " << totalHarga << '\n'
              << "  Diskon membership: Rp " << diskon << '\n'
              << "  Tagihan           : Rp " << totalSetelahDiskon << '\n'
              << "  Estimasi selesai  : " << estimasiSelesai << '\n';
    tampilPemisah();

    int pilihanWaktuBayar;
    std::cout << "Waktu pembayaran:\n"
              << "  1. Di awal\n"
              << "  2. Di akhir (saat pengambilan)\n"
              << "Pilih: ";
    while (!(std::cin >> pilihanWaktuBayar) ||
           (pilihanWaktuBayar != 1 && pilihanWaktuBayar != 2)) {
        std::cout << "Pilih 1 atau 2: ";
        bersihkanInput();
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    int pilihanMetode = 0;
    if (pilihanWaktuBayar == 1) {
        std::cout << "Metode pembayaran:\n"
                  << "  1. Tunai\n"
                  << "  2. QRIS\n"
                  << "Pilih: ";
        while (!(std::cin >> pilihanMetode) ||
               (pilihanMetode != 1 && pilihanMetode != 2)) {
            std::cout << "Pilih 1 atau 2: ";
            bersihkanInput();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if (!konfirmasi("Konfirmasi pesanan")) {
        std::cout << "Pembuatan transaksi dibatalkan.\n";
        return;
    }

    const std::string idTransaksi = buatId("TR", counterTransaksi);
    const std::string metode =
        pilihanWaktuBayar == 1
            ? (pilihanMetode == 1 ? "Tunai" : "QRIS")
            : "Belum dipilih";
    const std::string waktuBayar = pilihanWaktuBayar == 1 ? "Awal" : "Akhir";
    Pembayaran pembayaran(buatId("PAY", counterPembayaran), idTransaksi,
                          totalSetelahDiskon, metode, waktuBayar);
    if (waktuBayar == "Awal" && metode == "Tunai") {
        while (true) {
            const long long jumlahBayar =
                bacaNominal("Uang tunai yang dibayarkan: Rp ");
            if (pembayaran.prosesPembayaran(jumlahBayar)) {
                break;
            }
            std::cout << "Pembayaran kurang dari total tagihan.\n";
        }
    } else if (waktuBayar == "Awal" && metode == "QRIS") {
        std::cout << "Silakan pelanggan membayar QRIS sebesar Rp "
                  << pembayaran.getTotalTagihan() << ".\n";
        if (!konfirmasi("Admin memastikan pembayaran QRIS sudah diterima")) {
            std::cout << "Pembayaran belum dikonfirmasi. Transaksi tidak "
                         "disimpan dan struk belum diterbitkan.\n";
            return;
        }
        pembayaran.konfirmasiQris();
    }

    Transaksi transaksi(idTransaksi, *pelanggan, layanan, berat, waktuMasuk);
    transaksi.pulihkanData("Diproses", estimasiSelesai, "", "", diskon, 0,
                           memberSaatIni);
    daftarTransaksi.push_back(transaksi);
    daftarPembayaran.push_back(pembayaran);
    ++counterTransaksi;
    ++counterPembayaran;
    if (gunakanDiskon) {
        pelanggan->setStatusMembership(true,
                                       pelanggan->getTransaksiSejakDiskon(),
                                       true);
    }
    simpanData();

    Struk struk(idTransaksi, idTransaksi, waktuMasuk);
    struk.tampilStruk(daftarTransaksi.back(), daftarPembayaran.back());
    if (struk.simpanStrukKeFile(daftarTransaksi.back(),
                                daftarPembayaran.back())) {
        std::cout << "Struk disimpan di folder struk.\n";
    }
    if (waktuBayar == "Akhir") {
        std::cout << "Pembayaran dilakukan saat pengambilan laundry.\n";
    }
}

void SistemLaundry::tampilDaftarTransaksi() const {
    tampilJudul("RIWAYAT TRANSAKSI");
    if (daftarTransaksi.empty()) {
        std::cout << "Belum ada transaksi.\n";
        return;
    }
    int nomor = 1;
    for (const Transaksi& transaksi : daftarTransaksi) {
        tampilPemisah();
        std::cout << "Transaksi " << nomor++ << " | "
                  << transaksi.getIdTransaksi() << '\n';
        tampilPemisah();
        transaksi.tampilDetail();
        const Pembayaran* pembayaran =
            cariPembayaran(transaksi.getIdTransaksi());
        if (pembayaran != nullptr) {
            pembayaran->tampilPembayaran();
        }
    }
    tampilPemisah('=');
}

void SistemLaundry::cariTransaksiMenu() const {
    tampilJudul("CARI TRANSAKSI");
    int pilihan;
    std::cout << "Cari berdasarkan:\n"
              << "  1. ID transaksi\n"
              << "  2. Nama pelanggan\n"
              << "  3. Nomor HP\n"
              << "Pilih: ";
    if (!(std::cin >> pilihan) || pilihan < 1 || pilihan > 3) {
        bersihkanInput();
        std::cout << "Pilihan tidak valid.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    const std::string kunci = bacaTeks("Kata kunci: ");
    const std::string kunciKecil = hurufKecil(kunci);
    int ditemukan = 0;
    for (const Transaksi& transaksi : daftarTransaksi) {
        bool cocok = false;
        if (pilihan == 1) {
            cocok = transaksi.getIdTransaksi() == kunci;
        } else if (pilihan == 2) {
            cocok = hurufKecil(transaksi.getPelanggan().getNama())
                        .find(kunciKecil) != std::string::npos;
        } else {
            cocok = transaksi.getPelanggan().getNoHP().find(kunci) !=
                    std::string::npos;
        }
        if (cocok) {
            ++ditemukan;
            tampilPemisah();
            std::cout << "Hasil pencarian " << ditemukan << '\n';
            tampilPemisah();
            transaksi.tampilDetail();
            for (const Pembayaran& pembayaran : daftarPembayaran) {
                if (pembayaran.getIdTransaksi() ==
                    transaksi.getIdTransaksi()) {
                    pembayaran.tampilPembayaran();
                    break;
                }
            }
        }
    }
    if (ditemukan == 0) {
        std::cout << "Transaksi tidak ditemukan.\n";
    } else {
        tampilPemisah('=');
    }
}

void SistemLaundry::ubahStatusLaundry() {
    tampilJudul("UBAH STATUS LAUNDRY");
    Transaksi* transaksi = cariTransaksi(bacaTeks("ID transaksi: "));
    if (transaksi == nullptr) {
        std::cout << "ID transaksi tidak ditemukan.\n";
        return;
    }
    if (transaksi->getStatus() != "Diproses") {
        std::cout << "Status transaksi tidak dapat diubah dari "
                  << transaksi->getStatus() << ".\n";
        return;
    }

    const std::string waktuSelesai = tanggalHariIni();
    const long long biayaSetelahDiskon =
        transaksi->getTotalHarga() - transaksi->getDiskonMembership();
    const bool terlambat =
        waktuLewat(waktuSelesai, transaksi->getEstimasiSelesai());
    const long long kompensasi =
        terlambat
            ? static_cast<long long>(std::llround(biayaSetelahDiskon * 0.10))
            : 0;
    transaksi->tandaiSelesai(waktuSelesai, kompensasi);
    Pembayaran* pembayaran = cariPembayaran(transaksi->getIdTransaksi());
    if (pembayaran != nullptr) {
        pembayaran->ubahTotalTagihan(biayaSetelahDiskon - kompensasi);
    }
    simpanData();

    if (terlambat) {
        std::cout << "Laundry terlambat. Kompensasi 10% sebesar Rp "
                  << kompensasi << " diterapkan satu kali.\n";
    }
    std::cout << "Status laundry berhasil diubah menjadi Selesai.\n";
    if (pembayaran != nullptr) {
        Struk struk(transaksi->getIdTransaksi(), transaksi->getIdTransaksi(),
                    transaksi->getTanggalTransaksi());
        struk.simpanStrukKeFile(*transaksi, *pembayaran);
    }
}

void SistemLaundry::menuPengambilan() {
    tampilJudul("PENGAMBILAN LAUNDRY");
    if (!konfirmasi("Pastikan struk fisik asli sudah ditunjukkan pelanggan")) {
        std::cout << "Pengambilan ditolak karena struk fisik tidak ditunjukkan.\n";
        return;
    }
    Transaksi* transaksi = cariTransaksi(bacaTeks("ID transaksi pada struk: "));
    if (transaksi == nullptr) {
        std::cout << "Pengambilan ditolak: ID transaksi tidak ditemukan.\n";
        return;
    }
    if (transaksi->getStatus() != "Selesai") {
        std::cout << (transaksi->getStatus() == "Sudah Diambil"
                          ? "Laundry ini sudah pernah diambil.\n"
                          : "Laundry belum selesai dan belum boleh diserahkan.\n");
        return;
    }
    Pembayaran* pembayaran = cariPembayaran(transaksi->getIdTransaksi());
    if (pembayaran == nullptr) {
        std::cout << "Data pembayaran tidak ditemukan; pengambilan dibatalkan.\n";
        return;
    }

    if (!pembayaran->getLunas()) {
        if (pembayaran->getWaktuBayar() != "Akhir") {
            std::cout << "Pembayaran awal belum lunas. Selesaikan pembayaran "
                         "sebelum pengambilan.\n";
            return;
        }
        int pilihanMetode;
        std::cout << "Pilih metode pembayaran:\n1. Tunai\n2. QRIS\nPilih: ";
        while (!(std::cin >> pilihanMetode) ||
               (pilihanMetode != 1 && pilihanMetode != 2)) {
            std::cout << "Pilih 1 atau 2: ";
            bersihkanInput();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        pembayaran->pilihMetode(pilihanMetode == 1 ? "Tunai" : "QRIS");

        if (pembayaran->getMetode() == "QRIS") {
            if (!konfirmasi("Admin memastikan pembayaran QRIS telah diterima")) {
                simpanData();
                std::cout << "Pembayaran QRIS belum dikonfirmasi; laundry "
                             "belum dapat diserahkan.\n";
                return;
            }
            pembayaran->konfirmasiQris();
        } else {
            std::cout << "Tagihan akhir: Rp " << pembayaran->getTotalTagihan()
                      << '\n';
            while (true) {
                const long long jumlahBayar =
                    bacaNominal("Uang tunai yang dibayarkan: Rp ");
                if (pembayaran->prosesPembayaran(jumlahBayar)) {
                    break;
                }
                std::cout << "Pembayaran kurang dari total tagihan.\n";
            }
        }
        simpanData();
    }

    transaksi->tandaiDiambil(tanggalHariIni());
    Pelanggan* pelanggan =
        cariPelanggan(transaksi->getPelanggan().getIdPelanggan());
    if (pelanggan != nullptr) {
        int progress = pelanggan->getTransaksiSejakDiskon();
        bool diskonMenunggu = pelanggan->getDiskonMenungguSelesai();
        if (transaksi->getDiskonMembership() > 0 && diskonMenunggu) {
            progress = 0;
            diskonMenunggu = false;
        } else if (progress < TRANSAKSI_UNTUK_DISKON_MEMBER) {
            ++progress;
        }
        const bool member =
            pelanggan->getMember() ||
            progress >= TRANSAKSI_UNTUK_DISKON_MEMBER;
        pelanggan->setStatusMembership(member, progress, diskonMenunggu);
    }
    simpanData();
    transaksi->tampilDetail();
    pembayaran->tampilPembayaran();
    std::cout << "Laundry berhasil diambil dan transaksi membership tercatat.\n";
}

void SistemLaundry::menuArsipBarang() {
    int pilihan;
    tampilJudul("ARSIP BARANG LAUNDRY");
    std::cout << "  1. Catat barang pada transaksi\n"
              << "  2. Lihat arsip berdasarkan ID transaksi\n"
              << "  3. Lihat semua arsip barang\n";
    tampilPemisah();
    std::cout << "  0. Kembali\n"
              << "Pilih: ";
    if (!(std::cin >> pilihan)) {
        bersihkanInput();
        std::cout << "Pilihan tidak valid.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    switch (pilihan) {
    case 1:
        tambahArsipBarang();
        break;
    case 2: {
        const std::string idTransaksi = bacaTeks("ID transaksi: ");
        const Transaksi* transaksi = cariTransaksi(idTransaksi);
        if (transaksi == nullptr) {
            std::cout << "ID transaksi tidak ditemukan.\n";
            return;
        }
        tampilJudul("ARSIP TRANSAKSI " + idTransaksi);
        std::cout << "Pelanggan: "
                  << transaksi->getPelanggan().getNama() << '\n';
        bool ditemukan = false;
        for (const ArsipBarang& barang : arsipBarang) {
            if (barang.idTransaksi == idTransaksi) {
                ditemukan = true;
                std::cout << "  - " << barang.namaBarang << " : "
                          << barang.jumlah << " pcs\n";
            }
        }
        if (!ditemukan) {
            std::cout << "Belum ada barang yang diarsipkan untuk transaksi ini.\n";
        }
        break;
    }
    case 3:
        tampilArsipBarang();
        break;
    case 0:
        break;
    default:
        std::cout << "Pilihan tidak tersedia.\n";
    }
}

void SistemLaundry::tambahArsipBarang() {
    const std::string idTransaksi = bacaTeks("ID transaksi: ");
    const Transaksi* transaksi = cariTransaksi(idTransaksi);
    if (transaksi == nullptr) {
        std::cout << "ID transaksi tidak ditemukan.\n";
        return;
    }

    std::cout << "Masukkan jenis barang dan jumlahnya. "
                 "Kosongkan nama barang untuk selesai.\n";
    int jumlahDitambahkan = 0;
    while (true) {
        std::string namaBarang = bacaTeks("Nama barang (kosong untuk selesai): ",
                                          false);
        if (namaBarang.empty()) {
            break;
        }

        int jumlah;
        while (true) {
            std::cout << "Jumlah " << namaBarang << " (pcs): ";
            if (std::cin >> jumlah && jumlah > 0) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),
                                '\n');
                break;
            }
            std::cout << "Jumlah harus berupa angka lebih dari 0.\n";
            bersihkanInput();
        }
        arsipBarang.push_back({idTransaksi, namaBarang, jumlah});
        jumlahDitambahkan += jumlah;
    }

    if (jumlahDitambahkan == 0) {
        std::cout << "Tidak ada barang yang ditambahkan ke arsip.\n";
        return;
    }
    if (simpanData()) {
        std::cout << jumlahDitambahkan << " pcs barang berhasil diarsipkan "
                  << "untuk transaksi " << idTransaksi << " milik "
                  << transaksi->getPelanggan().getNama() << ".\n"
                  << "Arsip tidak dicetak pada struk; gunakan untuk konfirmasi "
                     "dengan pelanggan melalui WhatsApp.\n";
    }
}

void SistemLaundry::tampilArsipBarang() const {
    tampilJudul("SEMUA ARSIP BARANG");
    if (arsipBarang.empty()) {
        std::cout << "Belum ada arsip barang laundry.\n";
        return;
    }

    for (const Transaksi& transaksi : daftarTransaksi) {
        bool memilikiArsip = false;
        for (const ArsipBarang& barang : arsipBarang) {
            if (barang.idTransaksi != transaksi.getIdTransaksi()) {
                continue;
            }
            if (!memilikiArsip) {
                memilikiArsip = true;
                std::cout << "\n----------------------------------------\n"
                          << "ID transaksi : "
                          << transaksi.getIdTransaksi() << '\n'
                          << "Pelanggan    : "
                          << transaksi.getPelanggan().getNama() << '\n'
                          << "Status       : " << transaksi.getStatus()
                          << '\n';
            }
            std::cout << "  - " << barang.namaBarang << " : "
                      << barang.jumlah << " pcs\n";
        }
    }
    tampilPemisah('=');
}

void SistemLaundry::menuKomplain() {
    int pilihan;
    tampilJudul("MENU KOMPLAIN");
    std::cout << "  1. Buat komplain\n"
              << "  2. Selesaikan komplain\n"
              << "  3. Lihat daftar komplain\n";
    tampilPemisah();
    std::cout << "  0. Kembali\n"
              << "Pilih: ";
    if (!(std::cin >> pilihan)) {
        bersihkanInput();
        std::cout << "Pilihan tidak valid.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    switch (pilihan) {
    case 1: buatKomplain(); break;
    case 2: selesaikanKomplain(); break;
    case 3: tampilDaftarKomplain(); break;
    case 0: break;
    default: std::cout << "Pilihan tidak tersedia.\n";
    }
}

void SistemLaundry::buatKomplain() {
    tampilJudul("BUAT KOMPLAIN");
    const std::string idTransaksi = bacaTeks("ID transaksi: ");
    if (cariTransaksi(idTransaksi) == nullptr) {
        std::cout << "ID transaksi tidak ditemukan.\n";
        return;
    }
    int jenis;
    std::cout << "Jenis komplain:\n"
              << "  1. Barang hilang\n"
              << "  2. Barang tertukar\n"
              << "  3. Barang rusak\n"
              << "Pilih jenis: ";
    if (!(std::cin >> jenis) || (jenis < 1 || jenis > 3)) {
        bersihkanInput();
        std::cout << "Jenis komplain tidak valid.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    const std::string namaJenis = jenis == 1 ? "Barang Hilang"
                                 : jenis == 2 ? "Barang Tertukar"
                                              : "Barang Rusak";
    daftarKomplain.emplace_back(buatId("KMP", counterKomplain++), idTransaksi,
                                namaJenis, bacaTeks("Deskripsi: "));
    simpanData();
    std::cout << "Komplain berhasil disimpan dengan status Diproses.\n";
}

void SistemLaundry::selesaikanKomplain() {
    tampilJudul("SELESAIKAN KOMPLAIN");
    Komplain* komplain = cariKomplain(bacaTeks("ID komplain: "));
    if (komplain == nullptr) {
        std::cout << "ID komplain tidak ditemukan.\n";
        return;
    }
    if (komplain->getStatus() == "Selesai") {
        std::cout << "Komplain sudah selesai.\n";
        return;
    }

    std::cout << "Jenis komplain : " << komplain->getJenisKomplain() << '\n'
              << "ID transaksi   : " << komplain->getIdTransaksi() << '\n'
              << "Deskripsi      : " << komplain->getDeskripsi() << '\n';
    tampilPemisah();
    Transaksi* transaksi = cariTransaksi(komplain->getIdTransaksi());
    if (transaksi == nullptr) {
        std::cout << "Transaksi terkait komplain tidak ditemukan.\n";
        return;
    }
    const long long dasarPotongan =
        transaksi->getTotalHarga() - transaksi->getDiskonMembership();
    const auto hitungPotonganKomplain = [dasarPotongan]() {
        return static_cast<long long>(std::llround(dasarPotongan * 0.35));
    };
    int hasil;
    if (komplain->getJenisKomplain() == "Barang Hilang") {
        std::cout << "Pilih hasil penanganan:\n"
                  << "1. Barang ditemukan dan dikembalikan\n"
                  << "2. Barang tidak ditemukan, berikan potongan laundry 35%\n"
                  << "Pilih: ";
        while (!(std::cin >> hasil) || (hasil != 1 && hasil != 2)) {
            std::cout << "Pilih 1 atau 2: ";
            bersihkanInput();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (hasil == 1) {
            const std::string rincian =
                bacaTeks("Catatan pengembalian barang: ");
            komplain->selesaikanKomplain(
                "Barang ditemukan dan dikembalikan. " + rincian);
        } else {
            const long long potongan = hitungPotonganKomplain();
            const std::string rincian =
                bacaTeks("Catatan penyelesaian: ", false);
            komplain->selesaikanKomplain(
                "Barang tidak ditemukan; potongan laundry 35% diberikan. " +
                    rincian,
                0, potongan);
        }
    } else if (komplain->getJenisKomplain() == "Barang Tertukar") {
        std::cout << "Pilih hasil penanganan:\n"
                  << "1. Barang ditukar kembali kepada pemiliknya\n"
                  << "2. Barang tidak ditemukan, berikan potongan laundry 35%\n"
                  << "Pilih: ";
        while (!(std::cin >> hasil) || (hasil != 1 && hasil != 2)) {
            std::cout << "Pilih 1 atau 2: ";
            bersihkanInput();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (hasil == 1) {
            const std::string rincian =
                bacaTeks("Catatan penukaran/pengembalian barang: ");
            komplain->selesaikanKomplain(
                "Barang tertukar dikembalikan kepada pemiliknya. " + rincian);
        } else {
            const long long potongan = hitungPotonganKomplain();
            const std::string rincian =
                bacaTeks("Catatan penyelesaian: ", false);
            komplain->selesaikanKomplain(
                "Barang tidak ditemukan; potongan laundry 35% diberikan. " +
                    rincian,
                0, potongan);
        }
    } else if (komplain->getJenisKomplain() == "Barang Rusak") {
        std::cout << "Penyelesaian barang rusak: potongan laundry 35% "
                     "dari tagihan setelah diskon membership, tanpa "
                     "kompensasi tunai.\n";
        const long long potongan = hitungPotonganKomplain();
        const std::string rincian = bacaTeks("Catatan penanganan barang: ");
        komplain->selesaikanKomplain(
            "Barang rusak; potongan laundry 35% diberikan tanpa kompensasi "
            "tunai. " + rincian,
            0, potongan);
    } else {
        const std::string solusi = bacaTeks("Solusi: ");
        const long long potongan = hitungPotonganKomplain();
        komplain->selesaikanKomplain(
            solusi + " Potongan laundry 35% diberikan tanpa kompensasi tunai.",
            0, potongan);
    }
    simpanData();
    std::cout << "Komplain berhasil diselesaikan.\n";
}

void SistemLaundry::tampilDaftarKomplain() const {
    tampilJudul("DAFTAR KOMPLAIN");
    if (daftarKomplain.empty()) {
        std::cout << "Belum ada komplain.\n";
        return;
    }

    const std::vector<int> lebarKolom = {12, 12, 17, 11, 38, 15};
    const std::vector<std::string> judulKolom = {
        "ID Komplain", "ID Transaksi", "Jenis", "Status",
        "Keterangan", "Potongan (Rp)"};
    int panjangPemisah = 1;
    for (int lebar : lebarKolom) {
        panjangPemisah += lebar + 3;
    }
    const std::string pemisah(static_cast<std::size_t>(panjangPemisah), '-');

    auto tampilBarisTabel = [&](const std::vector<std::string>& isi) {
        std::vector<std::vector<std::string>> selTerbungkus;
        std::size_t jumlahBaris = 1;
        for (std::size_t kolom = 0; kolom < isi.size(); ++kolom) {
            selTerbungkus.push_back(
                bungkusTeks(isi[kolom],
                            static_cast<std::size_t>(lebarKolom[kolom])));
            jumlahBaris =
                std::max(jumlahBaris, selTerbungkus.back().size());
        }
        for (std::size_t baris = 0; baris < jumlahBaris; ++baris) {
            for (std::size_t kolom = 0; kolom < isi.size(); ++kolom) {
                const std::string nilai =
                    baris < selTerbungkus[kolom].size()
                        ? selTerbungkus[kolom][baris]
                        : "";
                std::cout << "| " << std::left
                          << std::setw(lebarKolom[kolom]) << nilai << ' ';
            }
            std::cout << "|\n";
        }
    };

    std::cout << pemisah << '\n';
    tampilBarisTabel(judulKolom);
    std::cout << pemisah << '\n';
    for (const Komplain& komplain : daftarKomplain) {
        const std::string keterangan =
            "Deskripsi: " + komplain.getDeskripsi() + "\nSolusi: " +
            (komplain.getSolusi().empty() ? "-" : komplain.getSolusi());
        tampilBarisTabel({
            komplain.getIdKomplain(),
            komplain.getIdTransaksi(),
            komplain.getJenisKomplain(),
            komplain.getStatus(),
            keterangan,
            std::to_string(komplain.getPotonganBiayaLaundry())});
        std::cout << pemisah << '\n';
    }
    std::cout << std::right;
}

void SistemLaundry::tampilLaporan() const {
    tampilJudul("PILIH PERIODE LAPORAN");
    int bulan;
    int tahun;
    while (true) {
        std::cout << "Masukkan bulan dan tahun laporan (MM YYYY): ";
        if (!(std::cin >> bulan >> tahun)) {
            std::cout << "Masukkan bulan dan tahun dalam angka.\n";
            bersihkanInput();
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (bulan >= 1 && bulan <= 12 && tahun >= 1 && tahun <= 9999) {
            break;
        }
        std::cout << "Bulan harus 1-12 dan tahun harus valid.\n";
    }

    std::ostringstream periodeStream;
    periodeStream << std::setfill('0') << std::setw(4) << tahun << '-'
                  << std::setw(2) << bulan;
    const std::string periode = periodeStream.str();
    int diproses = 0;
    int selesai = 0;
    int sudahDiambil = 0;
    int komplainDiproses = 0;
    int komplainSelesai = 0;
    int jumlahKomplain = 0;
    int jumlahTransaksi = 0;
    long long pendapatanKotor = 0;
    long long totalDiskon = 0;
    long long totalKompensasi = 0;
    long long totalPotonganKomplain = 0;
    std::set<std::string> pelangganBertransaksi;

    for (const Transaksi& transaksi : daftarTransaksi) {
        if (transaksi.getTanggalTransaksi().substr(0, 7) != periode) {
            continue;
        }
        ++jumlahTransaksi;
        pelangganBertransaksi.insert(
            transaksi.getPelanggan().getIdPelanggan());
        if (transaksi.getStatus() == "Diproses") {
            ++diproses;
        } else if (transaksi.getStatus() == "Selesai") {
            ++selesai;
        } else if (transaksi.getStatus() == "Sudah Diambil") {
            ++sudahDiambil;
        }
        const Pembayaran* pembayaran =
            cariPembayaran(transaksi.getIdTransaksi());
        if (pembayaran != nullptr && pembayaran->getLunas()) {
            pendapatanKotor += transaksi.getTotalHarga();
            totalDiskon += transaksi.getDiskonMembership();
            totalKompensasi += transaksi.getKompensasiTerlambat();
        }
    }
    for (const Komplain& komplain : daftarKomplain) {
        const Transaksi* transaksiTerkait = nullptr;
        for (const Transaksi& transaksi : daftarTransaksi) {
            if (transaksi.getIdTransaksi() == komplain.getIdTransaksi()) {
                transaksiTerkait = &transaksi;
                break;
            }
        }
        if (transaksiTerkait == nullptr ||
            transaksiTerkait->getTanggalTransaksi().substr(0, 7) != periode) {
            continue;
        }
        ++jumlahKomplain;
        if (komplain.getStatus() == "Selesai") {
            totalPotonganKomplain += komplain.getPotonganBiayaLaundry();
        }
        if (komplain.getStatus() == "Diproses") {
            ++komplainDiproses;
        } else {
            ++komplainSelesai;
        }
    }
    const long long setelahDiskon = pendapatanKotor - totalDiskon;
    const long long pendapatanBersih =
        setelahDiskon - totalKompensasi - totalPotonganKomplain;
    tampilJudul("LAPORAN BULAN " + periode);
    tampilBarisLaporan("Pelanggan bertransaksi",
                       static_cast<long long>(pelangganBertransaksi.size()));
    tampilBarisLaporan("Jumlah transaksi", jumlahTransaksi);
    tampilBarisLaporan("Transaksi diproses", diproses);
    tampilBarisLaporan("Transaksi selesai", selesai);
    tampilBarisLaporan("Transaksi sudah diambil", sudahDiambil);
    tampilPemisah();
    tampilBarisLaporan("Total pendapatan kotor", pendapatanKotor, "Rp ");
    tampilBarisLaporan("Total diskon membership", totalDiskon, "Rp ");
    tampilBarisLaporan("Pendapatan setelah diskon", setelahDiskon, "Rp ");
    tampilBarisLaporan("Kompensasi keterlambatan", totalKompensasi, "Rp ");
    tampilBarisLaporan("Potongan biaya komplain", totalPotonganKomplain, "Rp ");
    tampilPemisah();
    tampilBarisLaporan("Pendapatan bersih", pendapatanBersih, "Rp ");
    tampilPemisah();
    tampilBarisLaporan("Jumlah komplain", jumlahKomplain);
    tampilBarisLaporan("Komplain diproses", komplainDiproses);
    tampilBarisLaporan("Komplain selesai", komplainSelesai);
    tampilPemisah('=');
}
