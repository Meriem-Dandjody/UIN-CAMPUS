#include "uincampus/personne.hpp"

#include <type_traits>
#include <stdexcept>
#include <utility>

namespace uin {

Personne::Personne(EtatCivil etatCivil)
    : etatCivil_(std::move(etatCivil))
{
    verifierNonVide(etatCivil_.nom, "nom");
    verifierNonVide(etatCivil_.prenom, "prenom");
}

std::string_view Personne::nom() const noexcept
{
    return etatCivil_.nom;
}

std::string_view Personne::prenom() const noexcept
{
    return etatCivil_.prenom;
}

std::string Personne::nomComplet() const
{
    return std::string{prenom()} + " " + std::string{nom()};
}

void Personne::verifierNonVide(std::string_view valeur,
                               std::string_view description)
{
    if (valeur.find_first_not_of(" \t") == std::string_view::npos) {
        throw std::invalid_argument{
            std::string{description} + " est obligatoire"
        };
    }
}

static_assert(std::is_abstract_v<uin::Personne>);
static_assert(std::has_virtual_destructor_v<uin::Personne>);
static_assert(!std::is_copy_constructible_v<uin::Personne>);

} // namespace uin