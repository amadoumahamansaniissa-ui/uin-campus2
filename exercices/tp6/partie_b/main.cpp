import regles;

#include <iostream>

int main()
{
    const double moyenne = 14.5;

    const uin::Mention mention = uin::mentionPour(moyenne);

    std::cout << "Moyenne : " << moyenne << "/20\n";
    std::cout << "Mention : " << uin::libelle(mention) << '\n';

    std::cout << "Moyenne arrondie : "
              << uin::arrondir(14.5678, 2) << '\n';

    return 0;
}
