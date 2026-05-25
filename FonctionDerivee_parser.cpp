#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <queue>
#include <vector>
#include <limits>
#include <algorithm>
#include "FonctionDerivee_parser.hpp"

using namespace std;

// NODIER David
// Groupe : M1 ISI 1 

// Implémentation de la classe read_stations
void ClassDerivee_station_parser::read_stations(const string& _filename) {
   
    string line; 
    ifstream file(_filename);
    
    // Erreur
    if (!file.is_open()) {
        cerr << "Erreur d'ouverture du fichier :" << _filename << endl;
        return;
    }

    // On saute l'entete 
    getline(file, line);

 
    // On va lire les données de la station
    while(getline(file, line)) {
        
        istringstream line_csv(line) ;
        // Données de la station
        string name, line_id, adress, line_name, desc_line;

        // On prend les données
        // Nom du station
        getline(line_csv, name, ',');
        // Numéro id de la station
        getline(line_csv, line_id, ',');
        // Numéro de ligne métro
        getline(line_csv, line_name, ',');
        // Adresse du ligne métro  
        getline(line_csv, adress, ',');
        // Direction aller-retour  
        getline(line_csv, desc_line);
        
        // On gère les exceptions
        try {
            
            // Conversion de str en uint64_t
            uint64_t id = stoull(line_id);
            // On crée une nouvelle station
            travel::Station station = {name, line_id, adress, line_name};
            
            // On stocke tous les stations 
            stations_hashmap[id] = station;
            // Direction
            direction[id] = desc_line;

        //    cout << stations_hashmap[id] << endl ;
        } 

        catch (const out_of_range&) {
            cerr << "Erreur : hors limites" << endl;
        }
    }    
        
}

// Classe qui donne les connections entre stations
void ClassDerivee_station_parser::read_connections(const string& _filename) {

    string line; 
    ifstream file(_filename);

    // On envoie Erreur
    if(!file.is_open()) {
        cerr << "Erreur, le fichier est indisponible" << _filename << endl;
        return ; 
    }

    // On saute l'entete qui décrit les différents paramètres dans le ficher .csv 
    getline(file, line);
    
    // Tant qu'on a pas lu toutes les lignes
    while(getline(file, line)) {

        istringstream line_csv(line) ;
       // Données de la station
        string station1_id, station2_id, distance;   

        // On prend les données
        getline(line_csv,  station1_id, ',');
        getline(line_csv,  station2_id, ',');
        getline(line_csv, distance);
     
        // On gère les exceptions 
        try {
            
            uint64_t station1_id_num = stoull(station1_id);

            uint64_t station2_id_num = stoull(station2_id);

            uint64_t temps_num = stoull(distance);
        
        
            // On stocke tous les connexions
            connections_hashmap[station1_id_num][station2_id_num] = temps_num;
                
        //    cout << "Station " << station1_id_num << " connecte avec " <<  station2_id_num << " avec un temps de " << temps_num << endl;
        } 
        
        // On définit les exceptions 
        // Erreur, si dépasse la limite
        catch (const out_of_range&) {
            cerr << "Depasse la limite" << endl;
        }
        
        // Renvoie une erreur si argument invalide
        catch (const invalid_argument&) {
            cerr << "Erreur lie a des arguments invalides" << endl;
        }
    }    
}


