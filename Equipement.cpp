#include "Equipement.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

static double validerPrix(double prix) {
    if (!isfinite(prix) || prix <= 0) {
        throw invalid_argument("Le prix doit etre strictement positif et fini.");
    }
    return prix;
}

string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE:     return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE:   return "Hors service";
    }
    throw invalid_argument("Etat inconnu.");
}

Equipement::Equipement(const string& numeroSerie, const string& marque,
                       const string& modele, int anneeAcquisition, double prixAchat)
    : id(prochainId), numeroSerie(numeroSerie), marque(marque), modele(modele),
      anneeAcquisition(anneeAcquisition), prixAchat(validerPrix(prixAchat)),
      etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.find_first_not_of(" \t\r\n\f\v") == string::npos) {
        throw invalid_argument("Le numero de serie ne peut pas etre vide.");
    }
    if (anneeAcquisition < 1990) {
        throw invalid_argument("L'annee doit etre superieure ou egale a 1990.");
    }
    ++prochainId;
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : Equipement(autre.numeroSerie, autre.marque, autre.modele,
                 autre.anneeAcquisition, autre.prixAchat) {
    // Le constructeur principal a deja attribue un nouvel identifiant.
    etat = autre.etat;
}

Equipement::~Equipement() {
    --nbEquipementsActifs;
}

int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }

int Equipement::getId() const { return id; }
const string& Equipement::getNumeroSerie() const { return numeroSerie; }
const string& Equipement::getMarque() const { return marque; }
const string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

void Equipement::setPrixAchat(double prix) {
    prixAchat = validerPrix(prix);
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE) {
        throw logic_error("Un equipement hors service ne peut plus changer d'etat.");
    }
    if (nouvelEtat != EtatEquipement::EN_SERVICE &&
        nouvelEtat != EtatEquipement::EN_MAINTENANCE &&
        nouvelEtat != EtatEquipement::HORS_SERVICE) {
        throw invalid_argument("Etat inconnu.");
    }
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    // Le format monetaire reste local et ne modifie pas les futurs affichages.
    ostringstream fiche;
    fiche << "[ID #" << id << "] " << getCategorie() << " | SN: " << numeroSerie
          << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\n"
          << fixed << setprecision(2)
          << "    Etat: " << etatToString(etat) << " | Achat: " << prixAchat
          << " EUR | Maintenance/an: " << calculerCoutMaintenance() << " EUR\n";
    cout << fiche.str();
}
