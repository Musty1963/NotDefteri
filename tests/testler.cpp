#include "degerlendirme.hpp"
#include "ders_kaydi.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "ogrenci.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#ifdef _WIN32
#include <windows.h>
#endif
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    okul::Ogrenci gecersiz("12", "", "Yılmaz");
    assert(!gecersiz.gecerliMi());

    okul::Ogrenci o1("202612345", "Ayşe", "Yılmaz");
    okul::Ogrenci o2("202612345", "Ayşe", "Farklı");
    assert(o1.gecerliMi());
    assert(o1 == o2);

    okul::Odev lab("Lab", 20.0, 90.0, 1);
    assert(std::abs(lab.puan() - 80.0) < 0.001);

    okul::Proje prj("Proje", 40.0, 85.0, 90.0);
    assert(std::abs(prj.puan() - 88.0) < 0.001);

    auto ders = std::make_shared<okul::DersTanimi>(okul::DersTanimi{"BILB2001", "YG I", 5});
    okul::DersKaydi kayit(ders);
    kayit += std::make_unique<okul::Sinav>("Ara Sınav", 40.0, 78.0);
    kayit += std::make_unique<okul::Odev>("Lab", 20.0, 90.0, 1);
    kayit += std::make_unique<okul::Proje>("Proje", 40.0, 85.0, 90.0);
    assert(std::abs(kayit.ortalama() - 82.4) < 0.001);
    assert(kayit.harfNotu() == "BB");

    assert(okul::harfNotuHesapla(89.999) == "AA");
    assert(okul::harfNotuHesapla(49.9) == "FF");

    okul::Liste<int> sayilar;
    assert(sayilar.bosMu());
    sayilar.ekleSona(10);
    sayilar.ekleSona(20);
    assert(sayilar.boyut() == 2);
    int toplam = 0;
    for (const auto& s : sayilar) {
        toplam += s;
    }
    assert(toplam == 30);

    okul::NotDefteri defter;
    defter.ornekVeriEkle();
    const auto* ayseKarne = defter.karneBul("202612345");
    assert(ayseKarne != nullptr);
    assert(std::abs(ayseKarne->gano() - 3.00) < 0.001);

    std::cout << "Tüm testler geçti!\n";
    return 0;
}