#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

using namespace std;

static int nbTests = 0;

void verifier(bool condition, const string& test) {
    if (!condition) {
        throw runtime_error(test);
    }
    ++nbTests;
    cout << "[OK] " << test << '\n';
}

bool proche(double obtenu, double attendu) {
    // Les calculs sur les doubles peuvent laisser un petit ecart d'arrondi.
    return abs(obtenu - attendu) < 0.000001;
}

bool changementRefuse(Equipement& equipement, EtatEquipement nouvelEtat) {
    try {
        equipement.changerEtat(nouvelEtat);
    } catch (const logic_error&) {
        return equipement.getEtat() == EtatEquipement::HORS_SERVICE;
    }
    return false;
}

void bilan(const ParcInformatique& parc, int nombre, double acquisition, double entretien) {
    const int actifs = Equipement::getNbEquipementsActifs();
    const double achat = parc.calculerCoutTotalAcquisition();
    const double maintenance = parc.calculerCoutTotalMaintenance();

    cout << "Objets en memoire       : " << actifs << '\n';
    cout << fixed << setprecision(2);
    cout << "Cout total d'acquisition: " << achat << " EUR\n";
    cout << "Maintenance annuelle    : " << maintenance << " EUR\n";
    cout << defaultfloat << setprecision(6);

    verifier(actifs == nombre && proche(achat, acquisition) && proche(maintenance, entretien),
             "Compteur et totaux conformes aux calculs manuels");
}

void testerAjouts(ParcInformatique& parc) {
    cout << "=== 1. ENREGISTREMENT DU PARC ===\n";
    verifier(proche(parc.calculerCoutTotalAcquisition(), 0) &&
             proche(parc.calculerCoutTotalMaintenance(), 0), "Totaux nuls pour un parc vide");

    bool ajoute = parc.ajouterEquipement(make_unique<PosteTravail>(
        "DELL-001", "Dell", "Latitude 5540", 2024, 1400, "Ubuntu 24.04 LTS", 64));
    verifier(ajoute, "Ajout du poste Dell");

    ajoute = parc.ajouterEquipement(make_unique<PosteTravail>(
        "LEN-002", "Lenovo", "ThinkPad T14", 2025, 1000, "Windows 11", 32));
    verifier(ajoute, "Ajout du poste Lenovo");

    ajoute = parc.ajouterEquipement(make_unique<Serveur>(
        "HPE-104", "HPE", "ProLiant DL380", 2023, 6500, 32, 8, true));
    verifier(ajoute, "Ajout du serveur HPE");

    ajoute = parc.ajouterEquipement(make_unique<Serveur>(
        "DELL-105", "Dell", "PowerEdge T350", 2024, 3000, 8, 4, false));
    verifier(ajoute, "Ajout du serveur Dell");

    ajoute = parc.ajouterEquipement(make_unique<EquipementReseau>(
        "CSCO-09", "Cisco", "Catalyst 9300", 2022, 2200, 48, 10, "192.168.10.1"));
    verifier(ajoute, "Ajout du commutateur Cisco");

    ajoute = parc.ajouterEquipement(make_unique<EquipementReseau>(
        "NET-010", "Netgear", "GS324T", 2024, 500, 24, 1, "192.168.10.2"));
    verifier(ajoute, "Ajout du commutateur Netgear");

    ajoute = parc.ajouterEquipement(make_unique<PosteTravail>(
        "DELL-001", "Dell", "Latitude 5540", 2024, 1400, "Ubuntu", 64));
    verifier(!ajoute, "Doublon DELL-001 refuse");

    verifier(!parc.ajouterEquipement(nullptr), "Pointeur nul refuse");
    verifier(Equipement::getNbEquipementsActifs() == 6, "Six objets apres les refus");
}

