# NotDefteri — Öğrenci Not Yönetim Sistemi

Karadeniz Teknik Üniversitesi Bilgisayar Mühendisliği **BILB2001 (Yazılım Geliştirme I)** dersi kapsamında geliştirilen C++20 konsol uygulaması.

## Geliştirici
- **Ad Soyad:** Mustafa Mert Akın
- **Bölüm / Sınıf:** Bilgisayar Mühendisliği, 2. Sınıf (KTÜ)
- **Öğrenci No:** 453724

## Özellikler
- `okul` ad uzayı altında çekirdek kütüphane (`cekirdek`) ve konsol menüsü (`uygulama`)
- `Ogrenci` doğrulama ve karşılaştırma operatörleri (`==`, `<=>`)
- Kalıtım ve çok biçimlilik: `Degerlendirme` taban sınıfından `Sinav`, `Odev`, `Proje`
- Akıllı işaretçiler: `DersTanimi` için `std::shared_ptr<const DersTanimi>`, değerlendirmeler için `std::unique_ptr<Degerlendirme>`
- Özel şablon kap ve yineleyiciler: `Liste<T>`, `ListeYineleyici<T>`, `ListeConstYineleyici<T>`
- `cassert` tabanlı birim testleri (`testler`)
- Windows konsolunda UTF-8 kod sayfası desteği

## Derleme ve Test
```bash
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure