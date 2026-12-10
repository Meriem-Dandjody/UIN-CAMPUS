#pragma once

#include "uincampus/personne.hpp"

#include <string>

namespace uin {

class Etudiant final : public Personne {
public:
    Etudiant(EtatCivil etatCivil, std::string matricule);

    [[nodiscard]] const std::string& matricule() const {
        return matricule_;
    }

private:
    std::string matricule_;
};

} // namespace uin