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


    int directions[4];
    int nb = agent.observer(maze, directions);
    
    std::cout << "Deplacements possibles : " ;

    //directions : 0=haut 1=bas 2=gauche 3=droite
    for (int i = 0; i < nb; i++) {
        if (directions[i] == 0) std::cout << "haut " ;
        if (directions[i] == 1) std::cout << "bas " ;
        if (directions[i] == 2) std::cout << "gauche " ;
        if (directions[i] == 3) std::cout << "droite " ;
    }
    std::cout << std::endl;


    return 0;
}
