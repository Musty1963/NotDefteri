#include "not_defteri.hpp"
#include <utility>

namespace okul {

bool NotDefteri::ogrenciEkle(Ogrenci ogr) {
    if (!ogr.gecerliMi() || ogrenciBul(ogr.no()) != nullptr) {
        return false;
    }
    karneler_.emplace_back(ogr.no());
    ogrenciler_.ekleSona(std::move(ogr));
    return true;
}

const Ogrenci* NotDefteri::ogrenciBul(const std::string& no) const {
    for (const auto& o : ogrenciler_) {
        if (o.no() == no) {
            return &o;
        }
    }
    return nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(std::string kod, std::string ad, int kredi) {
    auto mevcut = dersBul(kod);
    if (mevcut) {
        return mevcut;
    }
    if (kod.empty() || ad.empty() || kredi <= 0) {
        return nullptr;
    }
    auto yeniDers = std::make_shared<DersTanimi>(DersTanimi{std::move(kod), std::move(ad), kredi});
    dersler_.push_back(yeniDers);
    return yeniDers;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) {
            return d;
        }
    }
    return nullptr;
}

DersKaydi* NotDefteri::derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu) {
    auto ders = dersBul(dersKodu);
    auto* karne = karneBul(ogrenciNo);
    if (!ders || !karne) {
        return nullptr;
    }
    return &(karne->dersKaydiBulVeyaEkle(ders));
}

Karne* NotDefteri::karneBul(const std::string& ogrenciNo) {
    for (auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

const Karne* NotDefteri::karneBul(const std::string& ogrenciNo) const {
    for (const auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

DersRaporu NotDefteri::dersRaporuOlustur(const std::string& dersKodu) const {
    DersRaporu rapor;
    auto ders = dersBul(dersKodu);
    if (!ders) {
        return rapor;
    }

    rapor.kod = ders->kod;
    rapor.ad = ders->ad;

    double toplam = 0.0;
    bool ilk = true;

    for (const auto& k : karneler_) {
        const auto* kayit = k.dersKaydiBul(dersKodu);
        if (kayit) {
            double ort = kayit->ortalama();
            toplam += ort;
            ++rapor.ogrenciSayisi;

            if (ilk) {
                rapor.enYuksek = ort;
                rapor.enDusuk = ort;
                ilk = false;
            } else {
                if (ort > rapor.enYuksek) rapor.enYuksek = ort;
                if (ort < rapor.enDusuk) rapor.enDusuk = ort;
            }
        }
    }

    if (rapor.ogrenciSayisi > 0) {
        rapor.ortalama = toplam / rapor.ogrenciSayisi;
    }
    return rapor;
}

void NotDefteri::ornekVeriEkle() {
    dersEkle("BILB2001", "Yazılım Geliştirme I", 5);
    dersEkle("MATB1002", "Matematik II", 4);

    ogrenciEkle(Ogrenci("202612345", "Ayşe", "Yılmaz"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Kaya"));

    if (auto* k = derseKaydet("202612345", "BILB2001")) {
        *k += std::make_unique<Sinav>("Ara Sınav", 40.0, 78.0);
        *k += std::make_unique<Odev>("Lab Ödevleri", 20.0, 90.0, 1);
        *k += std::make_unique<Proje>("Dönem Projesi", 40.0, 85.0, 90.0);
    }

    if (auto* k = derseKaydet("202612346", "BILB2001")) {
        *k += std::make_unique<Sinav>("Ara Sınav", 40.0, 65.0);
        *k += std::make_unique<Odev>("Lab Ödevleri", 20.0, 75.0, 0);
        *k += std::make_unique<Proje>("Dönem Projesi", 40.0, 70.0, 80.0);
    }
}

} // namespace okul