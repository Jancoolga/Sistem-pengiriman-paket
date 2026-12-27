#include <iostream>
#include <iomanip>
#include <string>
#include "HEADER.h"
using namespace std;

int main() {

    Parent* head = nullptr;

    insertParent(head, createParent("PL001", "Andi Saputra", "Bandung"));
    insertParent(head, createParent("PL002", "Bunga Lestari", "Cimahi"));
    insertParent(head, createParent("PL003", "Citra Maharani", "Sumedang"));

    insertChild(findParent(head, "PL001"),createChild("TRK001", "Dinda Putri", "Jakarta", "Dalam perjalanan"));
    insertChild(findParent(head, "PL001"),createChild("TRK002", "Fajar Nugraha", "Garut", "Paket diterima"));
    insertChild(findParent(head, "PL002"),createChild("TRK003", "Riko Pratama", "Surabaya", "Diproses"));
    insertChild(findParent(head, "PL002"),createChild("TRK004", "Nabila Azzahra", "Yogyakarta", "Dalam perjalanan"));
    insertChild(findParent(head, "PL003"),createChild("TRK005", "Sari Wulandari", "Bogor", "Diproses"));

    cout << "DATA AWAL";
    printAll(head);

    cout << "\nPENCARIAN PARENT PL002:\n";
    Parent* hasilParent = findParent(head, "PL002");
    if (hasilParent != nullptr)
        cout << "Ditemukan: " << hasilParent->namaPelanggan
             << " | Alamat: " << hasilParent->alamat << "\n";
    else
        cout << "Pelanggan tidak ditemukan.\n";

    cout << "\nPENCARIAN PAKET TRK004 MILIK PL002:\n";
    Child* hasilChild = findChild(findParent(head, "PL002"), "TRK004");
    if (hasilChild != nullptr)
        cout << "Ditemukan: " << hasilChild->namaPenerima
             << " | Tujuan: " << hasilChild->tujuan
             << " | Status: " << hasilChild->status << "\n";
    else
        cout << "Paket tidak ditemukan.\n";
    cout << "\nHAPUS PAKET TRK002 DARI PL001: ";
    cout << (deleteChild(findParent(head, "PL001"), "TRK002")
             ? "berhasil\n" : "gagal\n");

    cout << "HAPUS PELANGGAN PL003: ";
    cout << (deleteParent(head, "PL003") ? "berhasil\n" : "gagal\n");

    cout << "\nDATA SETELAH PENGHAPUSAN";
    printAll(head);

    freeAll(head);
    return 0;
}
