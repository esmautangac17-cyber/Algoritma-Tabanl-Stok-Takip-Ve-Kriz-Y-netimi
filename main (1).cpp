/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// Raporda belirtilen Urun sinifi (class)
class Urun {
public:
    string kod;
    string ad;
    string kategori;      // Ham madde, Yari mamul, Bitmis urun
    int mevcutStok;
    int kritikEsik;
    int tedarikSuresi;    // Gun cinsinden
    double onemKatsayisi; // 1.0 - 5.0 arasi onem derecesi
    bool krizDurumu;
    double aciliyetPuani;

    // Yapici (Constructor) metot
    Urun(string k, string a, string kat, int mStok, int kEsik, int tSure, double oKatsayi) {
        kod = k;
        ad = a;
        kategori = kat;
        mevcutStok = mStok;
        kritikEsik = kEsik;
        tedarikSuresi = tSure;
        onemKatsayisi = oKatsayi;
        krizDurumu = false;
        aciliyetPuani = 0.0;
        krizVeAciliyetHesapla();
    }

    // Rapordaki 6.1 ve 6.2 algoritmasina gore kriz tespiti ve aciliyet puani hesaplama
    void krizVeAciliyetHesapla() {
        if (mevcutStok < kritikEsik) {
            krizDurumu = true;
            // Sifira bolunme hatasini onleme kontrolu
            int gecerliSure = (tedarikSuresi <= 0) ? 1 : tedarikSuresi;
            
            // Formül: ((Kritik Esik - Mevcut Stok) / Tedarik Suresi) * Onem Katsayisi
            aciliyetPuani = ((double)(kritikEsik - mevcutStok) / gecerliSure) * onemKatsayisi;
            
            // Raporda belirtilen maksimum 100 puan siniri
            if (aciliyetPuani > 100.0) {
                aciliyetPuani = 100.0;
            }
        } else {
            krizDurumu = false;
            aciliyetPuani = 0.0;
        }
    }
};

// Krizli urunleri aciliyet puanina gore buyukten kucuge (azalan) siralama fonksiyonu
bool puanaGoreSirala(const Urun& a, const Urun& b) {
    return a.aciliyetPuani > b.aciliyetPuani;
}

