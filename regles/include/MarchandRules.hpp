#pragma once

#include <string>
#include <vector>

enum class TypeDenree {
    Perissable,
    Lourde,
    Rare
};

struct Denree {
    std::string nom;
    TypeDenree type;
    double prixBase;
    int quantite;
};

struct Marche {
    std::string nom;
    std::vector<Denree> etal;
};
enum class StatutPartie {
    EnCours,
    Victoire,
    Defaite
};

class EtatPartie {
public:
    EtatPartie(double capitalInitial = 100.0, int dureeTotaleJours = 30, double dureeReelleSecondes = 300.0);

    double capital() const;
    int jourActuel() const;
    int nombreMarches() const;
    int marcheActuelle() const;

    void avancerTemps(double deltaSecondes);
    bool voyagerVersMarche(int indexMarche);
    bool acheterDenree(int indexDenree, int quantite);
    bool vendreDenree(int indexDenree, int quantite);
    double calculerValeurCourbePrix(int indexMarche, int indexDenree, double t) const;
    StatutPartie statutPartie() const;
    double score() const;

private:
    double mCapital;
    int mJourActuel;
    int mDureeTotaleJours;
    double mDureeReelleSecondes;
    double mTempsEcoule;
    int mMarcheActuelle;
    std::vector<Marche> mMarches;
    std::vector<Denree> mInventaire;
    int mCapaciteMax = 50;
    double mObjectifCapital = 250.0;
};

