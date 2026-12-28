#include "karne.hpp"
#include <utility>

namespace okul {

    Karne::Karne(std::string ogrenciNo) : ogrenciNo_(std::move(ogrenciNo)) {}

    DersKaydi& Karne::dersKaydiBulVeyaEkle(std::shared_ptr<const DersTanimi> ders) {
        for (auto& kayit : kayitlar_) {
            if (kayit.ders()->kod == ders->kod) {
                return kayit;
            }
        }
        kayitlar_.emplace_back(std::move(ders));
        return kayitlar_.back();
    }

    const DersKaydi* Karne::dersKaydiBul(const std::string& dersKodu) const {
        for (const auto& kayit : kayitlar_) {
            if (kayit.ders()->kod == dersKodu) {
                return &kayit;
            }
        }
        return nullptr;
    }

    double Karne::gano() const {
        double agirlikliToplam = 0.0;
        int toplamKredi = 0;

        for (const auto& kayit : kayitlar_) {
            int kredi = kayit.ders()->kredi;
            if (kredi > 0) {
                agirlikliToplam += harfKatsayisi(kayit.harfNotu()) * kredi;
                toplamKredi += kredi;
            }
        }

        if (toplamKredi == 0) {
            return 0.0;
        }
        return agirlikliToplam / toplamKredi;
    }

} // namespace okul