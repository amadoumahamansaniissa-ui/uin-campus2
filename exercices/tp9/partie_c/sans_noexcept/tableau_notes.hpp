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

    // Affectation par copie
    TableauNotes& operator=(const TableauNotes& autre)
    {
        if (this != &autre) {
            double* nouvellesDonnees =
                autre.taille_ > 0 ? new double[autre.taille_] : nullptr;

            for (std::size_t i{0}; i < autre.taille_; ++i) {
                nouvellesDonnees[i] = autre.donnees_[i];
            }

            delete[] donnees_;
            donnees_ = nouvellesDonnees;
            taille_ = autre.taille_;
        }

        return *this;
    }

    // Constructeur de déplacement sans noexcept
    TableauNotes(TableauNotes&& autre)
        : donnees_{autre.donnees_},
          taille_{autre.taille_}
    {
        autre.donnees_ = nullptr;
        autre.taille_ = 0;
    }

    // Affectation par déplacement sans noexcept
    TableauNotes& operator=(TableauNotes&& autre)
    {
        if (this != &autre) {
            delete[] donnees_;

            donnees_ = autre.donnees_;
            taille_ = autre.taille_;

            autre.donnees_ = nullptr;
            autre.taille_ = 0;
        }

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
