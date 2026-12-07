#include <iostream> 
#include <cstdlib> //srand
#include <ctime> //time (sert de graine pour srand)
#include "maze.h" 
#include "agent.h" 

int main() {
    srand(time(nullptr)); //Pour que le hasard change à chaque lancement

    Maze maze("source.mz", 21, 12);
    Agent agent1(maze); //agent posé à l'entrée 


    maze.afficherAscii();

    std::cout << "distance euclidienne agent-sortie : "
              << maze.distanceEuclidienne(agent1.getX(), agent1.getY()) << std::endl;


    std::cout << "distance de Manhattan agent-sortie : "
              << maze.distanceManhattan(agent1.getX(), agent1.getY()) << std::endl;



/* //Lance l'exploration 1 fois (avec animation)

    agent1.explorer(maze, true); //l'agent avance au hasard jusqu'a la sortie, true = animation, false = pas d'animation


    std::cout << "nb de pas : " << agent1.getnbpas() << std::endl;
    std::cout << "nb de cases differentes visitees : " << agent1.getnbcases() << std::endl;
*/



    //variables pour les indicateurs
    int somme = 0; //total des cases, pour la moyenne
    //plus grand nombre de cases et numéro du test associé 
    int maxcase = 0; 
    int numtestmaxcase = 0;
    //252 est le nombre max de cases ds le maze donc n'importe quel test fera moins
    int mincase = 252;
    int numtestmincase = 0; 

    //100 explorations
    for (int i = 1; i <= 100; i++) {

        Agent agent2(maze);
        agent2.explorer(maze, false); //false pr enlever l'animation

        int cases = agent2.getnbcases();
        std::cout << "Test " << i << " : " << cases << " cases" << std::endl;

        if (cases > maxcase) { 
            maxcase = cases; 
            numtestmaxcase = i;      }
        if (cases < mincase) { 
            mincase = cases; 
            numtestmincase = i; }

        somme = somme + cases;
    }

    //affichage des indicateurs
    std::cout << std::endl;
    std::cout << "Indicateurs sur 100 tests :" << std::endl;
    std::cout << "Moyenne : " << somme / 100.0 << std::endl; 
    std::cout << "Max : " << maxcase << " (test " << numtestmaxcase << ")" << std::endl;
    std::cout << "Min : " << mincase << " (test " << numtestmincase << ")" << std::endl;

    return 0;
}
