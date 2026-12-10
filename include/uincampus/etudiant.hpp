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

    [[nodiscard]] std::string_view statut() const override {
        return "Étudiant";
    }

private:
    std::string matricule_;
};

} // namespace uin