#include "ogrenci.hpp"
#include <cctype>
#include <utility>

namespace okul {

    Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad)
        : no_(std::move(no)), ad_(std::move(ad)), soyad_(std::move(soyad)) {}

    bool Ogrenci::gecerliMi() const {
        if (no_.size() != 9 || ad_.empty() || soyad_.empty()) {
            return false;
        }
        for (char c : no_) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        return true;
    }

    std::ostream& operator<<(std::ostream& os, const Ogrenci& ogr) {
        os << ogr.ad_ << " " << ogr.soyad_ << " (" << ogr.no_ << ")";
        return os;
    }

} // namespace okul