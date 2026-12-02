#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Traceur {
public:
    explicit Traceur(std::string nom) : nom_{std::move(nom)}
    {
        std::cout << "Construction de " << nom_ << '\n';
    }

    Traceur(const Traceur& autre) : nom_{autre.nom_}
    {
        std::cout << "Copie de " << nom_ << '\n';
    }

    ~Traceur()
    {
        std::cout << "Destruction de " << nom_ << '\n';
    }

private:
    std::string nom_;
};

class Fragile {
public:
    explicit Fragile(bool echouer)
        : premier_{"premier"}, second_{"second"}
    {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }

    ~Fragile()
    {
        std::cout << "Corps du destructeur de Fragile\n";
    }

private:
    Traceur premier_;
    Traceur second_;
};

int main()
{
    std::cout << "\n=== PARTIE A ===\n";
    // A.2 : Sans const, cette référence ne compile pas.
// Traceur& ref = Traceur{"prolonge"};
// Un temporaire ne peut pas être lié à une référence lvalue non const.

// A.3 : Allocation dynamique sans delete (expérience de fuite).
Traceur* fuite = new Traceur{"allocation dynamique"};
(void)fuite;

    {
        const Traceur& ref = Traceur{"prolonge"};
    }

    {
        auto p = std::make_unique<Traceur>("dynamique");
        std::cout << "Objet encore vivant dans le bloc\n";
    }

    std::cout << "\n=== PARTIE B ===\n";

    try {
        Fragile f{true};
    } catch (const std::exception& e) {
        std::cout << "Exception : " << e.what() << '\n';
    }

    {
        Fragile f{false};
    }

    std::cout << "\n=== PARTIE C : push_back sans reserve ===\n";

    {
        std::vector<Traceur> v;
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    }

    std::cout << "\n=== PARTIE C : push_back avec reserve ===\n";

    {
        std::vector<Traceur> v;
        v.reserve(3);
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    }

    std::cout << "\n=== PARTIE C : emplace_back sans reserve ===\n";

    {
        std::vector<Traceur> v;
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }

    std::cout << "\n=== PARTIE C : emplace_back avec reserve ===\n";

    {
        std::vector<Traceur> v;
        v.reserve(3);
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }

    return 0;
}