#include "PosteTravail.h"

#include <iostream>
#include <stdexcept>

using namespace std;

PosteTravail::PosteTravail(const string& serie, const string& marque,
                           const string& modele, int annee, double prix,
                           const string& os, int ramGo, const string& utilisateur)
    : Equipement(serie, marque, modele, annee, prix),
      os(os), ramGo(ramGo), utilisateur(utilisateur) {
    if (ramGo <= 0) {
        throw invalid_argument("La RAM doit etre strictement positive.");
    }
}

void PosteTravail::affecterUtilisateur(const string& nom) {
    utilisateur = nom;
}

const string& PosteTravail::getUtilisateur() const {
    return utilisateur;
}

string PosteTravail::getCategorie() const {
    return "Poste de travail";
}

double PosteTravail::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }

    double coutAnnuel = 0.05 * getPrixAchat();
    if (ramGo > 32) {
        coutAnnuel += 25.0;
    }
    return coutAnnuel;
}

void PosteTravail::afficherInfos() const {
    Equipement::afficherInfos();
    cout << "    OS: " << os << " | RAM: " << ramGo
         << " Go | Utilisateur: " << utilisateur << '\n';
}
