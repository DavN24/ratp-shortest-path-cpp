#include "Generic_mapper.hpp"

// NODIER David
// Groupe : M1 ISI 1 


using namespace std;

// Nom de la classe dérivée qui hérite de la classe Generic_mapper

class ClassDerivee_station_parser : public travel::Generic_mapper {
   
    protected :

        // On rajoute l'information sur la direction à prendre 
        unordered_map<uint64_t, string> direction;

        // Question 1 pour lire les informations des stations
        void read_stations(const string & _filename) override;  

        // Question 5 pour avoir les informations lié à la connection entre les stations
        void read_connections(const string & _filename) override;
       
    public : 

        // Lire les fichiers stations 
        void read_station_file(const string filename) {
            read_stations(filename);
        }

        // Lire les fichiers connections 
        void read_connection_file(const string filename) {
            read_connections(filename);
        }
    

        // Question 8 pour calculer l'algorithme de Dijkstra
        vector<pair<uint64_t,uint64_t>>  compute_travel(uint64_t _start, uint64_t _end) override ;
        
        // Question 10 pour afficher le plus court chemin
        vector<pair<uint64_t,uint64_t> > compute_and_display_travel(uint64_t _start, uint64_t _end) override ;

        
        // Bonus Question 12 surcharge des fonctions pour utiliser le nom des stations
        // Pour calculer l'algorithme de Dijkstra
        vector<pair<uint64_t,uint64_t>>  compute_travel(const string& departure_name, const string& arrival_name) override ;
        
        // Pour afficher le plus court chemin
        vector<pair<uint64_t,uint64_t> > compute_and_display_travel(const string& departure_name, const string& arrival_name) override ;
      
        // Fonction qui permet de trouver l'id à partir du nom de station
        uint64_t name_to_id(const string& station_name, const string& station_id);

};