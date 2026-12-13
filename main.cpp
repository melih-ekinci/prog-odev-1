/*
 * T.C. SAKARYA ÜNİVERSİTESİ - Bilgisayar Mühendisliği Bölümü
 * Programlamaya Giriş Dersi Ödevi: Dinamik Bellek Yönetimli "Metin" Sınıfı
 * Kısıtlamalar: std::string ve statik char dizisi kullanılmadan, yalnızca new/delete[] ile tasarlanmıştır.
 */

#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

class Metin{
  private:
    char* veri;         // Dinamik karakter dizisini tutan işaretçi
    int uzunluk = 0;    // Null sonlandırıcı ('\0') hariç karakter sayısı

  public:
    // =========================================================================
    // 1. YAPICI (CONSTRUCTOR) VE YIKICI (DESTRUCTOR) FONKSİYONLAR
    // =========================================================================

    // Varsayılan yapıcı: Heap üzerinde 1 bayt yer ayırarak boş metin oluşturur
    Metin(){
        this->veri = new char[1];
        this->veri[0] = '\0';
        this->uzunluk = 0;
    }

    // Tek karakterden yapıcı: Karakteri ve '\0' sonlandırıcısını dinamik belleğe yazar
    Metin(char c){
        this->veri = new char[2];
        this->veri[0] = c;
        this->veri[1] = '\0';
        this->uzunluk = 1;
    }

    // C-string (const char*) yapıcısı: Verilen metnin uzunluğunu hesaplayıp derin kopya oluşturur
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

    // Kopyalama yapıcısı (Copy Constructor - Deep Copy): Çift silme (double free) hatasını önlemek için bağımsız bellek ayırır
    Metin(const Metin& diger){
        this->uzunluk = diger.uzunluk;
        this->veri = new char[this->uzunluk + 1];
        strcpy(this->veri, diger.veri);
    }

    // Yıkıcı (Destructor): Nesne ömrü bittiğinde ayrılan dinamik diziyi belleğe iade eder
    ~Metin(){
        delete[] this->veri;
    }

    // =========================================================================
    // 2. AŞIRI YÜKLENMİŞ OPERATÖRLER (OPERATOR OVERLOADING)
    // =========================================================================

    // Çıkış akışı operatörü (cout << m)
    friend ostream& operator<<(ostream& cikti, const Metin& m){
        cikti << m.veri;
        return cikti;
    }

    // Giriş akışı operatörü (cin >> m): Statik dizi kullanmadan dinamik tampon ile okuma yapar
    friend istream& operator>>(istream& giris, Metin& m){
        char* gecici = new char[1024];
        giris >> gecici;
        delete[] m.veri;
        m.uzunluk = static_cast<int>(strlen(gecici));
        m.veri = new char[m.uzunluk + 1];
        strcpy(m.veri, gecici);
        delete[] gecici;
        return giris;
    }

    // İndeks operatörü (m[i]): Sınır dışı erişimde güvenli olarak '\0' referansı döndürür
    char& operator[](int indeks){
        if (indeks < 0 || indeks >= this->uzunluk) return this->veri[this->uzunluk];
        return this->veri[indeks];
    }

    // Toplama operatörü (m1 + m2): İki metni uç uca ekleyip yeni bir Metin nesnesi döndürür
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

    // Yerinde ekleme operatörü (m1 += m2): Mevcut nesneyi genişletir ve eski belleği temizler
    friend Metin& operator+=(Metin& m1, const Metin& m2){
        char* yeni = new char[m1.uzunluk + m2.uzunluk + 1];
        for (int i = 0; i < m1.uzunluk; i++) yeni[i] = m1.veri[i];
        for (int i = m1.uzunluk; i < m1.uzunluk + m2.uzunluk; i++) yeni[i] = m2.veri[i - m1.uzunluk];
        yeni[m1.uzunluk + m2.uzunluk] = '\0';
        m1.uzunluk += m2.uzunluk;
        delete[] m1.veri;
        m1.veri = yeni;
        return m1;
    }