// Question 9
// Algorithme de Dijkstra
vector<pair<uint64_t, uint64_t>> ClassDerivee_station_parser::compute_travel(uint64_t  start, uint64_t  end) {
    
    // on définit distance_minimale et station_precedente avec unordered_map
    unordered_map<uint64_t, uint64_t> distance_min;
    unordered_map<uint64_t, uint64_t> station_precedente;
    // On définit une file de priorité dans lequel la station avec le temps le plus rapide est devant  
    priority_queue<pair<uint64_t, uint64_t>, vector<pair<uint64_t, uint64_t>>, greater<pair<uint64_t, uint64_t>>> priority_queue;  

    // On initialise à inf sauf pour la valeur de départ 
    for (const auto& connection_station : connections_hashmap) {
        distance_min[connection_station.first] = numeric_limits<uint64_t>::max();
    }

    // On initialise à 0, la distance du premier station
    distance_min[start] = 0;
    // ajout dans la file de priorité la première station avec un distance de 0
    priority_queue.push(pair<uint64_t, uint64_t>(0, start));

    // On réalise un boucle while tant qu'on a pas visité toutes les stations dans priority_queue
    while(!priority_queue.empty()) {

        // Sommet du priority_queue
        auto top = priority_queue.top();
        uint64_t current_id_station = top.second;
        uint64_t current_distance_station = top.first;
        priority_queue.pop();
        
        // Si la distance du station actuelle du priority_queue est supérieur au distance_min déjà trouvée pour cette station
        // alors il n'est pas nécessaire de le traiter à nouveau cette station 
        if (current_distance_station > distance_min[current_id_station]) {
            continue;
        }
        
        // On analyse les stations voisins 
        for (const pair<const uint64_t, uint64_t>& neighbor_station : connections_hashmap[current_id_station]) {
            // Récupère l'id du station voisine 
            uint64_t next_station = neighbor_station.first;
            // Récupère le cout de déplacement
            uint64_t cost = neighbor_station.second;
            // On calcule la distance cumulée avec le cout 
            uint64_t distance_new = current_distance_station + cost;
            
            // Si la nouvelle distance calculée est plus petite que la distance minimale 
            if (distance_new < distance_min[next_station]) { 
                
                // La distance calculée devient la nouvelle distance minimale 
                distance_min[next_station] = distance_new;
                station_precedente[next_station] = current_id_station;
                
                // On met à jour la nouvelle station 
                pair<uint64_t, uint64_t> update_station = {distance_new, next_station};

                // On l'ajouter dans la priority_queue
                priority_queue.push(update_station);
            }

        }

    }

    // On reconstruit le chemin du station de départ jusqu'à l'arrivée
    vector <pair<uint64_t, uint64_t>> plus_court_chemin;
    
    // Verifie si un chemin existe
    if (station_precedente.find(end) != station_precedente.end()) {

        // On parcourt du station d'arrivée au station de départ
        for (uint64_t iteration = end; iteration !=start; iteration = station_precedente[iteration]) {
            
            // On insère la station et sa distance minimale
            plus_court_chemin.insert(plus_court_chemin.begin(), pair<uint64_t, uint64_t>(iteration, distance_min[iteration]));
            
            // Si plus de station disponible dans le chemin
            if (station_precedente.find(iteration) == station_precedente.end()) {
                break;
            }  

        } 
        
        // On insert la station de départ
        plus_court_chemin.insert(plus_court_chemin.begin(), pair<uint64_t, uint64_t>(start, distance_min[start]));
    
    }
        return plus_court_chemin;
        
}

    
    

