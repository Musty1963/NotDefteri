#ifndef NOT_DEFTERI_HPP
#define NOT_DEFTERI_HPP

#include "ders_kaydi.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"
#include <memory>
#include <string>
#include <vector>

namespace okul {

    struct DersRaporu {
        std::string kod;
        std::string ad;
        int ogrenciSayisi = 0;
        double ortalama = 0.0;
        double enYuksek = 0.0;
        double enDusuk = 0.0;
    };

    class NotDefteri {
    public:
        bool ogrenciEkle(Ogrenci ogr);
        const Ogrenci* ogrenciBul(const std::string& no) const;

        std::shared_ptr<const DersTanimi> dersEkle(std::string kod, std::string ad, int kredi);
        std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

        DersKaydi* derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu);
        Karne* karneBul(const std::string& ogrenciNo);
        const Karne* karneBul(const std::string& ogrenciNo) const;

        const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
        const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const { return dersler_; }

        DersRaporu dersRaporuOlustur(const std::string& dersKodu) const;
        void ornekVeriEkle();

    private:
        Liste<Ogrenci> ogrenciler_;
        std::vector<std::shared_ptr<const DersTanimi>> dersler_;
        std::vector<Karne> karneler_;
    };

} // namespace okul

#endif