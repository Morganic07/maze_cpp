#include <iostream> 
#include <cstdlib> //srand
#include <ctime> //time (sert de graine pour srand)
#include "maze.h" 
#include "agent.h" 

int main() {
    srand(time(nullptr)); //Pour que le hasard change à chaque lancement

    Maze maze("source.mz", 21, 12);
    Agent agent(maze); //agent posé à l'entrée 


    maze.afficherAscii();

    std::cout << "distance euclidienne agent-sortie : "
              << maze.distanceEuclidienne(agent.getX(), agent.getY()) << std::endl;


    std::cout << "distance de Manhattan agent-sortie : "
              << maze.distanceManhattan(agent.getX(), agent.getY()) << std::endl;

    agent.explorer(maze, true); //l'agent avance au hasard jusqu'a la sortie, true = animation, false = pas d'animation


    maze.afficherAscii();

    std::cout << "nb de pas : " << agent.getNbPas() << std::endl;
    std::cout << "nb de cases differentes visitees : " << agent.getNbCases() << std::endl;


    return 0;
}
