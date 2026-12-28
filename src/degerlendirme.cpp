#include "degerlendirme.hpp"
#include <iomanip>
#include <sstream>

namespace okul {

    static double sinirla(double deger) {
        if (deger < 0.0) return 0.0;
        if (deger > 100.0) return 100.0;
        return deger;
    }

    Sinav::Sinav(std::string ad, double agirlik, double notu)
        : Degerlendirme(std::move(ad), agirlik), notu_(notu) {}

    double Sinav::puan() const {
        return sinirla(notu_);
    }

    std::string Sinav::detay() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << puan();
        return oss.str();
    }

    Odev::Odev(std::string ad, double agirlik, double hamNot, int gecikmeGun)
        : Degerlendirme(std::move(ad), agirlik),
          hamNot_(hamNot),
          gecikmeGun_(gecikmeGun < 0 ? 0 : gecikmeGun) {}

    double Odev::puan() const {
        // gun basina 10 puan kiriyorum
        return sinirla(hamNot_ - 10.0 * gecikmeGun_);
    }

    std::string Odev::detay() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << puan();
        if (gecikmeGun_ > 0) {
            oss << " (ham " << std::setprecision(0) << hamNot_
                << ", " << gecikmeGun_ << " gün gecikme)";
        }
        return oss.str();
    }

    Proje::Proje(std::string ad, double agirlik, double raporNotu, double sunumNotu)
        : Degerlendirme(std::move(ad), agirlik),
          raporNotu_(raporNotu),
          sunumNotu_(sunumNotu) {}

    double Proje::puan() const {
        return sinirla(raporNotu_ * 0.4 + sunumNotu_ * 0.6);
    }

    std::string Proje::detay() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << puan();
        return oss.str();
    }

} // namespace okul