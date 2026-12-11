#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

class Metin{
  private:
    char* veri;
    int uzunluk = 0;
  public:
    friend ostream& operator<<(ostream& cikti, const Metin& m){
        cikti << m.veri;
        return cikti;
    }
    friend istream& operator>>(istream& giris, Metin& m){
        char gecici[1000];
        giris >> gecici;
        delete[] m.veri;
        m.uzunluk = strlen(gecici);
        m.veri = new char[m.uzunluk + 1];
        strcpy(m.veri, gecici);
        return giris;
    }
    char& operator[](int indeks){
        if (indeks < 0 || indeks > this->uzunluk) return this->veri[this->uzunluk + 1]; // \0 geri verir
        return this->veri[indeks];
    }
    friend Metin operator+(const Metin& m1, const Metin& m2){
        Metin yeni;
        yeni.uzunluk = m1.uzunluk + m2.uzunluk;
        for (int i = 0; i < yeni.uzunluk; i++) for (int j = 0; j < m1.uzunluk; j++) yeni.veri[i] = m1.veri[j];
        for (int i = 0; i < yeni.uzunluk - m1.uzunluk; i++) for (int j = 0; j < m2.uzunluk; j++) yeni.veri[i] = m2.veri[j];
        return yeni;
    }
    const char* cStr(){
        return this->veri;
    }
    int boyut(){
        return this->uzunluk;
    }
    bool bosmu(){
        if (this->veri[0] == '\0') return true;
        return false;
    }
    void uzunlukYazdir(){
        cout << this->uzunluk << endl;
    }
    void veriYazdir(){
        for (int i = 0; i < this->uzunluk; i++) cout << this->veri[i];
        cout << endl;
    }
    Metin(){
        this->veri = new char[1];
        this->veri[0] = '\0';
        this->uzunluk = 0;
    }
    Metin(char c){
        this->veri = new char[2];
        this->veri[0] = c;
        this->veri[1] = '\0';
        this->uzunluk = 1;
    }
    Metin(const char* str){
        if (str == nullptr){
            this->veri = new char[1];
            this->veri[0] = '\0';
            this->uzunluk = 0;
            return;
        }

        int str_uzunluk = 0;
        char c = ' ';
        while (c != '\0'){
            c = str[str_uzunluk];
            str_uzunluk++;
        }
        this->veri = new char[str_uzunluk];
        this->uzunluk = str_uzunluk - 1;
        int i = 0;
        char ch = ' ';
        while (ch != '\0'){
            ch = str[i];
            this->veri[i] = ch;
            i++;
        }
    }
    ~Metin(){
        delete[] this->veri;
    }
};

int main(){
    Metin m1;
    cin >> m1;
    cout << "Girilen metin: " << m1 << endl;
    cout << m1[312321] << endl;
    cout << m1[1] << endl;
    return 0;
}
