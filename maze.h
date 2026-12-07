#ifndef MAZE_H
#define MAZE_H

#include <string> //std::string

class Maze {
private :
    int dimX;
    int dimY;
    int entree;
    int sortie;
    int map[21 * 12]; //cases indexées de 0 à 251
    char asciiMap[21 * 12];

public :
    //constructeurs
    Maze(); 
    Maze(std::string filename, int x, int y); 

    void afficherAscii();

    void dessinerAgent(int x, int y);
    bool estLibre(int x, int y); //vérif si une case peut etre traversée ()
    bool estSortie(int x, int y); //verif si une case est une sortie 

    float distanceEuclidienne(int agentX, int agentY);
    int distanceManhattan(int agentX, int agentY);

    //getters pour l'agent
    int getDimX();
    int getDimY();

    int getCase(int x, int y); //permet de savoir la valeur d'une case dans le labyrinthe à partir de ses coordonnées (si c'est un mur, une entrée, une sortie etc)

    int getEntree(); //permet de savoir la position de l'entrée du labyrinthe, pour poser l'agent sur la case de départ 
};

#endif
