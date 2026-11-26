#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"

#include <array>
#include <iostream>

int main()
{
    const std::array notes{12.0, 14.0, 16.0};

    const double resultat = uin::moyenne(notes);
    const uin::Mention mention = uin::mentionPour(resultat);

    std::cout << "Moyenne : " << resultat << "/20\n";
    std::cout << "Mention : " << uin::libelle(mention) << '\n';

    return 0;
}
