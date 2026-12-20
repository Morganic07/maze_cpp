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
    int somme = 0; //total des pas, pour la moyenne

    //plus grand nombre de pas et numéro du test associé
    int maxpas = 0;
    int numtestmaxpas = 0;
    
    int minpas = 1000000000;//valeur de départ énorme le nb de pas n'a pas de plafond n'importe quel test fera moins
    int numtestminpas = 0;

    //100 explorations
    for (int i = 1; i <= 100; i++) {

        Agent agent2(maze);
        agent2.explorer(maze, false); //false pr enlever l'animation

        int pas = agent2.getnbpas();
        std::cout << "Test " << i << " : " << pas << " pas" << std::endl;

        if (pas > maxpas) {
            maxpas = pas;
            numtestmaxpas = i;      }
        if (pas < minpas) {
            minpas = pas;
            numtestminpas = i; }

        somme = somme + pas;
    }

    //affichage des indicateurs
    std::cout << std::endl;
    std::cout << "Indicateurs sur 100 tests (nombre de pas) :" << std::endl;
    std::cout << "Moyenne : " << somme / 100.0 << std::endl;
    std::cout << "Max : " << maxpas << " (test " << numtestmaxpas << ")" << std::endl;
    std::cout << "Min : " << minpas << " (test " << numtestminpas << ")" << std::endl;

    return 0;
}
