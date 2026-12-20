#pragma once

#include "Equipement.h"

class PosteTravail : public Equipement {
private:
    std::string os;
    int ramGo;
    std::string utilisateur;

public:
    PosteTravail(const std::string& serie, const std::string& marque,
                 const std::string& modele, int annee, double prix,
                 const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");

    void affecterUtilisateur(const std::string& nom);
    const std::string& getUtilisateur() const;
    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};
