# RATP Shortest Path - C++

Projet réalisé dans le cadre de l'UE **Programmation C++ avancée** en Master 1.

L'objectif de ce projet est de développer une application en C++ permettant de calculer le plus court chemin entre deux stations de métro à partir de données RATP au format CSV.

Le réseau est modélisé sous forme de graphe pondéré :

- les stations représentent les sommets du graphe ;
- les connexions entre stations représentent les arêtes ;
- le poids des arêtes correspond au temps de trajet entre deux stations.

L'algorithme utilisé pour trouver le plus court chemin est l'algorithme de **Dijkstra**.

## Fonctionnalités

- Lecture des stations depuis un fichier CSV
- Lecture des connexions entre stations depuis un fichier CSV
- Stockage des données avec des structures C++ adaptées
- Calcul du plus court chemin entre deux stations avec l'algorithme de Dijkstra
- Affichage du trajet optimal
- Affichage du temps total en secondes et en minutes
- Gestion des changements de ligne
- Recherche d'itinéraire à partir des identifiants de stations
- Recherche d'itinéraire à partir des noms de stations

## Technologies utilisées

- C++
- Programmation orientée objet
- STL C++
- `unordered_map`
- `vector`
- `priority_queue`
- `ifstream`
- `sstream`
- Algorithme de Dijkstra
- Fichiers CSV

## Structure du projet

```txt
.
├── main.cpp
├── FonctionDerivee_parser.cpp
├── FonctionDerivee_parser.hpp
├── Generic_station_parser.hpp
├── Generic_connection_parser.hpp
├── Generic_mapper.hpp
├── Grade.hpp
├── s.csv
├── c.csv
├── stations.csv
├── connections.csv
└── Project_report_NODIER_David.pdf
```

## Compilation

Pour compiler le projet, utiliser la commande suivante :

```bash
g++ -std=c++17 main.cpp -o ratp_app
```

## Exécution

Après compilation, lancer le programme avec :

```bash
./ratp_app
```

Sous Windows :

```bash
ratp_app.exe
```

Le programme demande ensuite à l'utilisateur de saisir :

1. l'identifiant de la station de départ ;
2. l'identifiant de la station d'arrivée ;
3. le nom de la station de départ ;
4. le nom de la station d'arrivée.

## Exemple d'utilisation

```txt
Please enter the departure station id: 1722
Please enter the arrival station id: 2062
```

Le programme affiche ensuite le meilleur trajet trouvé, les lignes à emprunter, les changements de ligne éventuels et le temps total du trajet.

## Principe de l'algorithme

L'algorithme de Dijkstra permet de trouver le plus court chemin entre une station de départ et une station d'arrivée.

Le fonctionnement général est le suivant :

1. La distance de la station de départ est initialisée à 0.
2. Les autres distances sont initialisées à l'infini.
3. Une file de priorité permet de traiter en priorité la station ayant la distance minimale.
4. Pour chaque station visitée, les stations voisines sont analysées.
5. Si un chemin plus court est trouvé, la distance minimale est mise à jour.
6. Une fois le calcul terminé, le chemin est reconstruit depuis la station d'arrivée jusqu'à la station de départ.

## Auteur

David NODIER  
Master Ingénierie des Systèmes Intelligents  
Sorbonne Université

## Remarque

Ce projet a été réalisé dans un cadre universitaire afin de mettre en pratique :

- la programmation orientée objet en C++ ;
- l'héritage ;
- la lecture de fichiers CSV ;
- les structures de données de la STL ;
- l'implémentation d'un algorithme de graphe.