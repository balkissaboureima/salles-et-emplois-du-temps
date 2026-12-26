#pragma once

#include <iosfwd>
#include <string>

enum class TypeMatiere {
    Cours, TD, TP
};

class Matiere {
public:
    Matiere(std::string nom, std::string code, TypeMatiere type);

    const std::string& nom() const;
    const std::string& code() const;
    TypeMatiere type() const;
    bool operator==(const Matiere& autre) const;

private:
    std::string nom_;
    std::string code_;
    TypeMatiere type_;
};

std::ostream& operator<<(std::ostream& flux, const Matiere& matiere);