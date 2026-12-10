#include "uincampus/etudiant.hpp"

#include <utility>

namespace uin {

Etudiant::Etudiant(EtatCivil etatCivil, std::string matricule)
    : Personne{std::move(etatCivil)},
      matricule_{std::move(matricule)}
{
    verifierNonVide(matricule_, "matricule");
}

} // namespace uin