#pragma once

#include <cstddef>
#include <utility>

class TableauNotes {
public:
    explicit TableauNotes(std::size_t taille)
        : donnees_{taille > 0 ? new double[taille]{} : nullptr},
          taille_{taille}
    {
    }

    ~TableauNotes()
    {
        delete[] donnees_;
    }

    // Constructeur de copie
    TableauNotes(const TableauNotes& autre)
        : donnees_{autre.taille_ > 0 ? new double[autre.taille_] : nullptr},
          taille_{autre.taille_}
    {
        for (std::size_t i{0}; i < taille_; ++i) {
            donnees_[i] = autre.donnees_[i];
        }
    }

    // Constructeur de déplacement
    TableauNotes(TableauNotes&& autre) noexcept
        : donnees_{autre.donnees_},
          taille_{autre.taille_}
    {
        autre.donnees_ = nullptr;
        autre.taille_ = 0;
    }

    // Fonction amie swap
    friend void swap(TableauNotes& a, TableauNotes& b) noexcept
    {
        using std::swap;
        swap(a.donnees_, b.donnees_);
        swap(a.taille_, b.taille_);
    }

    // Affectation par copie et échange
    TableauNotes& operator=(TableauNotes autre) noexcept
    {
        swap(*this, autre);
        return *this;
    }

    [[nodiscard]] std::size_t taille() const noexcept
    {
        return taille_;
    }

    double& operator[](std::size_t indice) noexcept
    {
        return donnees_[indice];
    }

    const double& operator[](std::size_t indice) const noexcept
    {
        return donnees_[indice];
    }

private:
    double* donnees_{nullptr};
    std::size_t taille_{0};
};
