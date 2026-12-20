#pragma once

#include <string>

enum class EtatEquipement { EN_SERVICE, EN_MAINTENANCE, HORS_SERVICE };

std::string etatToString(EtatEquipement etat);

class Equipement {
private:
    static int prochainId;
    static int nbEquipementsActifs;

    const int id;
    const std::string numeroSerie;
    std::string marque;
    std::string modele;
    int anneeAcquisition;
    double prixAchat;
    EtatEquipement etat;

protected:
    Equipement(const std::string& numeroSerie, const std::string& marque,
               const std::string& modele, int anneeAcquisition, double prixAchat);
    Equipement(const Equipement& autre);

public:
    // Une affectation pourrait remplacer la serie d'un objet deja enregistre.
    Equipement& operator=(const Equipement&) = delete;
    virtual ~Equipement();

    static int getNbEquipementsActifs();

    int getId() const;
    const std::string& getNumeroSerie() const;
    const std::string& getMarque() const;
    const std::string& getModele() const;
    int getAnneeAcquisition() const;
    double getPrixAchat() const;
    EtatEquipement getEtat() const;

    void setPrixAchat(double prix);
    // Une reforme est definitive. Toute nouvelle transition leve std::logic_error.
    void changerEtat(EtatEquipement nouvelEtat);

    virtual std::string getCategorie() const = 0;
    virtual double calculerCoutMaintenance() const = 0;
    virtual void afficherInfos() const;
};
