#include <iostream>
#include "maze.h"

int main() {
    Maze laby("source.mz", 21, 12);

    std::cout << " Affichage du labyrinthe " << std::endl;
    laby.afficherAscii();

    std::cout << "Distance euclidienne agent -> sortie : " << laby.distanceEuclidienne() << std::endl;
    std::cout << "Distance de Manhattan agent -> sortie : " << laby.distanceManhattan() << std::endl;

    return 0;
}
