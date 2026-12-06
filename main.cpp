#include <iostream>
#include "maze.h"
#include "agent.h"

int main() {
    Maze maze("source.mz", 21, 12);

    Agent agent(maze, 3, 1);
    

    maze.afficherAscii();

    std::cout << "Distance euclidienne agent-sortie : "
              << maze.distanceEuclidienne(agent.getX(), agent.getY()) << std::endl;


    std::cout << "Distance de Manhattan agent-sortie : "
              << maze.distanceManhattan(agent.getX(), agent.getY()) << std::endl;


    char directions[4];
    int nbdispo = agent.observer(maze, directions);

    std::cout << "Deplacements possibles : " ;

    for (int i = 0; i < nbdispo; i++) {
        if (directions[i] == 'h') std::cout << "haut " ;
        if (directions[i] == 'b') std::cout << "bas " ;
        if (directions[i] == 'g') std::cout << "gauche " ;
        if (directions[i] == 'd') std::cout << "droite " ;
    }
    std::cout << std::endl;


    return 0;
}
