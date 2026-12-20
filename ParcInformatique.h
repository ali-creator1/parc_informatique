#pragma once

#include "Equipement.h"

#include <memory>
#include <vector>

class ParcInformatique {
private:
    std::vector<std::unique_ptr<Equipement>> equipements;

public:
    // Transfert de propriete. Un objet refuse est detruit a la fin de l'appel.
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);

    // Pointeurs empruntes, valides jusqu'au retrait de l'objet ou a la fin du parc.
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;

    // Retourne false si l'id est inconnu. L'equipement controle les transitions.
    bool changerEtat(int id, EtatEquipement etat);
    bool supprimerEquipement(int id);

    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;
    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;
};
