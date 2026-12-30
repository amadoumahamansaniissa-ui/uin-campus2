#include <chrono>
#include <print>
#include <string>
#include <utility>
#include <vector>

#include "tableau_notes.hpp"

class Chronometre {
public:
    explicit Chronometre(std::string nom)
        : nom_{std::move(nom)},
          debut_{std::chrono::steady_clock::now()}
    {
    }

    ~Chronometre()
    {
        const auto duree =
            std::chrono::steady_clock::now() - debut_;

        const auto us =
            std::chrono::duration_cast<std::chrono::microseconds>(duree);

        std::println("{} : {} µs", nom_, us.count());
    }

    Chronometre(const Chronometre&) = delete;
    Chronometre& operator=(const Chronometre&) = delete;

private:
    std::string nom_;
    std::chrono::steady_clock::time_point debut_;
};

int main()
{
    Chronometre chrono{"TableauNotes sans deplacement"};

    std::vector<TableauNotes> tableaux;

    for (int i = 0; i < 1'000; ++i) {
        tableaux.push_back(TableauNotes{10'000});
    }
}
