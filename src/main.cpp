#ifdef _WIN32
#include <windows.h>
#endif
#include "not_defteri.hpp"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

static int sayiOku(const std::string& istem) {
    int deger = 0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Geçerli bir sayı girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

static double ondalikOku(const std::string& istem) {
    double deger = 0.0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Geçerli bir sayı girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

static std::string satirOku(const std::string& istem) {
    std::string satir;
    std::cout << istem;
    std::getline(std::cin, satir);
    return satir;
}

static void menuYazdir() {
    std::cout << "\n====== NotDefteri ======\n"
              << "1) Öğrenci ekle\n"
              << "2) Ders tanımla\n"
              << "3) Derse kaydet\n"
              << "4) Not gir\n"
              << "5) Karne göster\n"
              << "6) Ders raporu\n"
              << "7) Örnek veri yükle\n"
              << "0) Çıkış\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    okul::NotDefteri defter;
    bool devam = true;

    while (devam) {
        menuYazdir();
        int secim = sayiOku("Seçiminiz: ");

        switch (secim) {
        case 1: {
            std::string no = satirOku("Öğrenci no (9 haneli): ");
            std::string ad = satirOku("Ad: ");
            std::string soyad = satirOku("Soyad: ");
            okul::Ogrenci ogr(no, ad, soyad);
            if (defter.ogrenciEkle(ogr)) {
                std::cout << "Eklendi: " << ogr << "\n";
            } else {
                std::cout << "Geçersiz bilgi veya bu numara zaten kayıtlı.\n";
            }
            break;
        }
        case 2: {
            std::string kod = satirOku("Ders kodu: ");
            std::string ad = satirOku("Ders adı: ");
            int kredi = sayiOku("Kredi: ");
            if (defter.dersEkle(kod, ad, kredi)) {
                std::cout << "Ders tanımlandı: " << kod << " " << ad << "\n";
            } else {
                std::cout << "Ders tanımlanamadı. Bilgileri kontrol edin.\n";
            }
            break;
        }
        case 3: {
            std::string no = satirOku("Öğrenci no: ");
            std::string kod = satirOku("Ders kodu: ");
            if (defter.derseKaydet(no, kod)) {
                std::cout << "Kayıt tamamlandı.\n";
            } else {
                std::cout << "Öğrenci veya ders bulunamadı.\n";
            }
            break;
        }
        case 4: {
            std::string no = satirOku("Öğrenci no: ");
            std::string kod = satirOku("Ders kodu: ");
            auto* kayit = defter.derseKaydet(no, kod);
            if (!kayit) {
                std::cout << "Öğrenci veya ders bulunamadı.\n";
                break;
            }
            std::cout << "Tür: 1) Sınav  2) Ödev  3) Proje\n";
            int tur = sayiOku("Seçim: ");
            std::string bilesenAd = satirOku("Değerlendirme adı: ");
            double agirlik = ondalikOku("Ağırlık (%): ");

            if (tur == 1) {
                double notu = ondalikOku("Sınav puanı: ");
                *kayit += std::make_unique<okul::Sinav>(bilesenAd, agirlik, notu);
            } else if (tur == 2) {
                double ham = ondalikOku("Ham puan: ");
                int gecikme = sayiOku("Gecikme günü: ");
                *kayit += std::make_unique<okul::Odev>(bilesenAd, agirlik, ham, gecikme);
            } else if (tur == 3) {
                double rapor = ondalikOku("Rapor puanı: ");
                double sunum = ondalikOku("Sunum puanı: ");
                *kayit += std::make_unique<okul::Proje>(bilesenAd, agirlik, rapor, sunum);
            } else {
                std::cout << "Geçersiz tür.\n";
                break;
            }

            if (std::abs(kayit->toplamAgirlik() - 100.0) > 0.01) {
                std::cout << "Uyarı: Şu an toplam ağırlık %"
                          << kayit->toplamAgirlik() << " (100 olmalı).\n";
            }
            std::cout << "Not kaydedildi.\n";
            break;
        }
        case 5: {
            std::string no = satirOku("Öğrenci no: ");
            const auto* ogr = defter.ogrenciBul(no);
            const auto* karne = defter.karneBul(no);
            if (!ogr || !karne) {
                std::cout << "Öğrenci bulunamadı.\n";
                break;
            }
            std::cout << "\nKarne: " << *ogr << "\n";
            for (const auto& kayit : karne->kayitlar()) {
                std::cout << kayit.ders()->kod << " " << kayit.ders()->ad
                          << " (" << kayit.ders()->kredi << " kredi)\n";
                for (const auto& b : kayit.bilesenler()) {
                    std::cout << "  " << std::left << std::setw(8) << b->tur()
                              << std::setw(18) << b->ad()
                              << "%" << std::setw(5) << static_cast<int>(b->agirlik())
                              << b->detay() << "\n";
                }
                std::cout << std::fixed << std::setprecision(1)
                          << "  Ortalama: " << kayit.ortalama()
                          << "  Harf: " << kayit.harfNotu() << "\n";
                if (std::abs(kayit.toplamAgirlik() - 100.0) > 0.01) {
                    std::cout << "  [Uyarı: ağırlık toplamı %"
                              << kayit.toplamAgirlik() << "]\n";
                }
            }
            std::cout << std::fixed << std::setprecision(2)
                      << "GANO: " << karne->gano() << "\n";
            break;
        }
        case 6: {
            std::string kod = satirOku("Ders kodu: ");
            auto rapor = defter.dersRaporuOlustur(kod);
            if (rapor.kod.empty()) {
                std::cout << "Ders bulunamadı.\n";
            } else if (rapor.ogrenciSayisi == 0) {
                std::cout << "Bu derse kayıtlı öğrenci yok.\n";
            } else {
                std::cout << std::fixed << std::setprecision(1)
                          << "\nRapor: " << rapor.kod << " " << rapor.ad << "\n"
                          << "Öğrenci sayısı: " << rapor.ogrenciSayisi << "\n"
                          << "Ortalama: " << rapor.ortalama << "\n"
                          << "En yüksek: " << rapor.enYuksek << "\n"
                          << "En düşük: " << rapor.enDusuk << "\n";
            }
            break;
        }
        case 7: {
            defter.ornekVeriEkle();
            std::cout << "Örnek veriler yüklendi.\n";
            break;
        }
        case 0:
            devam = false;
            break;
        default:
            std::cout << "Bilinmeyen seçim.\n";
            break;
        }
    }

    return 0;
}