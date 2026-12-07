#include <iostream>
#include <cstdlib>
#include <ctime>
#include "maze.h"
#include "agent.h"

int main() {
    srand(time(nullptr)); //Pour que le hasard change à chaque lancement

    Maze maze("source.mz", 21, 12);

    Agent agent(maze); //agent posé à l'entrée 


    maze.afficherAscii();

    std::cout << "Distance euclidienne agent-sortie : "
              << maze.distanceEuclidienne(agent.getX(), agent.getY()) << std::endl;


    std::cout << "Distance de Manhattan agent-sortie : "
              << maze.distanceManhattan(agent.getX(), agent.getY()) << std::endl;

    agent.explorer(maze); //l'agent avance au hasard jusqu'a la sortie

    maze.afficherAscii();
    std::cout << "Sortie atteinte !" << std::endl;
    std::cout << "Nombre de pas : " << agent.getNbPas() << std::endl;
    std::cout << "Nombre de cases differentes visitees : " << agent.getNbCases() << std::endl;


    return 0;
}
