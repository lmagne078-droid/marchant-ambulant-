#include <iostream>
#include "MarchandRules.cpp"

int main() {
    std::cout << "Hello from tests!" << std::endl;
    auto statutVersTexte = [](StatutPartie s) -> const char* {
        if (s == StatutPartie::Victoire) {
            return "Victoire";
        }
        if (s == StatutPartie::Defaite) {
            return "Defaite";
        }
        return "EnCours";
    };

    EtatPartie partieEnCours(100.0, 30, 300.0);
    std::cout << "Test EnCours -> score=" << partieEnCours.score()
              << ", statut=" << statutVersTexte(partieEnCours.statutPartie()) << "\n";

    EtatPartie partieVictoire(300.0, 30, 300.0);
    std::cout << "Test Victoire -> score=" << partieVictoire.score()
              << ", statut=" << statutVersTexte(partieVictoire.statutPartie()) << "\n";

    EtatPartie partieDefaite(0.0, 30, 300.0);
    std::cout << "Test Defaite -> score=" << partieDefaite.score()
              << ", statut=" << statutVersTexte(partieDefaite.statutPartie()) << "\n";
    return 0;
}

