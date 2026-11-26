module regles;

namespace uin {

    Mention mentionPour(double moyenne)
    {
        if (moyenne < 10.0)
            return Mention::Ajourne;

        if (moyenne < 12.0)
            return Mention::Passable;

        if (moyenne < 14.0)
            return Mention::AssezBien;

        if (moyenne < 16.0)
            return Mention::Bien;

        return Mention::TresBien;
    }

    const char* libelle(Mention mention)
    {
        switch (mention) {
            case Mention::Ajourne:   return "Ajourné";
            case Mention::Passable:  return "Passable";
            case Mention::AssezBien: return "Assez bien";
            case Mention::Bien:      return "Bien";
            case Mention::TresBien:  return "Très bien";
        }

        return "Inconnue";
    }

    double arrondir(double valeur, int decimales)
    {
        double facteur = 1.0;

        for (int i = 0; i < decimales; ++i)
            facteur *= 10.0;

        return __builtin_round(valeur * facteur) / facteur;
    }

}
