// Program perpustakaan sederhana untuk melihat daftar dan mengelola peminjaman buku.
// Fitur utama: melihat katalog, melihat pinjaman, meminjam, mengembalikan, dan keluar.
// Teknik: struct, vector, fungsi, switch-case, validasi input, serta try-catch.
// Alur: tampilkan menu berulang, jalankan pilihan, lalu berhenti saat pengguna memilih keluar.

#include <bits/stdc++.h>
using namespace std;

// Menyimpan identitas, informasi, dan status ketersediaan satu buku.
struct BookData {
    const string ID;
    const string judul;
    const string pengarang;
    const string penerbit;
    bool tersedia;
};

// Katalog awal buku; status tersedia bernilai benar jika buku dapat dipinjam.
vector<BookData> daftar_buku = {
    {"01", "judul1", "pengarang1", "penerbit1", 1},
    {"02", "judul2", "pengarang2", "penerbit2", 1},
    {"03", "judul3", "pengarang3", "penerbit3", 0},
    {"04", "judul4", "pengarang4", "penerbit4", 1},
    {"05", "judul5", "pengarang5", "penerbit5", 0},
};

// Menyimpan ID buku yang sedang dipinjam oleh siswa pada sesi ini.
vector<string> buku_dipinjam;

// Nomor siswa yang ditampilkan pada pesan peminjaman.
const string NOMOR_SISWA = "007";
// Batas jumlah buku yang boleh dipinjam siswa secara bersamaan.
const int BATAS_PINJAM = 2;

// Fungsi untuk mencari indeks katalog berdasarkan ID numerik buku.
// Parameter: bukuID adalah ID buku dalam bentuk teks.
// Kembalian: indeks buku pada daftar_buku.
// Exception: invalid_argument jika ID bukan angka; out_of_range jika ID di luar katalog.
int cari_indeks(const string& bukuID) {
    int nomor;
    try {
        size_t pos;
        nomor = stoi(bukuID, &pos);
        // Memastikan seluruh teks merupakan angka, bukan hanya awalan yang valid.
        if (pos != bukuID.size()) {
            throw invalid_argument("sisa karakter bukan angka");
        }
    } catch (const exception&) {
        // stoi bisa melempar invalid_argument / out_of_range, disamakan jadi satu pesan
        throw invalid_argument("ID buku harus berupa angka");
    }

    // ID katalog dimulai dari 1, sedangkan indeks vector dimulai dari 0.
    int indeks = nomor - 1;
    if (indeks < 0 || indeks >= (int)daftar_buku.size()) {
        throw out_of_range("Mohon maaf buku " + bukuID + " tidak ada di dalam daftar");
    }
    return indeks;
}

// Fungsi untuk menampilkan seluruh buku beserta status ketersediaannya dalam tabel.
void cetak_tabel() {
    cout << "ID" << "\t" << "|" << "\t";
    cout << "JUDUL" << "\t" << "|" << "\t";
    cout << "PENGARANG" << "\t" << "|" << "\t";
    cout << "PENERBIT" << "\t" << "|" << "\t";
    cout << "TERSEDIA" << endl;
    cout << "-------------------------------------------------------------------------------------------" << endl;
    // Tampilkan setiap entri katalog agar pengguna dapat memilih ID yang tersedia.
    for (int i=0; i < daftar_buku.size(); ++i) {
        cout << daftar_buku[i].ID << "\t" << "|" << "\t";
        cout << daftar_buku[i].judul << "\t" << "|" << "\t";
        cout << daftar_buku[i].pengarang << "\t" << "|" << "\t";
        cout << daftar_buku[i].penerbit << "\t" << "|" << "\t";
        cout << daftar_buku[i].tersedia << endl;
    }
}

//Fungsi untuk mencetak menu utama
void cetak_menu() {
    cout << endl;
    cout << "Pilihan menu:" << endl;
    cout << "1. Lihat tabel ('T')" << endl;
    cout << "2. Lihat pinjaman saya ('S')" << endl;
    cout << "3. Pinjam buku ('P')" << endl;
    cout << "4. Kembalikan buku ('K')" << endl;
    cout << "5. Keluar ('L')" << endl;
    cout << "Your input: ";
}

// Menampilkan daftar buku yang sedang dipinjam siswa.
void lihat_pinjaman() {
    // Menangani kondisi kosong agar tidak menampilkan daftar tanpa isi.
    if (buku_dipinjam.empty()) {
        cout << "Nomor siswa " << NOMOR_SISWA << " belum meminjam buku apa pun" << endl;
        return;
    }
    cout << "Nomor siswa " << NOMOR_SISWA << " sedang meminjam buku ";
    // Memisahkan ID dengan koma agar daftar mudah dibaca.
    for (int i = 0; i < buku_dipinjam.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << buku_dipinjam[i];
    }
    cout << endl;
}