    // Kopyalama atama operatörü (m1 = m2): Öz-atama (self-assign) kontrolü ile derin kopyalama yapar
    Metin& operator=(const Metin& m){
        if (&m == this) return *this;
        delete[] this->veri;
        this->uzunluk = m.uzunluk;
        this->veri = new char[this->uzunluk + 1];
        strcpy(this->veri, m.veri);
        return *this;
    }

    // C-string atama operatörü (m = "metin")
    Metin& operator=(const char cstr[]){
        if (this->veri == cstr) return *this;
        if (cstr == nullptr){
            delete[] this->veri;
            this->uzunluk = 0;
            this->veri = new char[1];
            this->veri[0] = '\0';
            return *this;
        }
        this->uzunluk = static_cast<int>(strlen(cstr));
        delete[] this->veri;
        this->veri = new char[this->uzunluk + 1];
        for (int i = 0; i < this->uzunluk; i++) this->veri[i] = cstr[i];
        this->veri[this->uzunluk] = '\0';
        return *this;
    }

    // Alfabetik karşılaştırma operatörleri (==, !=, <, >, >=, <=)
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

    // =========================================================================
    // 3. TEMEL BİLGİ VE KARŞILAŞTIRMA FONKSİYONLARI
    // =========================================================================

    // Karakter sayısını döndürür
    int boyut(){
        return this->uzunluk;
    }

    // Metnin boş olup olmadığını kontrol eder
    bool bosmu(){
        if (this->veri[0] == '\0') return true;
        return false;
    }

    // Ham C-string (const char*) işaretçisini döndürür
    const char* cStr(){
        return this->veri;
    }

    // Büyük-küçük harf duyarlı eşitlik kontrolü
    bool esitMi(const Metin& m){
        return strcmp(this->veri, m.veri) == 0;
    }

    // Büyük-küçük harf duyarsız eşitlik kontrolü
    bool esitMiBuyukKucukHarfSiz(const Metin& m){
        if (this->uzunluk != m.uzunluk) return false;
        for (int i = 0; i < this->uzunluk; i++){
            if (tolower(static_cast<unsigned char>(this->veri[i])) != tolower(static_cast<unsigned char>(m.veri[i]))) return false;
        }
        return true;
    }

    // Sözlük sırasına göre karşılaştırma yapar (eşitse 0, küçükse <0, büyükse >0)
    int karsilastir(const Metin& m){
        return strcmp(this->veri, m.veri);
    }

    // Uzunluğu ekrana yazdırır
    void uzunlukYazdir(){
        cout << this->uzunluk << endl;
    }

    // Karakterleri tek tek ekrana yazdırır
    void veriYazdir(){
        for (int i = 0; i < this->uzunluk; i++) cout << this->veri[i];
        cout << endl;
    }

    // =========================================================================
    // 4. ARAMA, PARÇALAMA VE BİRLEŞTİRME FONKSİYONLARI
    // =========================================================================

    // Alt metnin ilk geçtiği başlangıç indeksini bulur (bulunamazsa -1)
    int bul(const Metin& m){
        if (m.uzunluk <= 0) return 0;
        if (m.uzunluk > this->uzunluk) return -1;
        int dogru_harfler = 0;
        int bulundugu_yer = -1;
        for (int i = 0; i <= this->uzunluk - m.uzunluk; i++){
            if (m.veri[0] == this->veri[i]) for (int j = 0; j < m.uzunluk; j++){
                if (this->veri[i + j] != m.veri[j]) break;
                dogru_harfler++;
            }
            if (dogru_harfler == m.uzunluk){
                bulundugu_yer = i;
                break;
            }
            else dogru_harfler = 0;
        }
        return bulundugu_yer;
    }

    // Alt metnin sondan başlayarak ilk geçtiği indeksi bulur
    int bulSondan(const Metin& m){
        if (m.uzunluk <= 0) return 0;
        if (m.uzunluk > this->uzunluk) return -1;
        int dogru_harfler = 0;
        int bulundugu_yer = -1;
        for (int i = this->uzunluk - m.uzunluk; i >= 0; i--){
            if (m.veri[0] == this->veri[i]) for (int j = 0; j < m.uzunluk; j++){
                if (this->veri[i + j] != m.veri[j]) break;
                dogru_harfler++;
            }
            if (dogru_harfler == m.uzunluk){
                bulundugu_yer = i;
                break;
            }
            else dogru_harfler = 0;
        }
        return bulundugu_yer;
    }

