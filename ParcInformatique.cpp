#include "ParcInformatique.h"

#include <iostream>
#include <utility>

using namespace std;

bool ParcInformatique::ajouterEquipement(unique_ptr<Equipement> equipement) {
    if (equipement == nullptr) {
        return false;
    }
    if (rechercherParNumeroSerie(equipement->getNumeroSerie()) != nullptr) {
        return false;
    }
    // Le parc devient proprietaire de l'equipement.
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& equipement : equipements) {
        if (equipement->getId() == id) {
            return equipement.get();
        }
    }
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const string& sn) const {
    for (const auto& equipement : equipements) {
        if (equipement->getNumeroSerie() == sn) {
            return equipement.get();
        }
    }
    return nullptr;
}

bool ParcInformatique::changerEtat(int id, EtatEquipement etat) {
    Equipement* equipement = rechercherParId(id);
    if (equipement == nullptr) {
        return false;
    }
    equipement->changerEtat(etat);
    return true;
}

bool ParcInformatique::supprimerEquipement(int id) {
    for (size_t i = 0; i < equipements.size(); ++i) {
        if (equipements[i]->getId() == id) {
            equipements.erase(equipements.begin() + i);
            return true;
        }
    }
    return false;
}

void ParcInformatique::afficherInventaire() const {
    for (const auto& equipement : equipements) {
        equipement->afficherInfos();
        cout << string(76, '-') << '\n';
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    for (const auto& equipement : equipements) {
        if (equipement->getEtat() == etat) {
            equipement->afficherInfos();
            cout << string(76, '-') << '\n';
        }
    }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& equipement : equipements) {
        total += equipement->getPrixAchat();
    }
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& equipement : equipements) {
        total += equipement->calculerCoutMaintenance();
    }
    return total;
}
