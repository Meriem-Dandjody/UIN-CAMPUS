#pragma once

#include <string>
#include <string_view>

namespace uin {

struct EtatCivil {
    std::string nom;
    std::string prenom;
};

class Personne {
public:
    [[nodiscard]] std::string_view nom() const noexcept;
    [[nodiscard]] std::string_view prenom() const noexcept;
    [[nodiscard]] std::string nomComplet() const;

protected:
    explicit Personne(EtatCivil etatCivil);
    ~Personne() = default;

    Personne(const Personne&) = default;
    Personne(Personne&&) = default;
    Personne& operator=(const Personne&) = default;
    Personne& operator=(Personne&&) = default;

    static void verifierNonVide(std::string_view valeur,
                                std::string_view champ);

private:
    EtatCivil etatCivil_;
};

} // namespace uin