    // Alt metnin mevcut metin içinde bulunup bulunmadığını döndürür
    bool icerir(const Metin& m){
        return this->bul(m) != -1;
    }

    // Metnin belirtilen önek (prefix) ile başlayıp başlamadığını kontrol eder
    bool ileBaslar(const Metin& m){
        if (m.uzunluk > this->uzunluk) return false;
        for (int i = 0; i < m.uzunluk; i++){
            if (this->veri[i] != m.veri[i]) return false;
        }
        return true;
    }

    // Metnin belirtilen sonek (suffix) ile bitip bitmediğini kontrol eder
    bool ileBiter(const Metin& m){
        if (m.uzunluk > this->uzunluk) return false;
        int fark = this->uzunluk - m.uzunluk;
        for (int i = 0; i < m.uzunluk; i++){
            if (this->veri[fark + i] != m.veri[i]) return false;
        }
        return true;
    }

    // Belirtilen başlangıç indeksinden itibaren verilen uzunlukta alt metin keser
    Metin altMetin(int bas, int uzunluk){
        Metin alt_metin;
        if (bas < 0 || bas + uzunluk > this->uzunluk || uzunluk <= 0) return alt_metin;
        alt_metin.uzunluk = uzunluk;
        delete[] alt_metin.veri;
        alt_metin.veri = new char[alt_metin.uzunluk + 1];
        for (int i = 0; i < alt_metin.uzunluk; i++) alt_metin.veri[i] = this->veri[bas + i];
        alt_metin.veri[alt_metin.uzunluk] = '\0';
        return alt_metin;
    }

    // Mevcut metni değiştirmeden birleştirilmiş yeni bir Metin döndürür
    Metin birlestir(const Metin& m){
        return *this + m;
    }

    // Verilen metni mevcut metnin sonuna yerinde ekler
    Metin& ekle(const Metin& m){
        return *this += m;
    }

    // Dizideki metinleri mevcut nesneyi ayraç olarak kullanarak uç uca birleştirir (join)
    Metin kat(const Metin dizi[], int sayi){
        Metin m;
        if (sayi <= 0 || dizi == nullptr) return m;
        for (int i = 0; i < sayi; i++){
            m += dizi[i];
            if (i == sayi - 1) continue;
            m += *this;
        }
        return m;
    }

    // =========================================================================
    // 5. DEĞİŞTİRME VE BÜYÜK/KÜÇÜK HARF DÖNÜŞÜMLERİ
    // =========================================================================

    // Metin içinde geçen tüm 'eski' alt metinlerini 'yeni' ile değiştirir
    Metin& degistir(const Metin& eski, const Metin& yeni){
        if (eski.uzunluk <= 0 || eski.uzunluk > this->uzunluk) return *this;
        Metin sonuc;
        int i = 0;
        while (i <= this->uzunluk - eski.uzunluk){
            bool eslesti = true;
            for (int j = 0; j < eski.uzunluk; j++) if (this->veri[i + j] != eski.veri[j]){
                eslesti = false;
                break;
            }
            if (eslesti){
                sonuc += yeni;
                i += eski.uzunluk;
            }
            else{
                sonuc += Metin(this->veri[i]);
                i++;
            }
        }
        while (i < this->uzunluk){
            sonuc += Metin(this->veri[i]);
            i++;
        }
        return *this = sonuc;
    }

    // Metni yerinde tersine çevirir
    Metin& tersine(){
        Metin yedek = *this;
        for (int i = 0; i < this->uzunluk / 2; i++){
            this->veri[i] = this->veri[this->uzunluk - 1 - i];
        }
        for (int i = this->uzunluk / 2; i < this->uzunluk; i++){
            this->veri[i] = yedek.veri[this->uzunluk - 1 - i];
        }
        return *this;
    }

