#ifndef UINCAMPUS_TP14_ENSEIGNANT_HPP
#define UINCAMPUS_TP14_ENSEIGNANT_HPP

#include <iostream>
#include <string>
#include <utility>

namespace tp14 {

class Enseignant {
public:
    explicit Enseignant(std::string nom)
        : nom_(std::move(nom)) {}

    ~Enseignant() {
        std::cout << "(départ de " << nom_ << ")\n";
    }

    [[nodiscard]] const std::string& nom() const noexcept {
        return nom_;
    }

private:
    std::string nom_;
};

} // namespace tp14

#endif
