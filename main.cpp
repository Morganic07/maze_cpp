#include <iostream>
#include <cstdlib>
#include <ctime>
#include "maze.h"
#include "agent.h"

int main() {
    srand(time(nullptr)); //une seule fois, pour que le hasard change à chaque lancement

    Maze maze("source.mz", 21, 12);

    Agent agent(maze, 3, 1);
    

    maze.afficherAscii();

    std::cout << "Distance euclidienne agent-sortie : "
              << maze.distanceEuclidienne(agent.getX(), agent.getY()) << std::endl;


    std::cout << "Distance de Manhattan agent-sortie : "
              << maze.distanceManhattan(agent.getX(), agent.getY()) << std::endl;


    char directions[4]; //tableau vide pour stocker les directions libres autour de l'agent

    //la fonction observer remplit le tableau direction directement, renvoit aussi le nombre de directions libres
    int nbdispo = agent.observer(maze, directions);

    std::cout << "Deplacements possibles : " ;

    //le tableau est deja rempli, on le lit juste
    //on s'arrete à nbdispo pour ne pas afficher les cases vides
    for (int i = 0; i < nbdispo; i++) {
        std::cout << directions[i] << " " ;
    }
    std::cout << std::endl;

    //choisir tire une des nbdispo premieres cases du tableau au hasard
    char choix = agent.choisir(directions, nbdispo);
    std::cout << "Direction choisie : " << choix << std::endl;


    return 0;
}
