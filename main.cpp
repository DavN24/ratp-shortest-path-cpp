#include "FonctionDerivee_parser.cpp"
//#include "Grade.hpp"
#include <string>
#include <iostream>

using namespace std;

// NODIER David
// Groupe : M1 ISI 1 

int main() {

    // Initialisation de l'objet
    ClassDerivee_station_parser station_derivee;
    

    // On charge les données des stations et des connexions
    station_derivee.read_station_file("s.csv");
    station_derivee.read_connection_file("c.csv");

    // Identifiants de stations de départ et d'arrivée
    uint64_t start_id, end_id; 
    
    // Noms des stations de départ et d'arrivée
    string departure_name, arrival_name;
    // Exemple id = 1722 pour Saint-Lazare
    // Exemple id = 2062 pour Bastille
    // Exemple id = 2233 pour Jussieu ligne 10
    // Exemple id = 2207 pour Paris-Austerliz

    // On demande à l'utilisateur de saisir l'id de départ et d'arrrivée
    cout << "------------------------------------------" <<endl;
    cout << "------------------------------------------" <<endl;
    cout << "Please enter the departure station id :";
    cin >> start_id;
    cout << "Please enter the arrival station id : ";
    cin >> end_id;
    cout << "------------------------------------------" <<endl;
    cout << "------------------------------------------" <<endl;
    cout << "  " <<endl;
    cout << "  " <<endl;

    
    // On calcul et on affiche le chemin
    vector<pair<uint64_t, uint64_t>> plus_court_chemin = station_derivee.compute_and_display_travel(start_id, end_id);
    

    if (plus_court_chemin.empty()) {
        cout << "Aucun chemin trouvé, renvoyer si les stations sont bien connectés ou vérifiez l'id des stations" << endl; 
    }

    // On ignore les caractères résiduels dans cin précédent
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // On demande à l'utilisateur le nom du staion de départ et d'arrivée
    cout << "" <<endl;
    cout << "" <<endl;

    cout << "Enter departure station name: ";
    getline(cin, departure_name);
    cout << "Enter arrival station name: ";
    getline(cin, arrival_name);

    cout << "" <<endl;
    cout << "" <<endl;

    // On calcul et on affiche le chemin
    vector<pair<uint64_t, uint64_t>> plus_court_chemin_nom = station_derivee.compute_and_display_travel(departure_name, arrival_name);
    

    if (plus_court_chemin_nom.empty()) {
        cout << "Aucun chemin trouvé, revoyer si les stations sont bien connectés ou vérifiez l'id des stations" << endl; 
    }


    return 0;

}