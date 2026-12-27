#include <iostream>
#include <iomanip>
#include <string>
#include "HEADER.h"
using namespace std;

Parent* createParent(const string& id, const string& nama, const string& alamat) {
    Parent* node = new Parent;
    node->idPelanggan = id;
    node->namaPelanggan = nama;
    node->alamat = alamat;
    node->firstChild = nullptr;
    node->next = nullptr;
    return node;
}

Child* createChild(const string& resi, const string& penerima, const string& tujuan, const string& status) {
    Child* node = new Child;
    node->noResi = resi;
    node->namaPenerima = penerima;
    node->tujuan = tujuan;
    node->status = status;
    node->next = nullptr;
    return node;
}

Parent* findParent(Parent* head, const string& id) {
    Parent* current = head;
    while (current != nullptr) {
        if (current->idPelanggan == id) return current;
        current = current->next;
    }
    return nullptr;
}
bool insertParent(Parent*& head, Parent* newParent) {
    if (newParent == nullptr) return false;
    if (findParent(head, newParent->idPelanggan) != nullptr) {
        delete newParent;
        return false;
    }

    if (head == nullptr) {
        head = newParent;
        return true;
    }

    Parent* current = head;
    while (current->next != nullptr) current = current->next;
    current->next = newParent;
    return true;
}
bool deleteParent(Parent*& head, const string& id) {
    Parent* current = head;
    Parent* previous = nullptr;

    while (current != nullptr && current->idPelanggan != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;

    if (previous == nullptr) head = current->next;
    else previous->next = current->next;

    Child* paket = current->firstChild;
    while (paket != nullptr) {
        Child* hapus = paket;
        paket = paket->next;
        delete hapus;
    }
    delete current;
    return true;
}
Child* findChild(Parent* parent, const string& noResi) {
    if (parent == nullptr) return nullptr;
    Child* current = parent->firstChild;
    while (current != nullptr) {
        if (current->noResi == noResi) return current;
        current = current->next;
    }
    return nullptr;
}
bool insertChild(Parent* parent, Child* newChild) {
    if (parent == nullptr || newChild == nullptr) return false;
    if (findChild(parent, newChild->noResi) != nullptr) {
        delete newChild;
        return false;
    }

    if (parent->firstChild == nullptr) {
        parent->firstChild = newChild;
        return true;
    }

    Child* current = parent->firstChild;
    while (current->next != nullptr) current = current->next;
    current->next = newChild;
    return true;
}
bool deleteChild(Parent* parent, const string& noResi) {
    if (parent == nullptr) return false;

    Child* current = parent->firstChild;
    Child* previous = nullptr;
    while (current != nullptr && current->noResi != noResi) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;

    if (previous == nullptr) parent->firstChild = current->next;
    else previous->next = current->next;
    delete current;
    return true;
}
void printChild(Parent* parent) {
    if (parent == nullptr) {
        cout << "Data pelanggan tidak ditemukan.\n";
        return;
    }

    cout << "Pelanggan: " << parent->namaPelanggan
         << " (" << parent->idPelanggan << ")\n";
    Child* current = parent->firstChild;
    if (current == nullptr) {
        cout << "  Belum ada paket.\n";
        return;
    }

    while (current != nullptr) {
        cout << "  - Resi: " << current->noResi
             << " | Penerima: " << current->namaPenerima
             << " | Tujuan: " << current->tujuan
             << " | Status: " << current->status << "\n";
        current = current->next;
    }
}
void printAll(Parent* head) {
    cout << "\n========== DATA SISTEM PENGIRIMAN PAKET ==========\n";
    if (head == nullptr) {
        cout << "Belum ada data pelanggan.\n";
        return;
    }

    Parent* current = head;
    while (current != nullptr) {
        printChild(current);
        current = current->next;
    }
    cout << "==================================================\n";
}
void freeAll(Parent*& head) {
    while (head != nullptr) {
        Parent* hapus = head;
        head = head->next;
        Child* paket = hapus->firstChild;
        while (paket != nullptr) {
            Child* hapusPaket = paket;
            paket = paket->next;
            delete hapusPaket;
        }
        delete hapus;
    }
}
