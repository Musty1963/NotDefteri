#ifndef DERS_KAYDI_HPP
#define DERS_KAYDI_HPP

#include "degerlendirme.hpp"
#include <memory>
#include <string>
#include <vector>

namespace okul {

    struct DersTanimi {
        std::string kod;
        std::string ad;
        int kredi = 0;
    };

    std::string harfNotuHesapla(double ortalama);
    double harfKatsayisi(const std::string& harf);

    class DersKaydi {
    public:
        // ders tanimi kopyalanmasin diye shared_ptr tuttum
        explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

        DersKaydi& operator+=(std::unique_ptr<Degerlendirme> deg);

        const std::shared_ptr<const DersTanimi>& ders() const { return ders_; }
        const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const {
            return bilesenler_;
        }

        double toplamAgirlik() const;
        double ortalama() const;
        std::string harfNotu() const;

    private:
        std::shared_ptr<const DersTanimi> ders_;
        std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
    };

} // namespace okul

#endif