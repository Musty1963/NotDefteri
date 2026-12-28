#ifndef LISTE_HPP
#define LISTE_HPP

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template <typename T>
struct Dugum {
    T veri;
    std::unique_ptr<Dugum<T>> sonraki;

    explicit Dugum(T v) : veri(std::move(v)), sonraki(nullptr) {}
};

template <typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->veri; }
    T* operator->() const { return &(dugum_->veri); }

    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator!=(const ListeYineleyici& diger) const {
        return dugum_ != diger.dugum_;
    }

    bool operator==(const ListeYineleyici& diger) const {
        return dugum_ == diger.dugum_;
    }

private:
    Dugum<T>* dugum_;
};

template <typename T>
class ListeConstYineleyici {
public:
    explicit ListeConstYineleyici(const Dugum<T>* dugum) : dugum_(dugum) {}

    const T& operator*() const { return dugum_->veri; }
    const T* operator->() const { return &(dugum_->veri); }

    ListeConstYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator!=(const ListeConstYineleyici& diger) const {
        return dugum_ != diger.dugum_;
    }

    bool operator==(const ListeConstYineleyici& diger) const {
        return dugum_ == diger.dugum_;
    }

private:
    const Dugum<T>* dugum_;
};

template <typename T>
class Liste {
public:
    Liste() = default;

    void ekleSona(T deger) {
        auto yeni = std::make_unique<Dugum<T>>(std::move(deger));
        Dugum<T>* ham = yeni.get();

        // move oncesi ham pointeri aliyorum, yoksa bos kalir
        if (!bas_) {
            bas_ = std::move(yeni);
        } else {
            son_->sonraki = std::move(yeni);
        }
        son_ = ham;
        ++boyut_;
    }

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }

    ListeYineleyici<T> begin() { return ListeYineleyici<T>(bas_.get()); }
    ListeYineleyici<T> end() { return ListeYineleyici<T>(nullptr); }

    ListeConstYineleyici<T> begin() const { return ListeConstYineleyici<T>(bas_.get()); }
    ListeConstYineleyici<T> end() const { return ListeConstYineleyici<T>(nullptr); }

private:
    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;
    std::size_t boyut_ = 0;
};

} // namespace okul

#endif