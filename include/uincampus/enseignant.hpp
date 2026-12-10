#pragma once

#include "uincampus/personne.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace uin {

enum class Grade {
    Assistant,
    MaitreAssistant,
    MaitreDeConferences,
    Professeur
};

[[nodiscard]] std::string_view libelle(Grade grade);
[[nodiscard]] std::string_view titre(Grade grade);

class Enseignant : public Personne {
public:
    Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite);

    [[nodiscard]] Grade grade() const { return grade_; }
    [[nodiscard]] const std::string& specialite() const { return specialite_; }
    [[nodiscard]] std::string nomComplet() const override;
    [[nodiscard]] std::string_view statut() const override {
    return "Enseignant";
}

    void attribuerUE(std::string codeUE);
    [[nodiscard]] bool assure(std::string_view codeUE) const;
    [[nodiscard]] const std::vector<std::string>& uesAssurees() const {
        return uesAssurees_;
    }

private:
    Grade grade_;
    std::string specialite_;
    std::vector<std::string> uesAssurees_;
};

} // namespace uin