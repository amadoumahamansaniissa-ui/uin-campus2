
#include <charconv>
#include <expected>
#include <iostream>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

struct SaisieNote {
    std::string matricule;
    std::string codeUE;
    double note;
};

std::expected<SaisieNote, std::string>
analyserLigne(std::string_view ligne)
{
    const auto premier = ligne.find(';');

    if (premier == std::string_view::npos) {
        return std::unexpected("Premier separateur absent");
    }

    const auto second = ligne.find(';', premier + 1);

    if (second == std::string_view::npos) {
        return std::unexpected("Second separateur absent");
    }

    const auto matricule = ligne.substr(0, premier);
    const auto codeUE = ligne.substr(premier + 1, second - premier - 1);
    const auto texteNote = ligne.substr(second + 1);

    if (matricule.empty() || codeUE.empty() || texteNote.empty()) {
        return std::unexpected("Champ vide");
    }

    std::string noteTexte(texteNote);

    for (char& c : noteTexte) {
        if (c == ',') {
            c = '.';
        }
    }

    double note{};

    const auto resultat = std::from_chars(
        noteTexte.data(),
        noteTexte.data() + noteTexte.size(),
        note
    );

    if (resultat.ec != std::errc{} ||
        resultat.ptr != noteTexte.data() + noteTexte.size()) {
        return std::unexpected("Note non numerique");
    }

    if (note < 0.0 || note > 20.0) {
        return std::unexpected("Note hors intervalle [0,20]");
    }

    return SaisieNote{
        std::string(matricule),
        std::string(codeUE),
        note
    };
}

class ImportInvalide : public std::runtime_error {
public:
    explicit ImportInvalide(
        std::shared_ptr<const std::vector<std::string>> erreurs)
        : std::runtime_error("Import invalide"),
          erreurs_(std::move(erreurs))
    {
    }

    const std::vector<std::string>& erreurs() const noexcept
    {
        return *erreurs_;
    }

private:
    std::shared_ptr<const std::vector<std::string>> erreurs_;
};

static_assert(std::is_nothrow_copy_constructible_v<ImportInvalide>);

class Carnet {
public:
    void importer(std::span<const std::string> lignes);

    const std::vector<SaisieNote>& saisies() const noexcept
    {
        return saisies_;
    }

private:
    std::vector<SaisieNote> saisies_;
};

void Carnet::importer(std::span<const std::string> lignes)
{
    std::vector<SaisieNote> nouvellesSaisies;
    std::vector<std::string> erreurs;

    nouvellesSaisies.reserve(lignes.size());

    for (std::size_t i = 0; i < lignes.size(); ++i) {
        auto resultat = analyserLigne(lignes[i]);

        if (resultat) {
            nouvellesSaisies.push_back(std::move(*resultat));
        } else {
            erreurs.push_back(
                "Ligne " + std::to_string(i + 1) + " : " + resultat.error()
            );
        }
    }

    if (!erreurs.empty()) {
        throw ImportInvalide(
            std::make_shared<const std::vector<std::string>>(
                std::move(erreurs)
            )
        );
    }

    auto resultat = saisies_;

    resultat.reserve(resultat.size() + nouvellesSaisies.size());

    for (auto& saisie : nouvellesSaisies) {
        resultat.push_back(std::move(saisie));
    }

    saisies_.swap(resultat);
}

void afficherSaisies(const Carnet& carnet)
{
    for (const auto& saisie : carnet.saisies()) {
        std::cout << saisie.matricule << " ; "
                  << saisie.codeUE << " ; "
                  << saisie.note << '\n';
    }
}

int main()
{
    std::cout << "===== TP15.22 : Import tout ou rien =====\n";

    Carnet carnet;

    const std::vector<std::string> lotInvalide{
        "ETU001;UE101;15",
        "ETU002;UE102;25",
        "ETU003;UE103;abc",
        "ETU004;;12"
    };

    std::cout << "\n--- Test du lot invalide ---\n";

    try {
        carnet.importer(lotInvalide);
    } catch (const ImportInvalide& e) {
        std::cout << e.what() << '\n';

        for (const auto& erreur : e.erreurs()) {
            std::cout << erreur << '\n';
        }
    }

    std::cout << "Nombre de saisies apres erreur : "
              << carnet.saisies().size() << '\n';

    const std::vector<std::string> lotValide{
        "ETU001;UE101;15",
        "ETU002;UE102;12,5",
        "ETU003;UE103;18"
    };

    std::cout << "\n--- Test du lot valide ---\n";

    try {
        carnet.importer(lotValide);
        std::cout << "Import reussi\n";
    } catch (const ImportInvalide& e) {
        std::cout << e.what() << '\n';
    }

    std::cout << "Nombre de saisies apres import : "
              << carnet.saisies().size() << '\n';

    afficherSaisies(carnet);

    return 0;
}
