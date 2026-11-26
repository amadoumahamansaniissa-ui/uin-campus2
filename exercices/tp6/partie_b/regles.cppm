export module regles;

export namespace uin {

    enum class Mention {
        Ajourne,
        Passable,
        AssezBien,
        Bien,
        TresBien
    };

    [[nodiscard]] Mention mentionPour(double moyenne);

    [[nodiscard]] const char* libelle(Mention mention);

    [[nodiscard]] double arrondir(double valeur, int decimales);

}

// Cette fonction n'est pas exportée.
namespace uin {
    int fonctionPrivee();
}
