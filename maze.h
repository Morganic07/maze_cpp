#ifndef MAZE_H
#define MAZE_H

#include <string>

class Maze {
private :
    int dimX;
    int dimY;
    int entree;
    int sortie;
    int map[21 * 12];
    char asciiMap[21 * 12];

public :
    Maze(); // constructeur par défaut
    Maze(std::string filename, int x, int y); // constructeur avec paramètres

    void afficherAscii();
    void setAgent(int x, int y);
    bool estLibre(int x, int y); //vérif si une case peut etre traversée ()
    bool estSortie(int x, int y); //verif si une case est une sortie (mm s,i l'agent se trouve sur la case)

    float distanceEuclidienne(int agentX, int agentY);
    int distanceManhattan(int agentX, int agentY);

    // l'agent ne peut pas lire la map car les infos sont privées, donc on lui donne des getters pour qu'il puisse accéder aux infos du labyrinthe
    int getDimX();
    int getDimY();

    int getCase(int x, int y); //permet de savoir la valeur d'une case dans le labyrinthe à partir de ses coordonnées (si c'est un mur, une entrée, une sortie etc)

    int getEntree(); //permet de savoir la position de l'entrée du labyrinthe
};

#endif
