#include "MarchandRules.hpp"
#include <iostream>
#include <cstdlib>

namespace {

void verifier(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "ECHEC TEST: " << message << "\n";
        std::exit(1);
    }
}

}

int main() {
    std::cout << "Hello from tests!\n";

    EtatPartie partieEnCours;
    verifier(partieEnCours.statutPartie() == StatutPartie::EnCours, "partieEnCours doit etre EnCours");
    verifier(partieEnCours.score() == 100.0, "partieEnCours score attendu 100.0");

   
    EtatPartie partieVictoire(300.0, 30, 300.0);
    verifier(partieVictoire.statutPartie() == StatutPartie::Victoire, "partieVictoire doit etre Victoire");
    verifier(partieVictoire.score() == 300.0, "partieVictoire score attendu 300.0");

    
    EtatPartie partieDefaite(0.0, 30, 300.0);
    verifier(partieDefaite.statutPartie() == StatutPartie::Defaite, "partieDefaite doit etre Defaite");
    verifier(partieDefaite.score() == 0.0, "partieDefaite score attendu 0.0");

    EtatPartie partieCapital(10.0, 30, 300.0);
    double capitalAvant = partieCapital.capital();
    bool achatTropCher = partieCapital.acheterDenree(0, 999999);
    verifier(!achatTropCher, "acheterDenree doit refuser un achat au-dessus du capital");
    verifier(partieCapital.capital() == capitalAvant, "capital inchange apres achat refuse");
    
    EtatPartie partieVente(100.0, 30, 300.0);
    double capitalAvantVente = partieVente.capital();
    bool venteImpossible = partieVente.vendreDenree(0, 999999);
    verifier(!venteImpossible, "vendreDenree doit refuser une quantite absente");
    verifier(partieVente.capital() == capitalAvantVente, "capital inchange apres vente refusee");

    std::cout << "OK: tous les tests ont passe.\n";
    return 0;
}
