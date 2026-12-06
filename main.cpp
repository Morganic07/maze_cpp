#include <iostream>
#include "maze.h"
#include "agent.h"

int main() {
    Maze source("sources/source.mz", 21, 12);

    std::cout << " Affichage du labyrinthe " << std::endl;
    source.afficherAscii();

    std::cout << "Distance euclidienne agent -> sortie : " << source.distanceEuclidienne() << std::endl;
    std::cout << "Distance de Manhattan agent -> sortie : " << source.distanceManhattan() << std::endl;

    std::cout << "Position de l'agent :" << std::endl;
    Agent agent(source.getEntree() % source.getDimX(), source.getEntree() / source.getDimX());
    std::cout << "x : " << agent.getX() << " y : " << agent.getY() << std::endl;
    return 0;
}