    // Tüm harfleri büyük harfe dönüştürür
    Metin& buyukHarf(){
        for (int i = 0; i < this->uzunluk; i++) this->veri[i] = toupper(static_cast<unsigned char>(this->veri[i]));
        return *this;
    }

    // Tüm harfleri küçük harfe dönüştürür
    Metin& kucukHarf(){
        for (int i = 0; i < this->uzunluk; i++) this->veri[i] = tolower(static_cast<unsigned char>(this->veri[i]));
        return *this;
    }

    // İlk harfi büyük, geri kalan tüm harfleri küçük yapar (capitalize)
    Metin& basHarfBuyut(){
        if (this->uzunluk == 0) return *this;
        this->kucukHarf();
        this->veri[0] = toupper(static_cast<unsigned char>(this->veri[0]));
        return *this;
    }

    // Her kelimenin baş harfini büyük yapar (title case)
    Metin& kelimeleriBuyut(){
        this->basHarfBuyut();
        for (int i = 0; i < this->uzunluk; i++) if (this->veri[i] == ' ' && i != this->uzunluk - 1) this->veri[i + 1] = toupper(static_cast<unsigned char>(this->veri[i + 1]));
        return *this;
    }

    // =========================================================================
    // 6. KIRPMA, SAYMA, DOLDURMA, KONTROL VE SİLME FONKSİYONLARI
    // =========================================================================

    // Metnin sol başındaki boşluk karakterlerini temizler (ltrim)
    Metin& solKirp(){
        int bas = 0;
        while (bas < this->uzunluk && isspace(static_cast<unsigned char>(this->veri[bas]))) bas++;
        return *this = this->altMetin(bas, this->uzunluk - bas);
    }

    // Metnin sağ sonundaki boşluk karakterlerini temizler (rtrim)
    Metin& sagKirp(){
        int son = this->uzunluk - 1;
        while (son >= 0 && isspace(static_cast<unsigned char>(this->veri[son]))) son--;
        return *this = this->altMetin(0, son + 1);
    }

    // Metnin hem başındaki hem sonundaki boşlukları temizler (trim)
    Metin& kirp(){
        return this->solKirp().sagKirp();
    }

    // Belirtilen karakterin metin içinde kaç kez geçtiğini sayar
    int karakterSay(char c){
        int adet = 0;
        for (int i = 0; i < this->uzunluk; i++) if (this->veri[i] == c) adet++;
        return adet;
    }

    // Belirtilen alt metnin çakışmasız olarak kaç kez geçtiğini sayar
    int say(const Metin& m){
        if (m.uzunluk <= 0 || m.uzunluk > this->uzunluk) return 0;
        int adet = 0;
        int i = 0;
        while (i <= this->uzunluk - m.uzunluk){
            bool eslesti = true;
            for (int j = 0; j < m.uzunluk; j++) if (this->veri[i + j] != m.veri[j]){
                eslesti = false;
                break;
            }
            if (eslesti){
                adet++;
                i += m.uzunluk;
            }
            else i++;
        }
        return adet;
    }

    // Uzunluk n'den küçükse metni soldan 'c' karakteriyle doldurur (rjust)
    Metin& solaDoldur(int n, char c = ' '){
        if (n <= this->uzunluk) return *this;
        int eksik = n - this->uzunluk;
        Metin dolgu;
        for (int i = 0; i < eksik; i++) dolgu += Metin(c);
        return *this = dolgu + *this;
    }

    // Uzunluk n'den küçükse metni sağdan 'c' karakteriyle doldurur (ljust)
    Metin& sagaDoldur(int n, char c = ' '){
        if (n <= this->uzunluk) return *this;
        int eksik = n - this->uzunluk;
        for (int i = 0; i < eksik; i++) *this += Metin(c);
        return *this;
    }

    // Metni iki taraftan 'c' karakteriyle doldurarak n uzunluğunda ortalar (center)
    Metin& ortaDoldur(int n, char c = ' '){
        if (n <= this->uzunluk) return *this;
        int eksik = n - this->uzunluk;
        int sol = eksik / 2;
        int sag = eksik - sol;
        return this->solaDoldur(this->uzunluk + sol, c).sagaDoldur(this->uzunluk + sag, c);
    }