// Question 10
// On réalise l'affichage à partir de l'algorithme du plus court chemin
vector<pair<uint64_t, uint64_t>> ClassDerivee_station_parser::compute_and_display_travel(uint64_t  start, uint64_t  end) {
    
    // On définit le vecteur plus court chemin calculé à partir de compute_travel
    vector<pair<uint64_t, uint64_t>> plus_court_chemin ;
    

    // On gère les exceptions 
    try {
        // On calcule le plus court chemin
        plus_court_chemin =  compute_travel(start, end);
        
        // On affiche un message si aucun chemin trouvé
        if (plus_court_chemin.empty()) {
            cout << "Aucun chemin trouvé" << endl;
            return plus_court_chemin;
        }

        // On affiche la station de départ et la station d'arrivée avec leur ligne de métro initiale
        // On suit l'exemple présent dans le fichier sur moodle
        cout << "Best way from " << stations_hashmap.at(start).name << " (line " << stations_hashmap.at(start).line_name << ")" << " to " << stations_hashmap.at(end).name << " (line " << stations_hashmap.at(end).line_name << ")" << " is :" << endl;

        // On initialise le temps total et le temps précédent à 0  
        uint64_t final_time = 0;
        uint64_t time_in_minute = 0;
        uint64_t previous_time = 0;
       
        // on stocke le point de départ et la ligne précédente
        uint64_t new_start = start;
        string previous_line = stations_hashmap.at(start).line_name;

        // boucle for pour afficher chaque étape du chemin
        for (size_t i = 1; i < plus_court_chemin.size(); ++i ) {

            // station_actuelle et temps pour arriver à la station actuelle
            uint64_t current_station = plus_court_chemin[i].first;
            uint64_t reach_time_current_station = plus_court_chemin[i].second;
            // Nom de la ligne de métro du station actuelle
            string current_line = stations_hashmap.at(current_station).line_name;


        

            // si il y a changement de ligne ou si c'est la dernière station
            if (current_line != previous_line || i == plus_court_chemin.size() - 1) {
                
                // On affiche le ligne à prendre
                if (stations_hashmap.at(new_start).name != stations_hashmap.at(current_station).name && new_start != current_station) {
                    // On affiche la direction
                    cout << "Take direction :" << direction[new_start] <<endl;
                    // On donne les instructions pour donner le numéro de ligne à prendre
                    cout << " Take line " << previous_line << ", From " << stations_hashmap.at(new_start).name << " to " << stations_hashmap.at(current_station).name << " (" << (reach_time_current_station - previous_time) << " secondes)" << ", get off at the " << stations_hashmap.at(current_station).name << " stop " << endl;

                }

                 // On gère les changements de ligne dans une même gare 
                if (stations_hashmap.at(new_start).name == stations_hashmap.at(current_station).name || current_line != previous_line) {

                cout << "Change to line " << current_line << " at " << stations_hashmap.at(current_station).name << " (" << (reach_time_current_station - previous_time) << " secondes)" <<endl;
            
                }

                // Mise à jour des paramètres après le changement pour la nouvelle station
                new_start = current_station;
                previous_line = current_line;
                previous_time = reach_time_current_station;

            }

            final_time = reach_time_current_station;
            time_in_minute = final_time / 60 ;

        }
        
        // On affiche le temps total en secondes et en minutes 
        cout << "After " << final_time << " secondes (around " << time_in_minute << " minutes) " << ", you have reached your destination." << endl;
        cout << "  " <<endl;

    } catch (const out_of_range& erreur) {

        cout << "Erreur : " << erreur.what() << " - Station ID non trouvée." <<endl;
    }

    return plus_court_chemin;

}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// BONUS Question 12
// Surcharge des fonctions pour permettre de trouver le plus court chemin à partir des noms de stations

uint64_t ClassDerivee_station_parser::name_to_id(const string& station_name, const string& station_id = "") {
    
    auto& station = get_stations_hashmap();
    
    // On va parcourir toutes les paires pour trouver l'id du station concerné dans le hashmap
    for (const auto& hashmap : station) {
        // On vérifie si le nom du station est similaire

        if(hashmap.second.name == station_name && (station_id.empty() || hashmap.second.line_id == station_id) ) {
            
            // Retourne l'id du station 
            return hashmap.first;
        }

    }

    throw runtime_error("Station name not found");

} 



// Surcharge de la fonction compute_travel
vector<pair<uint64_t, uint64_t>> ClassDerivee_station_parser::compute_travel(const string& departure_name, const string& arrival_name) {

    try {

        // On utilise la fonction name_to_id pour convertir le nom en id
        uint64_t departure_id = name_to_id(departure_name);
        uint64_t arrival_id = name_to_id(arrival_name);
        
        // On utilise la fonction compute_travel pour calculer le plus court chemin
        return compute_travel(departure_id, arrival_id);

    }

    catch(const exception& erreur) {

        cerr << "Erreur, ne peut pas calculer le plus court chemin :" << erreur.what() << endl;
        return {};
    }

}



