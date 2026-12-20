#include "Serveur.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

Serveur::Serveur(const string& serie, const string& marque,
                 const string& modele, int annee, double prix,
                 int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(serie, marque, modele, annee, prix),
      nbCoeurs(nbCoeurs), stockageTo(stockageTo), estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0 || !isfinite(stockageTo) || stockageTo <= 0) {
        throw invalid_argument("Le nombre de coeurs et le stockage doivent etre positifs.");
    }
}

string Serveur::getCategorie() const {
    return "Serveur";
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }

    double coutAnnuel = 0.10 * getPrixAchat();
    if (nbCoeurs > 16) {
        coutAnnuel += 15.0 * (nbCoeurs - 16);
    }
    return coutAnnuel;
}

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    cout << "    CPU: " << nbCoeurs << " coeurs | Stockage: " << stockageTo
         << " To | Virtualise: " << (estVirtualise ? "Oui" : "Non") << '\n';
}