void demonstration() {
    ParcInformatique parc;
    testerAjouts(parc);

    cout << "\n=== 2. RECHERCHES ET CHANGEMENTS D'ETAT ===\n";
    // Seul un poste de travail peut recevoir un utilisateur.
    Equipement* equipement = parc.rechercherParId(1);
    PosteTravail* poste = dynamic_cast<PosteTravail*>(equipement);
    verifier(poste && poste->getNumeroSerie() == "DELL-001" &&
             poste->getUtilisateur() == "Non affecte", "Poste retrouve par ID, non affecte");
    poste->affecterUtilisateur("Salma Amrani");
    verifier(poste->getUtilisateur() == "Salma Amrani", "Affectation de Salma Amrani");

    Equipement* serveur = parc.rechercherParNumeroSerie("HPE-104");
    Equipement* reseau = parc.rechercherParNumeroSerie("CSCO-09");
    verifier(serveur && reseau, "Serveur et commutateur retrouves par numero de serie");

    bool modifie = parc.changerEtat(serveur->getId(), EtatEquipement::EN_MAINTENANCE);
    verifier(modifie && serveur->getEtat() == EtatEquipement::EN_MAINTENANCE &&
             proche(serveur->calculerCoutMaintenance(), 890), "Serveur en maintenance, 890 EUR/an");
    verifier(proche(reseau->calculerCoutMaintenance(), 394), "Reseau a 10 Gbps, 394 EUR/an");
    verifier(proche(parc.calculerCoutTotalMaintenance(), 1764), "Avant reforme, 1764 EUR/an");

    modifie = parc.changerEtat(reseau->getId(), EtatEquipement::HORS_SERVICE);
    verifier(modifie && reseau->getEtat() == EtatEquipement::HORS_SERVICE &&
             proche(reseau->calculerCoutMaintenance(), 0), "Reseau reforme, 0 EUR/an");
    verifier(changementRefuse(*reseau, EtatEquipement::EN_SERVICE),
             "Remise en service du commutateur refusee");

    cout << "\n=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    parc.afficherInventaire();
    cout << "\n=== INVENTAIRE FILTRE : EN SERVICE ===\n";
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);

    cout << "\n=== 3. BILAN AVANT SUPPRESSION ===\n";
    bilan(parc, 6, 14600, 1370);
    cout << "\n=== 4. RETRAIT DU POSTE LENOVO ===\n";
    verifier(parc.supprimerEquipement(2), "Suppression de l'ID 2");
    verifier(!parc.rechercherParId(2) && !parc.rechercherParNumeroSerie("LEN-002"),
             "Poste introuvable par ID et par serie apres suppression");
    verifier(!parc.supprimerEquipement(2) && !parc.changerEtat(2, EtatEquipement::EN_SERVICE),
             "Suppression et changement d'etat impossibles pour un ID absent");
    bilan(parc, 5, 13600, 1320);
}

void testerCycleDeVie() {
    cout << "\n=== 5. PORTEE, COPIE ET ETATS ===\n";
    cout << "Avant le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    {
        PosteTravail poste("PC-A", "Dell", "OptiPlex", 2024, 1000, "Linux", 32);
        auto serveur = make_unique<Serveur>("SRV-B", "HPE", "DL360", 2022, 3000, 8, 2, false);
        verifier(poste.getEtat() == EtatEquipement::EN_SERVICE &&
                 serveur->getEtat() == EtatEquipement::EN_SERVICE,
                 "Les deux objets demarrent en service");
        poste.afficherInfos();
        serveur->afficherInfos();
        verifier(proche(poste.calculerCoutMaintenance(), 50), "32 Go, pas de majoration");
        verifier(proche(serveur->calculerCoutMaintenance(), 300), "8 coeurs, pas de majoration");

        poste.changerEtat(EtatEquipement::EN_MAINTENANCE);
        verifier(poste.getEtat() == EtatEquipement::EN_MAINTENANCE, "Passage en maintenance");
        PosteTravail copie(poste);
        verifier(copie.getId() != poste.getId() && copie.getNumeroSerie() == poste.getNumeroSerie()
                 && copie.getEtat() == poste.getEtat(), "Copie avec nouvel ID, meme serie et meme etat");
        cout << "Dans le bloc  : " << Equipement::getNbEquipementsActifs() << '\n';
        verifier(Equipement::getNbEquipementsActifs() == 3, "Deux objets sur la pile, un sur le tas");
        copie.changerEtat(EtatEquipement::EN_SERVICE);
        verifier(copie.getEtat() == EtatEquipement::EN_SERVICE &&
                 poste.getEtat() == EtatEquipement::EN_MAINTENANCE,
                 "Retour en service de la copie sans modifier l'original");

        poste.changerEtat(EtatEquipement::HORS_SERVICE);
        verifier(changementRefuse(poste, EtatEquipement::EN_SERVICE),
                 "Retour en service interdit apres reforme");
        verifier(changementRefuse(poste, EtatEquipement::EN_MAINTENANCE),
                 "Retour en maintenance interdit apres reforme");
        serveur->changerEtat(EtatEquipement::HORS_SERVICE);
        verifier(poste.getEtat() == EtatEquipement::HORS_SERVICE &&
                 proche(poste.calculerCoutMaintenance(), 0) &&
                 proche(serveur->calculerCoutMaintenance(), 0), "Poste et serveur reformes, 0 EUR/an");
    }
    cout << "Apres le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    verifier(Equipement::getNbEquipementsActifs() == 0, "Les trois objets ont ete detruits");
}