// On surcharge l'affichage à partir de l'algorithme du plus court chemin
vector<pair<uint64_t, uint64_t>> ClassDerivee_station_parser::compute_and_display_travel(const string& departure_name, const string& arrival_name) {
    
    // On définit le vecteur plus court chemin calculé à partir de compute_travel
    vector<pair<uint64_t, uint64_t>> plus_court_chemin ;
    

    // On gère les exceptions 
    try {
        // On calcule le plus court chemin
        plus_court_chemin =  compute_travel(departure_name, arrival_name);
        uint64_t start = name_to_id(departure_name);
        uint64_t end = name_to_id(arrival_name);

        
        // On affiche un message si aucun chemin trouvé
        if (plus_court_chemin.empty()) {
            cout << "Aucun chemin trouvé" << endl;
            return plus_court_chemin;
        }

        // On affiche la station de départ et la station d'arrivée avec leur ligne de métro initiale
        // On suit l'exemple présent dans le fichier sur moodle
        cout << "Best way from " << stations_hashmap.at(start).name << " (line " << stations_hashmap.at(start).line_name << ")" << " to " << stations_hashmap.at(end).name << " (line " << stations_hashmap.at(end).line_name << ")" << " is :" << endl;

        // On initialise le temps total et le temps précédent à 0  
        uint64_t final_time = 0;
        uint64_t time_in_minute = 0;
        uint64_t previous_time = 0;
       
        // on stocke le point de départ et la ligne précédente
        uint64_t new_start = start;
        string previous_line = stations_hashmap.at(start).line_name;

        // boucle for pour afficher chaque étape du chemin
        for (size_t i = 1; i < plus_court_chemin.size(); ++i ) {

            // station_actuelle et temps pour arriver à la station actuelle
            uint64_t current_station = plus_court_chemin[i].first;
            uint64_t reach_time_current_station = plus_court_chemin[i].second;
            // Nom de la ligne de métro du station actuelle
            string current_line = stations_hashmap.at(current_station).line_name;


        

            // si il y a changement de ligne ou si c'est la dernière station
            if (current_line != previous_line || i == plus_court_chemin.size() - 1) {
                
                // On affiche le ligne à prendre
                if (stations_hashmap.at(new_start).name != stations_hashmap.at(current_station).name && new_start != current_station) {
                    // On affiche la direction
                    cout << "Take direction :" << direction[new_start] <<endl;
                    // On donne les instructions pour donner le numéro de ligne à prendre
                    cout << " Take line " << previous_line << ", From " << stations_hashmap.at(new_start).name << " to " << stations_hashmap.at(current_station).name << " (" << (reach_time_current_station - previous_time) << " secondes)" << ", get off at the " << stations_hashmap.at(current_station).name << " stop " << endl;

                }

                 // On gère les changements de ligne dans une même gare 
                if (stations_hashmap.at(new_start).name == stations_hashmap.at(current_station).name || current_line != previous_line) {

                cout << "Change to line " << current_line << " at " << stations_hashmap.at(current_station).name << " (" << (reach_time_current_station - previous_time) << " secondes)" <<endl;
            
                }

                // Mise à jour des paramètres après le changement pour la nouvelle station
                new_start = current_station;
                previous_line = current_line;
                previous_time = reach_time_current_station;

            }

            final_time = reach_time_current_station;
            time_in_minute = final_time / 60 ;

        }
        
        // On affiche le temps total en secondes et en minutes 
        cout << "After " << final_time << " secondes (around " << time_in_minute << " minutes) " << ", you have reached your destination." << endl;
        cout << "  " <<endl;

    } catch (const out_of_range& erreur) {

        cout << "Erreur : " << erreur.what() << " - Station ID non trouvée." <<endl;
    }

    return plus_court_chemin;

}










