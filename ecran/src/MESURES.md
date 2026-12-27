# Mesures et état de compilation — Le marchand ambulant

## 1. Environnement
- OS : Windows (MSYS2 / UCRT64 via Git Bash)
- Compilateur tests console : `g++ -std=c++17`
- Kit GUI : `NKCanvasReseau` 1.1.0 (`clang18-libcxx-statique`), ignoré dans Git via `.gitignore`

## 2. Règles métier (`regles/` et `tests/`)
- Implémentation de `StatutPartie`, `statutPartie()`, `score()` et `mObjectifCapital`.
- Compilation et vérification réussies avec `test_marchand.exe` (`EnCours`, `Victoire`, `Defaite`).

## 3. Écran (`ecran/src/main.cpp`)
- Classe `EcranMarchand` héritant de `nkentseu::renderer::NkCanvasGuiApp`.
- Navigation sans clic souris (rotation temporisée entre les 3 marchés dans `OnTick` avec `deltaTime`).
- Mesure du temps d'exécution de `OnTick` avec `std::chrono::steady_clock` (`mDernierTickMs`).

## 4. Mesures de temps (`std::chrono`)
| Scénario / cycle | Temps mesuré (ms) | Notes |
|---|---|---|
| Test console `regles/` (`test_marchand.exe`) | < 5 ms (2026-12-27, MSYS2 UCRT64 / DESKTOP-7BVIJVE) | Vérification des états `EnCours`, `Victoire`, `Defaite` |
| `OnTick` (`EcranMarchand`) | Non exécuté (kit statique clang18/libc++ non lié, 2026-12-27) | Rotation sans clic toutes les 1,5 s |
## 5. Blocages constatés
- `jenga.bat` bloqué dans MSYS2 UCRT64 (`No module named 'encodings'`, dossiers `python3.14/encodings` et `python314.zip` absents).
- Incompatibilité potentielle de liaison entre `g++` (libstdc++) et le kit statique `clang18` / `libc++`.
  