// Hatali sayi girislerini kontrol eden yardimci fonksiyon (6.3 Hata Kontrolu)
int guvenliIntAl(string mesaj, int minDeger) {
    int deger;
    while (true) {
        cout << mesaj;
        if (cin >> deger && deger >= minDeger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        } else {
            cout << "HATA: Lutfen en az " << minDeger << " olacak sekilde gecerli bir tam sayi girin!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

double guvenliDoubleAl(string mesaj, double minDeger, double maxDeger) {
    double deger;
    while (true) {
        cout << mesaj;
        if (cin >> deger && deger >= minDeger && deger <= maxDeger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        } else {
            cout << "HATA: Lutfen " << minDeger << " ile " << maxDeger << " arasinda gecerli bir sayi girin!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    vector<Urun> depo;

    // Test senaryolari icin baslangic ornek verileri (Rapor 6.3 ve 6.4'e uygun)
    depo.push_back(Urun("URN-101", "Su (500ml)", "Bitmis Urun", 210, 150, 2, 4.0));   // Normal durum (210 >= 150)
    depo.push_back(Urun("URN-102", "Un (50kg)", "Ham Madde", 20, 100, 4, 4.5));       // Kriz durumu -> Puan: 90.0
    depo.push_back(Urun("URN-103", "Seker (25kg)", "Ham Madde", 10, 120, 2, 5.0));    // Ust sinir testi -> Puan: 275 -> 100.0'a sabitlenir
    depo.push_back(Urun("URN-104", "Karton Kutu", "Yari Mamul", 45, 80, 5, 3.0));    // Kriz durumu -> Puan: 21.0

    int secim;

    // Raporda belirtilen do-while menu dongusu: do { ... } while (secim != 4);
    do {
        cout << "\n======================================================\n";
        cout << "  ALGORITMA TABANLI STOK TAKIP VE KRIZ YONETIM SISTEMI\n";
        cout << "======================================================\n";
        cout << "1. Tum Depo Urunlerini ve Durumlarini Listele\n";
        cout << "2. Yeni Urun Ekle\n";
        cout << "3. Stok Giris / Cikis Hareketi Yap\n";
        cout << "4. Kriz Analizi ve Tedarik Siparis Listesi Olustur (Cikis icin 5)\n";
        cout << "5. Cikis\n";
        cout << "------------------------------------------------------\n";
        
        secim = guvenliIntAl("Seciminiz (1-5): ", 1);

        if (secim == 1) {
            cout << "\n--- DEPO STOK LISTESI ---\n";
            cout << left << setw(10) << "KOD" 
                 << setw(16) << "URUN ADI" 
                 << setw(14) << "KATEGORI" 
                 << setw(10) << "STOK" 
                 << setw(10) << "ESIK" 
                 << "DURUM\n";
            cout << "----------------------------------------------------------------------\n";
            for (size_t i = 0; i < depo.size(); i++) {
                cout << left << setw(10) << depo[i].kod
                     << setw(16) << depo[i].ad
                     << setw(14) << depo[i].kategori
                     << setw(10) << depo[i].mevcutStok
                     << setw(10) << depo[i].kritikEsik
                     << (depo[i].krizDurumu ? "KRIZ VAR!" : "Normal") << "\n";
            }
        } 
        else if (secim == 2) {
            string kod, ad, kategori;
            cout << "\n--- YENI URUN EKLEME ---\n";
            cout << "Urun Kodu (Orn: URN-105): ";
            getline(cin, kod);
            cout << "Urun Adi: ";
            getline(cin, ad);
            cout << "Kategori (Ham Madde / Yari Mamul / Bitmis Urun): ";
            getline(cin, kategori);

            int mStok = guvenliIntAl("Mevcut Stok Miktari: ", 0);
            int kEsik = guvenliIntAl("Kritik Esik Seviyesi: ", 1);
            int tSure = guvenliIntAl("Tedarik Suresi (Gun): ", 1);
            double oKatsayi = guvenliDoubleAl("Onem Katsayisi (1.0 - 5.0): ", 1.0, 5.0);

            Urun yeniUrun(kod, ad, kategori, mStok, kEsik, tSure, oKatsayi);
            depo.push_back(yeniUrun);

            cout << "\nUrun basariyla eklendi. ";
            if (yeniUrun.krizDurumu) {
                cout << "UYARI: KRIZ VAR! (Aciliyet Puani: " << fixed << setprecision(2) << yeniUrun.aciliyetPuani << ")\n";
            } else {
                cout << "Stok durumu normal.\n";
            }
        } 
        else if (secim == 3) {
            cout << "\n--- STOK HAREKETI (GIRIS / CIKIS) ---\n";
            string arananKod;
            cout << "Islem yapilacak Urun Kodu: ";
            getline(cin, arananKod);

            bool bulundu = false;
            for (size_t i = 0; i < depo.size(); i++) {
                if (depo[i].kod == arananKod) {
                    bulundu = true;
                    cout << "Secilen Urun: " << depo[i].ad << " | Mevcut Stok: " << depo[i].mevcutStok << "\n";
                    int islemTipi = guvenliIntAl("1- Stok Girisi (+) | 2- Stok Cikisi (-): ", 1);

                    if (islemTipi == 1) {
                        int eklenen = guvenliIntAl("Eklenecek miktar: ", 1);
                        depo[i].mevcutStok += eklenen;
                    } else if (islemTipi == 2) {
                        int cikan = guvenliIntAl("Cikarilacak miktar: ", 1);
                        if (cikan > depo[i].mevcutStok) {
                            cout << "HATA: Mevcut stoktan fazla cikis yapilamaz!\n";
                        } else {
                            depo[i].mevcutStok -= cikan;
                        }
                    } else {
                        cout << "Gecersiz islem tipi!\n";
                    }

                    // Stok degistigi icin kriz ve aciliyet durumunu yeniden hesapla
                    depo[i].krizVeAciliyetHesapla();
                    cout << "Guncel Stok: " << depo[i].mevcutStok 
                         << " | Yeni Durum: " << (depo[i].krizDurumu ? "KRIZ VAR!" : "Normal") << "\n";
                    break;
                }
            }
            if (!bulundu) {
                cout << "HATA: Bu koda sahip bir urun bulunamadi.\n";
            }
        } 
        else if (secim == 4) {
            vector<Urun> krizListesi;

            // Krizli urunleri ayikla
            for (size_t i = 0; i < depo.size(); i++) {
                depo[i].krizVeAciliyetHesapla();
                if (depo[i].krizDurumu) {
                    krizListesi.push_back(depo[i]);
                }
            }

            cout << "\n======================================================\n";
            cout << "      ACIL TEDARIK SIPARIS LISTESI (KRIZ RAPORU)\n";
            cout << "======================================================\n";

            if (krizListesi.empty()) {
                cout << "Harika! Su an kritik esik altinda krizli urun bulunmuyor.\n";
            } else {
                // Aciliyet puanina gore buyukten kucuge sirala
                sort(krizListesi.begin(), krizListesi.end(), puanaGoreSirala);

                cout << left << setw(6) << "SIRA"
                     << setw(10) << "KOD"
                     << setw(16) << "URUN ADI"
                     << setw(10) << "STOK/ESIK"
                     << setw(12) << "ACILIYET"
                     << "ALARM\n";
                cout << "----------------------------------------------------------------------\n";

                for (size_t i = 0; i < krizListesi.size(); i++) {
                    string stokOrani = to_string(krizListesi[i].mevcutStok) + "/" + to_string(krizListesi[i].kritikEsik);
                    cout << left << setw(6) << (i + 1)
                         << setw(10) << krizListesi[i].kod
                         << setw(16) << krizListesi[i].ad
                         << setw(10) << stokOrani
                         << setw(12) << fixed << setprecision(2) << krizListesi[i].aciliyetPuani
                         << "KRIZ VAR!\n";
                }
                cout << "\n* Not: Aciliyet puani en yuksek olan 1. siradaki urune oncelikli siparis verilmelidir.\n";
            }
        } 
        else if (secim != 5) {
            cout << "Gecersiz secim! Lutfen 1 ile 5 arasinda bir deger girin.\n";
        }

    } while (secim != 5);

    cout << "\nSistemden cikis yapildi. Iyi calismalar!\n";
    return 0;
}