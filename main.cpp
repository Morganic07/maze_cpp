#include <iostream>
#include "maze.h"
#include "agent.h"

int main() {
    Maze source("sources/source.mz", 21, 12);

    Agent agent(source.getEntree() % source.getDimX(),
                source.getEntree() / source.getDimX());
    source.dessinerAgent(agent.getX(), agent.getY());

    std::cout << "Affichage du labyrinthe" << std::endl;
    source.afficherAscii();

    std::cout << "Distance euclidienne agent -> sortie : "
              << source.distanceEuclidienne(agent.getX(), agent.getY()) << std::endl;
    std::cout << "Distance de Manhattan agent -> sortie : "
              << source.distanceManhattan(agent.getX(), agent.getY()) << std::endl;

    std::cout << "Position de l'agent :" << std::endl;
    std::cout << "x : " << agent.getX() << " y : " << agent.getY() << std::endl;

    return 0;
}
