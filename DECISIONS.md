# DECISIONS.md — Semaine 4 (27/12/2026)
- Donnees relues et verifiees : `regles/include/MarchandRules.hpp` (`acheterDenree`, `vendreDenree`, `statutPartie`, `score`) et sorties de `tests/src/main.cpp`.
- Decision : rendre les tests console bloquants (`std::exit(1)` via `verifier()`) sur `EnCours`, `Victoire`, `Defaite` et sur les refus d'achat/vente hors stock ou capital.
- Raison : empecher un test de passer si une regle est fausse.
