#ifndef MAZE_H
#define MAZE_H

#include <string>

class Maze {
private :
    int dimX;
    int dimY;
    int entree;
    int sortie;
    int agent;

    int map[21 * 12];
    char asciiMap[21 * 12];

public :
    Maze();
    Maze(std::string filename, int x, int y);

    void afficherAscii();

    float distanceEuclidienne();
    int distanceManhattan();


};

#endif
