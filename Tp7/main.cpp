#include "carte_campus.hpp"

#include <exception>
#include <iostream>

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};

        carte.recharger(5000);

        if (!carte.payer(1500, "Cafeteria")) {
            std::cout << "Paiement refuse\n";
        }

        if (!carte.payer(4000, "Reprographie")) {
            std::cout << "Solde insuffisant : "
                      << carte.solde() << " F\n";
        }

        carte.bloquer();

        try {
            carte.recharger(1000);
        } catch (const std::logic_error& e) {
            std::cout << "Carte bloquee : " << e.what() << '\n';
        }

        carte.debloquer();
        carte.recharger(1000);

        std::cout << "Carte debloquee. Nouveau solde : "
                  << carte.solde() << " F\n";

    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }

    return 0;
}