// Meminjam buku yang masih tersedia dan mencatat perubahan statusnya.
// Parameter: bukuID adalah ID buku; bukuTersedia adalah status ketersediaannya.
// Exception: invalid_argument/out_of_range dari pencarian ID, runtime_error jika buku tidak tersedia,
//            atau bad_alloc jika penyimpanan daftar pinjaman gagal.
void pinjam(string bukuID, bool& bukuTersedia) {
    int indeks_pinjamID = cari_indeks(bukuID);
    // Cek apakah buku sudah dipinjam untuk menghindari peminjaman buku yang sudah tidak tersedia.
    if (bukuTersedia == 0) {
        throw runtime_error("Mohon maaf buku sedang dipinjam.");
    }
    cout << "Siswa " << NOMOR_SISWA << " telah berhasil meminjam buku " << daftar_buku[indeks_pinjamID].ID << endl;
    // Memperbarui status katalog dan catat ID pada daftar pinjaman.
    bukuTersedia = 0;
    buku_dipinjam.push_back(daftar_buku[indeks_pinjamID].ID);
}

// Mengembalikan buku yang tercatat sedang dipinjam siswa.
// Parameter: bukuID adalah ID buku; bukuTersedia adalah status ketersediaannya.
// Exception: invalid_argument/out_of_range dari pencarian ID atau runtime_error jika buku tidak dipinjam.
void kembali(string bukuID, bool& bukuTersedia) {
    int indeks_kembaliID = cari_indeks(bukuID);
    // Pastikan ID yang diminta memang tercatat pada daftar pinjaman siswa.
    if (find(buku_dipinjam.begin(), buku_dipinjam.end(), daftar_buku[indeks_kembaliID].ID) == buku_dipinjam.end()) {
        throw runtime_error("Buku " + daftar_buku[indeks_kembaliID].ID + " tidak sedang Anda pinjam");
    }
    cout << "Siswa " << NOMOR_SISWA << " telah berhasil mengembalikan buku " << daftar_buku[indeks_kembaliID].ID << endl;
    // Pulihkan ketersediaan dan hapus ID dari catatan pinjaman.
    bukuTersedia = 1;
    buku_dipinjam.erase(remove(buku_dipinjam.begin(), buku_dipinjam.end(), daftar_buku[indeks_kembaliID].ID), buku_dipinjam.end());
}


// Fungsi utama untuk menjalankan menu interaktif perpustakaan hingga pengguna memilih keluar.
int main() {
    string input, bukuID;
    bool jalan = true;

    cout << "Selamat datang di perpustakaan sekolah!" << endl;
    // Ulangi menu selama pengguna belum meminta program ditutup.
    while (jalan) {
        cetak_menu();
        cin >> input;
        cout << endl;

        // Input menu harus tepat satu karakter, selain itu dianggap tidak valid
        // Menyamakan huruf kecil dan besar supaya pilihan menu lebih mudah digunakan.
        char pilihan = (input.size() == 1) ? toupper(input[0]) : '?';

        // Mengarahkan input ke fitur yang sesuai dan tangani pilihan yang tidak dikenal.
        switch (pilihan) {
            case 'T':
                cetak_tabel();
                break;

            case 'S':
                lihat_pinjaman();
                cout << endl;
                break;

            case 'P':
                try {
                    // Menerapkan batas pinjaman sebelum meminta ID buku.
                    if ((int)buku_dipinjam.size() >= BATAS_PINJAM) {
                        throw runtime_error("Anda sudah meminjam " + to_string(BATAS_PINJAM) + " buku, tidak bisa meminjam lagi");
                    }
                    cout << "Tulis ID buku yang akan dipinjam: " << endl;
                    cout << "Your input: ";
                    cin >> bukuID;
                    cout << endl;
                    pinjam(bukuID, daftar_buku[cari_indeks(bukuID)].tersedia);
                } catch (const invalid_argument& e) {
                    cout << "Invalid input: " << e.what() << endl;
                } catch (const out_of_range& e) {
                    cout << e.what() << endl;
                } catch (const runtime_error& e) {
                    cout << e.what() << endl;
                }
                cout << endl;
                break;

            case 'K':
                try {
                    cout << "Tulis ID buku yang akan dikembalikan: " << endl;
                    cout << "Your input: ";
                    cin >> bukuID;
                    cout << endl;
                    kembali(bukuID, daftar_buku[cari_indeks(bukuID)].tersedia);
                } catch (const invalid_argument& e) {
                    cout << "Invalid input: " << e.what() << endl;
                } catch (const out_of_range& e) {
                    cout << e.what() << endl;
                } catch (const runtime_error& e) {
                    cout << e.what() << endl;
                }
                cout << endl;
                break;

            case 'L':
                cout << "Program ditutup" << endl << endl << "Terima kasih" << endl;
                // Mengakhiri perulangan menu pada pemeriksaan berikutnya.
                jalan = false;
                break;

            default:
                cout << "Input tidak ada di pilihan menu" << endl << endl;
                break;
        }
    }
    return 0;
}