#include "ders_kaydi.hpp"
#include <cmath>
#include <utility>

namespace okul {

    std::string harfNotuHesapla(double ortalama) {
        // float kusurati 89.999 gelirse esik kacmasin
        double yuvarlanmis = std::round(ortalama * 100.0) / 100.0;

        struct Esik {
            double alt;
            const char* harf;
        };
        static const Esik tablo[] = {
            {90.0, "AA"}, {85.0, "BA"}, {80.0, "BB"},
            {75.0, "CB"}, {70.0, "CC"}, {65.0, "DC"},
            {60.0, "DD"}, {50.0, "FD"}
        };

        for (const auto& e : tablo) {
            if (yuvarlanmis >= e.alt) {
                return e.harf;
            }
        }
        return "FF";
    }

    double harfKatsayisi(const std::string& harf) {
        if (harf == "AA") return 4.00;
        if (harf == "BA") return 3.50;
        if (harf == "BB") return 3.00;
        if (harf == "CB") return 2.50;
        if (harf == "CC") return 2.00;
        if (harf == "DC") return 1.50;
        if (harf == "DD") return 1.00;
        if (harf == "FD") return 0.50;
        return 0.00;
    }

    DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
        : ders_(std::move(ders)) {}

    DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> deg) {
        if (deg) {
            bilesenler_.push_back(std::move(deg));
        }
        return *this;
    }

    double DersKaydi::toplamAgirlik() const {
        double toplam = 0.0;
        for (const auto& b : bilesenler_) {
            toplam += b->agirlik();
        }
        return toplam;
    }

    double DersKaydi::ortalama() const {
        double toplam = 0.0;
        for (const auto& b : bilesenler_) {
            toplam += b->puan() * b->agirlik() / 100.0;
        }
        return toplam;
    }

    std::string DersKaydi::harfNotu() const {
        return harfNotuHesapla(ortalama());
    }

} // namespace okul