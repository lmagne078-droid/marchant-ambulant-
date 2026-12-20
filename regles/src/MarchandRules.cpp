#include "MarchandRules.hpp"

#include <algorithm>
#include <cmath>

EtatPartie::EtatPartie(double capitalInitial, int dureeTotaleJours, double dureeReelleSecondes)
    : mCapital(capitalInitial),
      mJourActuel(1),
      mDureeTotaleJours(dureeTotaleJours),
      mDureeReelleSecondes(dureeReelleSecondes),
      mTempsEcoule(0.0),
      mMarcheActuelle(0) {
    mMarches = {
        {"Marche du Port", {
            {"Poissons frais", TypeDenree::Perissable, 12.0, 20},
            {"Sacs de sel", TypeDenree::Lourde, 18.0, 15},
            {"Epices rares", TypeDenree::Rare, 45.0, 6}
        }},
        {"Marche de la Cite", {
            {"Fruits murs", TypeDenree::Perissable, 14.0, 18},
            {"Lingots de fer", TypeDenree::Lourde, 25.0, 12},
            {"Soie brute", TypeDenree::Rare, 50.0, 5}
        }},
        {"Marche des Collines", {
            {"Fromages affines", TypeDenree::Perissable, 16.0, 14},
            {"Blocs de pierre", TypeDenree::Lourde, 20.0, 16},
            {"Gemmes brutes", TypeDenree::Rare, 60.0, 4}
        }}
    };
}

double EtatPartie::capital() const {
    return mCapital;
}

int EtatPartie::jourActuel() const {
    return mJourActuel;
}

int EtatPartie::nombreMarches() const {
    return static_cast<int>(mMarches.size());
}

int EtatPartie::marcheActuelle() const {
    return mMarcheActuelle;
}

void EtatPartie::avancerTemps(double deltaSecondes) {
    if (deltaSecondes <= 0.0 || mDureeReelleSecondes <= 0.0) {
        return;
    }
    mTempsEcoule = std::min(mDureeReelleSecondes, mTempsEcoule + deltaSecondes);
    double progression = mTempsEcoule / mDureeReelleSecondes;
    int nouveauJour = 1 + static_cast<int>(std::floor(progression * mDureeTotaleJours));
    mJourActuel = std::clamp(nouveauJour, 1, mDureeTotaleJours);
}
bool EtatPartie::voyagerVersMarche(int indexMarche) {
    if (indexMarche < 0 || indexMarche >= static_cast<int>(mMarches.size())) {
        return false;
    }
    if (indexMarche == mMarcheActuelle) {
        return true;
    }
    mMarcheActuelle = indexMarche;
    if (mDureeTotaleJours > 0 && mDureeReelleSecondes > 0.0) {
        double dureeUnJourSecondes = mDureeReelleSecondes / static_cast<double>(mDureeTotaleJours);
        avancerTemps(dureeUnJourSecondes);
    } else if (mDureeTotaleJours > 0) {
        mJourActuel = std::min(mDureeTotaleJours, mJourActuel + 1);
    }
    return true;
}

bool EtatPartie::acheterDenree(int indexDenree, int quantite) {
    if (quantite <= 0 || indexDenree < 0) {
        return false;
    }
    auto& etal = mMarches[mMarcheActuelle].etal;
    if (indexDenree >= static_cast<int>(etal.size())) {
        return false;
    }
    auto& offre = etal[indexDenree];
    if (offre.quantite < quantite) {
        return false;
    }
    double t = (mDureeReelleSecondes > 0.0) ? (mTempsEcoule / mDureeReelleSecondes) : 0.0;
    double prixUnitaire = calculerValeurCourbePrix(mMarcheActuelle, indexDenree, t);
    double coutTotal = prixUnitaire * quantite;
    if (mCapital < coutTotal) {
        return false;
    }
    mCapital -= coutTotal;
    offre.quantite -= quantite;
double hausse = 1.0 + 0.05 * static_cast<double>(quantite);
    offre.prixBase *= hausse;
    auto it = std::find_if(mInventaire.begin(), mInventaire.end(), [&](const Denree& d) {
        return d.nom == offre.nom && d.type == offre.type;
    });
    if (it != mInventaire.end()) {
        it->quantite += quantite;
    } else {
        mInventaire.push_back({offre.nom, offre.type, prixUnitaire, quantite});
    }
    return true;
}

bool EtatPartie::vendreDenree(int indexDenree, int quantite) {
    if (quantite <= 0 || indexDenree < 0 || indexDenree >= static_cast<int>(mInventaire.size())) {
        return false;
    }
    auto& sac = mInventaire[indexDenree];
    if (sac.quantite < quantite) {
        return false;
    }
    double t = (mDureeReelleSecondes > 0.0) ? (mTempsEcoule / mDureeReelleSecondes) : 0.0;
    double facteurType = 1.0;
    if (sac.type == TypeDenree::Perissable) {
        facteurType = std::max(0.5, 1.15 - 0.5 * t);
    } else if (sac.type == TypeDenree::Lourde) {
        facteurType = 0.95 + 0.15 * std::sin(t * 6.2831853 + mMarcheActuelle);
    } else {
        facteurType = 0.9 + 0.45 * t;
    }
    mCapital += sac.prixBase * facteurType * quantite;
    sac.quantite -= quantite;
    if (sac.quantite == 0) {
        mInventaire.erase(mInventaire.begin() + indexDenree);
    }
    return true;
}

double EtatPartie::calculerValeurCourbePrix(int indexMarche, int indexDenree, double t) const {
    if (indexMarche < 0 || indexMarche >= static_cast<int>(mMarches.size())) {
        return 0.0;
    }
    const auto& etal = mMarches[indexMarche].etal;
    if (indexDenree < 0 || indexDenree >= static_cast<int>(etal.size())) {
        return 0.0;
    }
    const auto& denree = etal[indexDenree];
    double tBorne = std::clamp(t, 0.0, 1.0);
    double modulation = 1.0;
    if (denree.type == TypeDenree::Perissable) {
        modulation = std::max(0.4, 1.2 - 0.6 * tBorne + 0.1 * std::cos(tBorne * 12.5663706 + indexMarche));
    } else if (denree.type == TypeDenree::Lourde) {
        modulation = std::max(0.5, 1.0 + 0.2 * std::sin(tBorne * 6.2831853 + indexMarche));
    } else {
        modulation = std::max(0.5, 0.85 + 0.5 * tBorne + 0.15 * std::sin(tBorne * 9.4247779 + indexDenree));
    }
    return denree.prixBase * modulation;
}

double EtatPartie::score() const {
    double valeurStock = 0.0;
    for (const Denree& d : mInventaire) {
        valeurStock += d.prixBase * static_cast<double>(d.quantite);
    }
    return mCapital + valeurStock;
}

StatutPartie EtatPartie::statutPartie() const {
    if (mCapital <= 0.0) {
        return StatutPartie::Defaite;
    }
    if (mJourActuel > mDureeTotaleJours) {
        return (score() >= mObjectifCapital) ? StatutPartie::Victoire : StatutPartie::Defaite;
    }
    if (score() >= mObjectifCapital) {
        return StatutPartie::Victoire;
    }
    return StatutPartie::EnCours;
}
