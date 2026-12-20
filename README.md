# TP 4 · Gestion d’un parc informatique

L’application C++17 lance la démonstration automatisée de la partie 6.1.
Elle utilise un jeu de données en mémoire, recréé à chaque lancement.
Aucune saisie et aucune installation de bibliothèque externe ne sont nécessaires.

## Sous Windows avec PowerShell et g++ (MinGW-w64)

Extraire le ZIP, ouvrir le dossier contenant les fichiers .cpp dans VS Code, puis ouvrir un terminal PowerShell.
La commande suivante liste explicitement les six fichiers source.

~~~powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic Equipement.cpp PosteTravail.cpp Serveur.cpp EquipementReseau.cpp ParcInformatique.cpp main.cpp -o gestion_parc.exe
.\gestion_parc.exe
~~~

## Sous Linux avec g++ et GNU Make

Depuis le même dossier, compiler et exécuter les tests, puis nettoyer les fichiers générés.

~~~sh
make test
make clean
~~~

Pour compiler directement sans Make, utiliser les deux commandes suivantes.

~~~sh
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o gestion_parc
./gestion_parc
~~~

## Vérifier les résultats

- La dernière ligne attendue est « BILAN : 51 tests reussis. ». Un échec interrompt le programme avec le code de retour 1.
- L’inventaire complet contient six fiches. Après les changements d’état, le filtre « En service » conserve les ID 1, 2, 4 et 6.
- Le bilan avant suppression indique 14 600 EUR d’acquisition et 1 370 EUR de maintenance annuelle. Après retrait du poste 2, il reste 13 600 EUR et 1 320 EUR.
- Le compteur d’objets vivants revient à zéro. Il inclut les équipements hors service tant qu’ils restent en mémoire.
- Le numéro 7 est consommé par l’objet que le parc refuse pour doublon. Son identifiant ne sera pas réutilisé.

## Repères pour la lecture

- Rapport_TP.pdf regroupe les réponses, le diagramme de classes et les calculs.
- conception.txt reprend les relations du diagramme au format texte.
- traces_execution.txt contient la sortie réelle d’une exécution complète.
- main.cpp contient le scénario, le test du cycle de vie et les cas limites.
- Chaque classe possède un fichier .h pour son interface et un fichier .cpp pour ses définitions.