    // Tüm karakterlerin rakam (0-9) olup olmadığını kontrol eder
    bool hepsiRakamMi(){
        if (this->uzunluk == 0) return false;
        for (int i = 0; i < this->uzunluk; i++) if (!isdigit(static_cast<unsigned char>(this->veri[i]))) return false;
        return true;
    }

    // Tüm karakterlerin alfabetik harf olup olmadığını kontrol eder
    bool hepsiHarfMi(){
        if (this->uzunluk == 0) return false;
        for (int i = 0; i < this->uzunluk; i++) if (!isalpha(static_cast<unsigned char>(this->veri[i]))) return false;
        return true;
    }

    // Metindeki tüm harflerin büyük harf olup olmadığını kontrol eder
    bool hepsiBuyukMu(){
        if (this->uzunluk == 0) return false;
        bool harf_var = false;
        for (int i = 0; i < this->uzunluk; i++){
            if (isalpha(static_cast<unsigned char>(this->veri[i]))){
                harf_var = true;
                if (!isupper(static_cast<unsigned char>(this->veri[i]))) return false;
            }
        }
        return harf_var;
    }

    // Metindeki tüm harflerin küçük harf olup olmadığını kontrol eder
    bool hepsiKucukMu(){
        if (this->uzunluk == 0) return false;
        bool harf_var = false;
        for (int i = 0; i < this->uzunluk; i++){
            if (isalpha(static_cast<unsigned char>(this->veri[i]))){
                harf_var = true;
                if (!islower(static_cast<unsigned char>(this->veri[i]))) return false;
            }
        }
        return harf_var;
    }

    // Belirtilen başlangıç indeksinden itibaren 'miktar' adet karakteri siler (erase)
    Metin& karakterSil(int bas, int miktar){
        if (bas < 0 || bas >= this->uzunluk || miktar <= 0) return *this;
        if (bas + miktar > this->uzunluk) miktar = this->uzunluk - bas;
        return *this = this->altMetin(0, bas) + this->altMetin(bas + miktar, this->uzunluk - (bas + miktar));
    }

    // Metin içinde ilk geçen 'm' alt metnini bulur ve siler
    Metin& altMetinSil(const Metin& m){
        int indeks = this->bul(m);
        if (indeks == -1 || m.uzunluk <= 0) return *this;
        return this->karakterSil(indeks, m.uzunluk);
    }
};

