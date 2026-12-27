# DECISIONS.md — Semaine 4 (27/12/2026)

## Décision 1 : Validation bloquante des règles métier en console (`tests/src/main.cpp`)
- Contexte : La liaison locale de la cible GUI (`clang18` / `libc++`) est bloquée dans MSYS2 UCRT64, et `jenga.bat` échoue (`encodings` absent).
- Décision : Rendre les vérifications de `MarchandRules` strictes et bloquantes (`verifier()` avec `std::exit(1)`) sur `EnCours`, `Victoire`, `Defaite` et les limites d'achat/vente, compilées avec `g++ -std=c++17`.
- Alternatives écartées :
  - Attendre la réparation complète de `jenga.bat` : aurait bloqué la validation du jalon 4.
  - Tests non bloquants (affichage simple) : risque de masquer une régression sur les états de fin de partie.
- Conséquences : La logique métier est vérifiée de façon fiable avant la clôture du 27 décembre ; la mesure d'exécution `OnTick` reste tracée comme non exécutée dans `ecran/src/MESURES.md` jusqu'à alignement du kit.

## Décision 2 : Édition directe des fichiers Markdown de suivi sur GitHub
- Décision : Mettre à jour `DECISIONS.md` et `ecran/src/MESURES.md` via l'interface GitHub sur `main`, puis synchroniser en local avec `git pull --rebase`.
- Conséquences : Historique propre et aligné entre `main` et `origin/main` (e-mail `lmagne078@gmail.com`).
