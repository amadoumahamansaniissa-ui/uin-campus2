#include "departement.hpp"

#include <iostream>
#include <memory>

int main() {
    using namespace tp14;

    std::cout << "===== TP14.19 : DEPARTEMENT ET FILIERES =====\n";

    auto departement = Departement::creer("Mathematiques-Informatique");

    auto& informatique = departement->ouvrirFiliere("Informatique");
    auto& mathematiques = departement->ouvrirFiliere("Mathematiques");

    {
        auto garba = std::make_shared<const Enseignant>("Dr Garba");
        auto issa = std::make_shared<const Enseignant>("Pr Issa");

        departement->recruter(garba);
        departement->recruter(issa);

        informatique.designerResponsable(garba);
        mathematiques.designerResponsable(issa);

        std::cout << "\n===== AVANT LE DEPART =====\n";
        departement->afficher();

        std::cout << "\nNombre de proprietaires de Dr Garba : "
                  << garba.use_count() << '\n';
    }

    std::cout << "\n===== DEPART DE DR GARBA =====\n";

    departement->seSeparerDe("Dr Garba");

    departement->afficher();

    std::cout << "\n===== FIN DU PROGRAMME =====\n";

    return 0;
}
