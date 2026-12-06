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




              
    int nbPas = 0; //chaque déplacement compte, même les retours en arrière
    int nbCases = 1; //cases différentes visitées, on compte la case de départ

    bool visite[21 * 12] = {false}; //visite[i] = true si l'agent est déjà passé sur la case i
    visite[maze.getEntree()] = true;

    //on avance tant que l'agent n'est pas sur la sortie
    while (!maze.estSortie(agent.getX(), agent.getY())) {

        char directions[4]; //tableau vide pour stocker les directions libres autour de l'agent

        //la fonction observer remplit le tableau direction directement, renvoit aussi le nombre de directions libres
        int nbdispo = agent.observer(maze, directions);

        //choisir tire une des nbdispo premieres cases du tableau au hasard
        char choix = agent.choisir(directions, nbdispo);

        agent.deplacer(maze, choix);
        nbPas++;

        //si c'est une nouvelle case, on la marque et on la compte
        int i = agent.getY() * maze.getDimX() + agent.getX();
        if (!visite[i]) {
            visite[i] = true;
            nbCases++;
        }
    }

    maze.afficherAscii();
    std::cout << "Sortie atteinte !" << std::endl;
    std::cout << "Nombre de pas : " << nbPas << std::endl;
    std::cout << "Nombre de cases differentes visitees : " << nbCases << std::endl;


    return 0;
}
