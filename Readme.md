# Equipe AN-12 : Marchant ambulant 
## Membres 

### NOM : MAGNE EUGENIE LAURE 
### pseudo Githup : Imagne087-droid
### matricule : 26P993
### role principale : 

### NOM: GABRIEL ANDY NOEL
### Pseudo Githup : gabriel-max-wq
###  matricule : 26Q135
### role principale : 

### marchand ambulant 
### le but 
tu es un marchant dans la rue . tu vends des produits au passant pour gagner de l'argent avant la fin de la journée .
### les règles
tu commences la journée avec un stock de produit et un peu d'argent .
des clients arrivent les un après les autres 
chaque client veut un produit précis 
si tu as le produit en stock tu le vends et tu gagne de l'argent 
si tu n'as pas le produit tu perds le client et tu ne gagne rien 
entre les clients tu peux racheter du stock avec l'argent gagner 
famille de produits :
#pragma once 
#include <string> 
usingnamespace std;
class produit { 
public : 
produit (string nom, int prixvente, int prixachat, int stock);
string getNom () const;
int getprixvente()const;
int getprixachat()const;
int getstock()const;
bool vendre() ; // -1 stock si possible retourne true si venu
void acheter (int quantite );  //+ stock
private :
string nom;
int prixvente;
int prixachat;
int stock;
};
// les 3 sortes , meme famille { 
boisson : public produit { 
public:
boisson stock) : produit(" boisson",5,2,stock) {}M
};
class snack: public produit { 
public:
snack (int stock) : produit ("boisson",4,1 stock) {} 
};
class snack : public produit { 
public :
frtuit(int stock): produit ("fruit",3,1,stock) {}
];
regle marchand.h
class marchand { 
public :
marchand (int argentdepart)
int getArgent() const;
void gagner (int montant);
bool acheterproduit(produit et p, int quantite);
};
regle client.h
class client {
public{ 
public : 
Client (string produitvoulu);
string getproduitvoulu() const;
};

### la victoire 
tu gagnes si a la fin de la journée tu as atteint l'objectif d'argent demandé.
### la défaite 
tu perds à la fin de la journée si tu n'as pas atteint l'objectif d'argent demandé
### la contrainte : a sortir seul sans clic 
le jeu n'a qu'une seule sortie : la fin de la journée
### TEST CONSOLE 
crée un marchant avec 20 d;argent
créer 1 boisson(stock2) 1snaxk (stock1) 1 Frui(stock0)
affiche l'etat : argent+ stocks->verifie que c'est bien 20/2/1/0
client 1 veut une boisson->vente reussie , argent=25,stockboisson=1
client2 veut un fruit->echec, pas de fruit,argent inchangé 
marchand rachete 2 fruits-> argent=23,stockfruit=2
client 3 veut 1 fruit-> vente reussie, argent=26,stock fruit=1
client 4 veut un snack->vente reussie, argent=30,stock snack=0
client veut un snack->echec stock a 0
afiiche l'etat final et verifie ; argent-30,victoire si objectif=30 atteint 

 


 
