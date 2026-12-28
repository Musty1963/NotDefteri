#ifndef KARNE_HPP
#define KARNE_HPP

#include "ders_kaydi.hpp"
#include "ogrenci.hpp"
#include <memory>
#include <string>
#include <vector>

namespace okul {

    class Karne {
    public:
        explicit Karne(std::string ogrenciNo);

        const std::string& ogrenciNo() const { return ogrenciNo_; }
        const std::vector<DersKaydi>& kayitlar() const { return kayitlar_; }
        std::vector<DersKaydi>& kayitlar() { return kayitlar_; }

        DersKaydi& dersKaydiBulVeyaEkle(std::shared_ptr<const DersTanimi> ders);
        const DersKaydi* dersKaydiBul(const std::string& dersKodu) const;

        double gano() const;

    private:
        std::string ogrenciNo_;
        std::vector<DersKaydi> kayitlar_;
    };

} // namespace okul

#endif