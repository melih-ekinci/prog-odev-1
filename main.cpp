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
        if (indeks < 0 || indeks >= this->uzunluk) return this->veri[this->uzunluk]; // \0 geri verir
        return this->veri[indeks];
    }
    friend Metin operator+(const Metin& m1, const Metin& m2){
        Metin yeni;
        delete[] yeni.veri;
        yeni.uzunluk = m1.uzunluk + m2.uzunluk;
        yeni.veri = new char[yeni.uzunluk + 1];
        for (int i = 0; i < m1.uzunluk; i++) yeni.veri[i] = m1.veri[i];
        for (int i = m1.uzunluk; i < yeni.uzunluk; i++) yeni.veri[i] = m2.veri[i - m1.uzunluk];
        yeni.veri[yeni.uzunluk] = '\0';
        return yeni;
    }
    friend Metin& operator+=(Metin& m1, const Metin& m2){
        char *yeni = new char[m1.uzunluk + m2.uzunluk + 1];
        for (int i = 0; i < m1.uzunluk; i++) yeni[i] = m1.veri[i];
        for (int i = m1.uzunluk; i < m1.uzunluk + m2.uzunluk; i++) yeni[i] = m2.veri[i - m1.uzunluk];
        yeni[m1.uzunluk + m2.uzunluk] = '\0';
        m1.uzunluk += m2.uzunluk;
        delete[] m1.veri;
        m1.veri = yeni;
        return m1;
    }
    Metin& operator=(const Metin& m){
        if(&m == this) return *this;
        delete[] this->veri;
        this->uzunluk = m.uzunluk;
        this->veri = new char[this->uzunluk + 1];
        strcpy(this->veri, m.veri);
        return *this;
    }
    Metin& operator=(const char cstr[]){
        if (this->veri == cstr) return *this;
        if (cstr == nullptr){
            delete[] this->veri;
            this->uzunluk = 0;
            this->veri = new char[1];
            this->veri[0] = '\0';
            return *this;
        }
        this->uzunluk = strlen(cstr);
        delete[] this->veri;
        this->veri = new char[this->uzunluk + 1];
        for (int i = 0; i < this->uzunluk; i++) this->veri[i] = cstr[i];
        this->veri[this->uzunluk] = '\0';
        return *this;
    }
    friend bool operator==(const Metin& m1, const Metin& m2){
        if (strcmp(m1.veri, m2.veri) == 0) return true;
        return false;
    }
    friend bool operator!=(const Metin& m1, const Metin& m2){
        if (strcmp(m1.veri, m2.veri) != 0) return true;
        return false;
    }
    friend bool operator<(const Metin& m1, const Metin& m2){
        if (strcmp(m1.veri, m2.veri) < 0) return true;
        return false;
    }
    friend bool operator>(const Metin& m1, const Metin& m2){
        if (strcmp(m1.veri, m2.veri) > 0) return true;
        return false;
    }
    friend bool operator>=(const Metin& m1, const Metin& m2){
        if (strcmp(m1.veri, m2.veri) >= 0) return true;
        return false;
    }
    friend bool operator<=(const Metin& m1, const Metin& m2){
        if (strcmp(m1.veri, m2.veri) <= 0) return true;
        return false;
    }
    const char* cStr(){
        return this->veri;
    }
    int bul(const Metin& m){
        if (m.uzunluk == 0) return 0;
        if (m.uzunluk > this->uzunluk) return -1;
        for (int i = 0; i < )
    }
    int bulSondan(const Metin& m){
        if (m.uzunluk == 0) return 0;
        if (m.uzunluk > this->uzunluk) return -1;
        for (int i = this->uzunluk; i >= 0; i--)
    }
    bool icerir(const char& c){
        for (int i = 0; i < this->uzunluk; i++) if (c == this->veri[i]) return true;
        return false;
    }
    int boyut(){
        return this->uzunluk;
    }
    bool bosmu(){
        if (this->veri[0] == '\0') return true;
        return false;
    }
    bool ileBaslar(const Metin& m){
        if (m.uzunluk > this->uzunluk) return false;
        for (int i = 0; i < m.uzunluk; i++) {
            if (this->veri[i] != m.veri[i]) return false;
        }
        return true;
    }
    bool ileBiter(const Metin& m){
        if (m.uzunluk > this->uzunluk) return false;
        int fark = this->uzunluk - m.uzunluk;
        for (int i = 0; i < m.uzunluk; i++) {
            if (this->veri[fark + i] != m.veri[i]) return false;
        }
        return true;
    }
    void uzunlukYazdir(){
        cout << this->uzunluk << endl;
    }
    void veriYazdir(){
        for (int i = 0; i < this->uzunluk; i++) cout << this->veri[i];
        cout << endl;
    }
    Metin(const Metin& diger){
        this->uzunluk = diger.uzunluk;
        this->veri = new char[this->uzunluk + 1];
        strcpy(this->veri, diger.veri);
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
    Metin m1 = "meoew";
    Metin m2 = m1;
    m1 = m1 = m1;
    cout << m1 << endl;
    cout << m2 << endl;
    cout << m1.bul('e') << endl;
    cout << m1.bulSondan('e') << endl;
    cout << m1.icerir('f') << endl;
    cout << m1.icerir('e') << endl;
    return 0;
}
