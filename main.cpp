#include <iostream>
#include <exception>
#include "maze.h"
#include "agent.h"

int main(int argc, char* argv[]) {
    std::string fichier = "sources/source.mz";
    if (argc > 1) {
        fichier = argv[1];
    }

    try {
        Maze source(fichier, 21, 12);

        Agent agent(source.getEntree() % source.getDimX(),
                    source.getEntree() / source.getDimX());
        source.setAgent(agent.getX(), agent.getY());

        std::cout << "Affichage du labyrinthe" << std::endl;
        source.afficherAscii();

        std::cout << "Distance euclidienne agent -> sortie : "
                  << source.distanceEuclidienne(agent.getX(), agent.getY()) << std::endl;
        std::cout << "Distance de Manhattan agent -> sortie : "
                  << source.distanceManhattan(agent.getX(), agent.getY()) << std::endl;

        std::cout << "Position de l'agent :" << std::endl;
        std::cout << "x : " << agent.getX() << " y : " << agent.getY() << std::endl;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << std::endl;
        return 1;
    }

    return 0;
}