// =============================================================================
// ZORUNLU 13 TEST SENARYOSU (MAIN FONKSİYONU)
// =============================================================================
int main(){
    cout << "=== TEST 1: YARATMA VE TEMEL BILGI ===" << endl;
    Metin bos;
    Metin m1("Sakarya");
    Metin tek('A');
    cout << "bosmu(): " << bos.bosmu() << " | m1: " << m1 << " | boyut(): " << m1.boyut() << " | cStr(): " << m1.cStr() << " | tek: " << tek << endl;

    cout << "\n=== TEST 2: OPERATORLER ===" << endl;
    Metin m2(" Universitesi");
    Metin birlesik = m1 + m2;
    cout << "m1 + m2: " << birlesik << endl;
    m1 += m2;
    cout << "m1 += m2: " << m1 << endl;
    cout << "m1[0]: " << m1[0] << " | m1[99] (sinir disi): [" << m1[99] << "]" << endl;

    cout << "\n=== TEST 3: KARSILASTIRMA ===" << endl;
    Metin k1("elma"), k2("ELMA"), k3("armut");
    cout << "esitMi: " << k1.esitMi(k2) << " | esitMiBuyukKucukHarfSiz: " << k1.esitMiBuyukKucukHarfSiz(k2) << endl;
    cout << "karsilastir(k1, k3): " << k1.karsilastir(k3) << " | (k1 > k3): " << (k1 > k3) << " | (k1 == k1): " << (k1 == k1) << endl;

    cout << "\n=== TEST 4: ARAMA ===" << endl;
    Metin arama("programlama ve algoritmalar");
    cout << "bul('ma'): " << arama.bul("ma") << " | bulSondan('ma'): " << arama.bulSondan("ma") << endl;
    cout << "icerir('algo'): " << arama.icerir("algo") << " | ileBaslar('prog'): " << arama.ileBaslar("prog") << " | ileBiter('lar'): " << arama.ileBiter("lar") << endl;

    cout << "\n=== TEST 5: PARCALAMA VE BIRLESTIRME ===" << endl;
    cout << "altMetin(0, 11): " << arama.altMetin(0, 11) << endl;
    Metin parca("C++");
    cout << "birlestir: " << parca.birlestir(" Dili") << endl;
    parca.ekle(" 2026");
    cout << "ekle: " << parca << endl;
    Metin ayrac("-");
    Metin kelimeler[] = {"Bilgisayar", "Muhendisligi", "Bolumu"};
    cout << "kat: " << ayrac.kat(kelimeler, 3) << endl;

    cout << "\n=== TEST 6: DEGISTIRME ===" << endl;
    Metin degisim("kedi ve kedi");
    cout << "degistir: " << degisim.degistir("kedi", "kopek") << endl;
    cout << "tersine: " << degisim.tersine() << endl;

    cout << "\n=== TEST 7: BUYUK / KUCUK HARF ===" << endl;
    Metin harf_test("c++ iLe NeSnE tAbAnLi");
    cout << "buyukHarf: " << harf_test.buyukHarf() << endl;
    cout << "kucukHarf: " << harf_test.kucukHarf() << endl;
    cout << "basHarfBuyut: " << harf_test.basHarfBuyut() << endl;
    cout << "kelimeleriBuyut: " << harf_test.kelimeleriBuyut() << endl;

    cout << "\n=== TEST 8: KIRPMA ===" << endl;
    Metin kirpilacak("   \t  merhaba dunya  \n  ");
    cout << "kirp: [" << kirpilacak.kirp() << "]" << endl;

    cout << "\n=== TEST 9: SAYMA ===" << endl;
    Metin sayilacak("ababa");
    cout << "karakterSay('a'): " << sayilacak.karakterSay('a') << " | say('aba'): " << sayilacak.say("aba") << endl;

    cout << "\n=== TEST 10: DOLDURMA ===" << endl;
    Metin dolgulu("42");
    cout << "solaDoldur: " << dolgulu.solaDoldur(5, '0') << endl;
    cout << "sagaDoldur: " << dolgulu.sagaDoldur(7, '.') << endl;
    cout << "ortaDoldur: " << dolgulu.ortaDoldur(11, '-') << endl;

    cout << "\n=== TEST 11: KONTROL ===" << endl;
    Metin rakam("2026"), harf("Sakarya"), buyuk("SAU"), kucuk("sau");
    cout << "hepsiRakamMi: " << rakam.hepsiRakamMi() << " | hepsiHarfMi: " << harf.hepsiHarfMi() << endl;
    cout << "hepsiBuyukMu: " << buyuk.hepsiBuyukMu() << " | hepsiKucukMu: " << kucuk.hepsiKucukMu() << endl;

    cout << "\n=== TEST 12: SILME ===" << endl;
    Metin silinecek("C++ ile bellek ve bellek yonetimi");
    cout << "karakterSil(4, 4): " << silinecek.karakterSil(4, 4) << endl;
    cout << "altMetinSil('bellek '): " << silinecek.altMetinSil("bellek ") << endl;

    cout << "\n=== TEST 13: ATAMA VE DEEP COPY DOGRULAMASI ===" << endl;
    Metin orijinal("Orijinal Veri");
    Metin kopya = orijinal;     // Copy constructor
    Metin atanan;
    atanan = orijinal;          // Copy assignment
    atanan = atanan;            // Self-assignment kontrolü
    orijinal[0] = 'X';          // Orijinal değiştiriliyor
    cout << "orijinal: " << orijinal << " | kopya: " << kopya << " | atanan: " << atanan << endl;

    return 0;
}
