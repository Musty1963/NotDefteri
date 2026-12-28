#ifndef DEGERLENDIRME_HPP
#define DEGERLENDIRME_HPP

#include <string>
#include <utility>

namespace okul {

    class Degerlendirme {
    public:
        Degerlendirme(std::string ad, double agirlik)
            : ad_(std::move(ad)), agirlik_(agirlik) {}

        // unique_ptr uzerinden silerken sizinti olmasin
        virtual ~Degerlendirme() = default;

        virtual double puan() const = 0;
        virtual std::string tur() const = 0;
        virtual std::string detay() const = 0;

        const std::string& ad() const { return ad_; }
        double agirlik() const { return agirlik_; }

    private:
        std::string ad_;
        double agirlik_;
    };

    class Sinav : public Degerlendirme {
    public:
        Sinav(std::string ad, double agirlik, double notu);

        double puan() const override;
        std::string tur() const override { return "Sınav"; }
        std::string detay() const override;

    private:
        double notu_;
    };

    class Odev : public Degerlendirme {
    public:
        Odev(std::string ad, double agirlik, double hamNot, int gecikmeGun);

        double puan() const override;
        std::string tur() const override { return "Ödev"; }
        std::string detay() const override;

    private:
        double hamNot_;
        int gecikmeGun_;
    };

    class Proje : public Degerlendirme {
    public:
        Proje(std::string ad, double agirlik, double raporNotu, double sunumNotu);

        double puan() const override;
        std::string tur() const override { return "Proje"; }
        std::string detay() const override;

    private:
        double raporNotu_;
        double sunumNotu_;
    };

} // namespace okul

#endif