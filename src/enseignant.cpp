#include "uincampus/enseignant.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin {

std::string_view libelle(Grade grade)
{
    switch (grade) {
    case Grade::Assistant: return "Assistant";
    case Grade::MaitreAssistant: return "Maître-assistant";
    case Grade::MaitreDeConferences: return "Maître de conférences";
    case Grade::Professeur: return "Professeur";
    }
    return "Grade inconnu";
}

std::string_view titre(Grade grade)
{
    switch (grade) {
    case Grade::Assistant: return "M.";
    case Grade::MaitreAssistant: return "M.";
    case Grade::MaitreDeConferences: return "M.";
    case Grade::Professeur: return "Pr.";
    }
    return "";
}

Enseignant::Enseignant(
    EtatCivil etatCivil,
    Grade grade,
    std::string specialite)
    : Personne{std::move(etatCivil)},
      grade_{grade},
      specialite_{std::move(specialite)}
{
    verifierNonVide(specialite_, "spécialité");
}

std::string Enseignant::nomComplet() const
{
    return std::string{titre(grade_)} + " " + Personne::nomComplet();
}

void Enseignant::attribuerUE(std::string codeUE)
{
    verifierNonVide(codeUE, "code UE");

    if (!assure(codeUE)) {
        uesAssurees_.push_back(std::move(codeUE));
    }
}

bool Enseignant::assure(std::string_view codeUE) const
{
    return std::ranges::find(uesAssurees_, codeUE) != uesAssurees_.end();
}

} // namespace uin
