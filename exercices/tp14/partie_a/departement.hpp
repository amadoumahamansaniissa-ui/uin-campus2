#ifndef UINCAMPUS_TP14_DEPARTEMENT_HPP
#define UINCAMPUS_TP14_DEPARTEMENT_HPP

#include "enseignant.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace tp14 {

class Departement;

class Filiere {
public:
    Filiere(
        std::string nom,
        std::weak_ptr<const Departement> departement)
        : nom_(std::move(nom)),
          departement_(std::move(departement)) {}

    void designerResponsable(
        const std::shared_ptr<const Enseignant>& responsable) {
        responsable_ = responsable;
    }

    [[nodiscard]] std::string description() const;

private:
    std::string nom_;
    std::weak_ptr<const Departement> departement_;
    std::weak_ptr<const Enseignant> responsable_;
};

class Departement
    : public std::enable_shared_from_this<Departement> {
public:
    static std::shared_ptr<Departement> creer(std::string nom) {
        return std::shared_ptr<Departement>(
            new Departement(std::move(nom)));
    }

    void recruter(std::shared_ptr<const Enseignant> enseignant) {
        if (!enseignant) {
            throw std::invalid_argument("Enseignant invalide");
        }

        enseignants_.push_back(std::move(enseignant));
    }

    void seSeparerDe(const std::string& nom) {
        const auto position = std::find_if(
            enseignants_.begin(),
            enseignants_.end(),
            [&nom](const auto& enseignant) {
                return enseignant->nom() == nom;
            });

        if (position != enseignants_.end()) {
            enseignants_.erase(position);
        }
    }

    Filiere& ouvrirFiliere(std::string nom) {
        auto filiere = std::make_unique<Filiere>(
            std::move(nom),
            weak_from_this());

        Filiere& reference = *filiere;
        filieres_.push_back(std::move(filiere));

        return reference;
    }

    void afficher() const {
        std::cout << "\nDépartement : " << nom_ << '\n';

        std::cout << "Enseignants :\n";
        for (const auto& enseignant : enseignants_) {
            std::cout << " - " << enseignant->nom() << '\n';
        }

        std::cout << "Filières :\n";
        for (const auto& filiere : filieres_) {
            std::cout << " - " << filiere->description() << '\n';
        }
    }

private:
    explicit Departement(std::string nom)
        : nom_(std::move(nom)) {}

    std::string nom_;
    std::vector<std::shared_ptr<const Enseignant>> enseignants_;
    std::vector<std::unique_ptr<Filiere>> filieres_;

    friend class Filiere;
};

inline std::string Filiere::description() const {
    std::string resultat = nom_;

    if (const auto departement = departement_.lock()) {
        resultat += " (département : " + departement->nom_ + ")";
    } else {
        resultat += " (sans département)";
    }

    if (const auto responsable = responsable_.lock()) {
        resultat += " — responsable : " + responsable->nom();
    } else {
        resultat += " — responsable : poste vacant";
    }

    return resultat;
}

} // namespace tp14

#endif