// On fait varier les donnees d'un seul appareil a la fois.
bool posteRefuse(const string& serie, int annee, double prix, int ram) {
    try {
        PosteTravail poste(serie, "Dell", "PC", annee, prix, "Linux", ram);
    } catch (const invalid_argument&) {
        return true;
    }
    return false;
}

bool serveurRefuse(int coeurs, double stockage) {
    try {
        Serveur serveur("S", "HPE", "Serveur", 2020, 800, coeurs, stockage, false);
    } catch (const invalid_argument&) {
        return true;
    }
    return false;
}

bool reseauRefuse(int ports, double debit) {
    try {
        EquipementReseau reseau("R", "Cisco", "Switch", 2024, 700, ports, debit, "192.168.1.2");
    } catch (const invalid_argument&) {
        return true;
    }
    return false;
}

void testerLimites() {
    cout << "\n=== 6. SEUILS ET DONNEES INVALIDES ===\n";
    PosteTravail poste("P", "Dell", "Precision", 2025, 1000, "Linux", 64);
    Serveur s16("S16", "HPE", "DL360", 2024, 4000, 16, 2, true);
    Serveur s17("S17", "HPE", "DL360", 2024, 4000, 17, 2, true);
    EquipementReseau reseau("SW", "Netgear", "GS324T", 2024, 500, 24, 1, "192.168.1.1");
    verifier(proche(poste.calculerCoutMaintenance(), 75), "64 Go, majoration de 25 EUR");
    verifier(proche(s16.calculerCoutMaintenance(), 400) &&
             proche(s17.calculerCoutMaintenance(), 415), "16 puis 17 coeurs, 400 puis 415 EUR");
    verifier(proche(reseau.calculerCoutMaintenance(), 35), "1 Gbps, pas de majoration");

    bool prixRefuse = false;
    try {
        poste.setPrixAchat(0);
    } catch (const invalid_argument&) {
        prixRefuse = true;
    }
    verifier(prixRefuse, "Prix nul refuse");
    verifier(proche(poste.getPrixAchat(), 1000), "Prix initial conserve apres le refus");
    poste.setPrixAchat(1200);
    verifier(proche(poste.calculerCoutMaintenance(), 85), "Nouveau prix pris en compte");

    verifier(posteRefuse("P1", 2023, -1, 8), "Prix negatif refuse");
    verifier(posteRefuse("", 2023, 900, 8), "Numero de serie vide refuse");
    verifier(posteRefuse("P2", 1989, 900, 8), "Annee 1989 refusee");
    verifier(posteRefuse("P3", 2023, 900, 0), "RAM nulle refusee");
    verifier(serveurRefuse(0, 1), "Nombre de coeurs nul refuse");
    verifier(serveurRefuse(2, -1), "Stockage negatif refuse");
    verifier(reseauRefuse(0, 10), "Nombre de ports nul refuse");
    verifier(reseauRefuse(24, 0), "Debit nul refuse");
    verifier(Equipement::getNbEquipementsActifs() == 4,
             "Aucun objet supplementaire apres les constructions refusees");
}

int main() {
    try {
        demonstration();
        verifier(Equipement::getNbEquipementsActifs() == 0, "Tous les objets du parc sont liberes");
        testerCycleDeVie();
        testerLimites();
        verifier(Equipement::getNbEquipementsActifs() == 0, "Compteur final a zero");
        cout << "\nBILAN : " << nbTests << " tests reussis.\n";
        return 0;
    } catch (const exception& erreur) {
        cerr << "[ECHEC] " << erreur.what() << '\n';
        return 1;
    }
}
