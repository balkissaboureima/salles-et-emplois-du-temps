#include "Matiere.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

Matiere::Matiere(std::string nom, std::string code, TypeMatiere type)
    : nom_(std::move(nom)), code_(std::move(code)), type_(type) {
    if (nom_.empty() || code_.empty()) {
        throw std::invalid_argument("Le nom et le code de la matiere sont obligatoires");
    }
}

const std::string& Matiere::nom() const { return nom_; }
const std::string& Matiere::code() const { return code_; }
TypeMatiere Matiere::type() const { return type_; }
bool Matiere::operator==(const Matiere& autre) const {
    return code_ == autre.code_;
}

std::ostream& operator<<(std::ostream& flux, const Matiere& matiere) {
    static const char* types[] = {"Cours", "TD", "TP"};
    return flux << matiere.code() << " - " << matiere.nom()
                << " (" << types[static_cast<int>(matiere.type())] << ")";
}