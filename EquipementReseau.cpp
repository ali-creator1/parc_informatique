#include "EquipementReseau.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace std;

EquipementReseau::EquipementReseau(const string& serie, const string& marque,
                                   const string& modele, int annee, double prix,
                                   int nbPorts, double debitGbps, const string& adresseIP)
    : Equipement(serie, marque, modele, annee, prix),
      nbPorts(nbPorts), debitGbps(debitGbps), adresseIP(adresseIP) {
    if (nbPorts <= 0 || !isfinite(debitGbps) || debitGbps <= 0) {
        throw invalid_argument("Le nombre de ports et le debit doivent etre positifs.");
    }
}

string EquipementReseau::getCategorie() const {
    return "Equipement reseau";
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }

    double coutAnnuel = 0.07 * getPrixAchat();
    if (debitGbps >= 10) {
        coutAnnuel += 5.0 * nbPorts;
    }
    return coutAnnuel;
}

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    cout << "    Ports: " << nbPorts << " | Debit: " << debitGbps
         << " Gbps | IP admin: " << adresseIP << '\n';
}
