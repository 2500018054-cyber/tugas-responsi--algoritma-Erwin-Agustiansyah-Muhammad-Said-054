#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Mahasiswa {
    string nim;
    string nama;
    double tugas;
    double uts;
    double uas;
    double nilaiAkhir;
    char grade;
};

double hitungKomponenRekursif(double nilai, double bobot, int step) {
    if (step == 0) {
        return 0;
    }
    return (nilai * bobot) + hitungKomponenRekursif(0, 0, step - 1);
}

char tentukanGrade(double na) {
    if (na >= 85) return 'A';
    if (na >= 70) return 'B';
    if (na >= 55) return 'C';
    if (na >= 40) return 'D';
    return 'E';
}

int main() {
    Mahasiswa mhs[100];
    int jumlahMahasiswa = 0;

    ifstream fileInput("input.txt");
    if (!fileInput) {
        ofstream buatInput("input.txt");
        buatInput << "101 Erwin_Bro 85 80 90\n";
        buatInput << "102 Budi_Santoso 70 75 65\n";
        buatInput << "103 Siti_Aminah 60 55 50\n";
        buatInput.close();
        fileInput.open("input.txt");
    }

    while (fileInput >> mhs[jumlahMahasiswa].nim >> mhs[jumlahMahasiswa].nama 
                     >> mhs[jumlahMahasiswa].tugas >> mhs[jumlahMahasiswa].uts 
                     >> mhs[jumlahMahasiswa].uas) {
        
        double nilaiTugas = hitungKomponenRekursif(mhs[jumlahMahasiswa].tugas, 0.30, 1);
        double nilaiUTS   = hitungKomponenRekursif(mhs[jumlahMahasiswa].uts, 0.30, 1);
        double nilaiUAS   = hitungKomponenRekursif(mhs[jumlahMahasiswa].uas, 0.40, 1);
        
        mhs[jumlahMahasiswa].nilaiAkhir = nilaiTugas + nilaiUTS + nilaiUAS;
        mhs[jumlahMahasiswa].grade = tentukanGrade(mhs[jumlahMahasiswa].nilaiAkhir);
        
        jumlahMahasiswa++;
        if (jumlahMahasiswa >= 100) break;
    }
    fileInput.close();

    int pilihan;
    do {
        cout << "\n=========================================\n";
        cout << "   SISTEM ANALISIS NILAI MAHASISWA       \n";
        cout << "=========================================\n";
        cout << "1. Tampilkan Semua Data\n";
        cout << "2. Cari Mahasiswa Berdasarkan NIM\n";
        cout << "3. Cari Mahasiswa Nilai Akhir Terendah\n";
        cout << "4. Simpan Hasil Analisis ke File & Keluar\n";
        cout << "Pilihan Anda: ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "\n-----------------------------------------------------------------------\n";
            cout << left << setw(10) << "NIM" << setw(20) << "Nama" << setw(8) << "Tugas" 
                 << setw(8) << "UTS" << setw(8) << "UAS" << setw(12) << "Nilai Akhir" << "Grade\n";
            cout << "-----------------------------------------------------------------------\n";
            for (int i = 0; i < jumlahMahasiswa; i++) {
                cout << left << setw(10) << mhs[i].nim << setw(20) << mhs[i].nama 
                     << setw(8) << mhs[i].tugas << setw(8) << mhs[i].uts << setw(8) << mhs[i].uas 
                     << setw(12) << fixed << setprecision(2) << mhs[i].nilaiAkhir << mhs[i].grade << "\n";
            }
        } 
        else if (pilihan == 2) {
            string cariNim;
            cout << "Masukkan NIM yang dicari: ";
            cin >> cariNim;
            bool ditemukan = false;
            for (int i = 0; i < jumlahMahasiswa; i++) {
                if (mhs[i].nim == cariNim) {
                    cout << "\nData Ditemukan!\n";
                    cout << "NIM         : " << mhs[i].nim << "\n";
                    cout << "Nama        : " << mhs[i].nama << "\n";
                    cout << "Nilai Akhir : " << fixed << setprecision(2) << mhs[i].nilaiAkhir << "\n";
                    cout << "Grade       : " << mhs[i].grade << "\n";
                    ditemukan = true;
                    break;
                }
            }
            if (!ditemukan) {
                cout << "Data dengan NIM " << cariNim << " tidak ditemukan.\n";
            }
        } 
        else if (pilihan == 3) {
            if (jumlahMahasiswa == 0) {
                cout << "Belum ada data mahasiswa.\n";
            } else {
                int indeksTerendah = 0;
                for (int i = 1; i < jumlahMahasiswa; i++) {
                    if (mhs[i].nilaiAkhir < mhs[indeksTerendah].nilaiAkhir) {
                        indeksTerendah = i;
                    }
                }
                cout << "\nMahasiswa dengan Nilai Akhir Terendah:\n";
                cout << "NIM         : " << mhs[indeksTerendah].nim << "\n";
                cout << "Nama        : " << mhs[indeksTerendah].nama << "\n";
                cout << "Nilai Akhir : " << fixed << setprecision(2) << mhs[indeksTerendah].nilaiAkhir << "\n";
                cout << "Grade       : " << mhs[indeksTerendah].grade << "\n";
            }
        }
    } while (pilihan != 4);

    double totalNA = 0;
    for (int i = 0; i < jumlahMahasiswa; i++) {
        totalNA += mhs[i].nilaiAkhir;
    }
    double rataRata = (jumlahMahasiswa > 0) ? (totalNA / jumlahMahasiswa) : 0;

    ofstream fileOutput("hasil_analisis_nilai.txt");
    
    fileOutput << "=======================================================================\n";
    fileOutput << "                  HASIL REKAPITULASI NILAI MAHASISWA                  \n";
    fileOutput << "=======================================================================\n";
    fileOutput << left << setw(10) << "NIM" << setw(20) << "Nama" << setw(8) << "Tugas" 
               << setw(8) << "UTS" << setw(8) << "UAS" << setw(12) << "Nilai Akhir" << "Grade\n";
    fileOutput << "-----------------------------------------------------------------------\n";
    
    for (int i = 0; i < jumlahMahasiswa; i++) {
        fileOutput << left << setw(10) << mhs[i].nim << setw(20) << mhs[i].nama 
                   << setw(8) << mhs[i].tugas << setw(8) << mhs[i].uts << setw(8) << mhs[i].uas 
                   << setw(12) << fixed << setprecision(2) << mhs[i].nilaiAkhir << mhs[i].grade << "\n";
    }
    
    fileOutput << "-----------------------------------------------------------------------\n";
    fileOutput << "Rata-rata Nilai Akhir Seluruh Mahasiswa: " << fixed << setprecision(2) << rataRata << "\n";
    fileOutput << "=======================================================================\n";
    
    fileOutput.close();
    cout << "\nHasil analisis berhasil disimpan ke 'hasil_analisis_nilai.txt'. Program selesai.\n";

    return 0;
}
