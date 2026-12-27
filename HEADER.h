#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED
#include <string>
#include <iostream>
using namespace std;


struct Child{
    string noResi;
    string namaPenerima;
    string tujuan;
    string status;
    Child* next;
};

struct Parent{
    string idPelanggan;
    string namaPelanggan;
    string alamat;
    Child* firstChild;
    Parent* next;
};

Parent* createParent(const string& id, const string& nama, const string& alamat);
bool insertParent(Parent*& head, Parent* newParent);
bool deleteParent(Parent*& head, const string& id);
Parent* findParent(Parent* head, const string& id);
Child* createChild(const string& resi, const string& penerima, const string& tujuan, const string& status);
bool insertChild(Parent* parent, Child* newChild);
bool deleteChild(Parent* parent, const string& noResi);
Child* findChild(Parent* parent, const string& noResi);
void printChild(Parent* parent);
void printAll(Parent* head);
void freeAll(Parent*& head);



#endif // HEADER_H_INCLUDED
