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

    std::cout << std::endl;
    std::cout << "distance euclidienne agent-sortie : "<< maze.distanceEuclidienne(agent1.getX(), agent1.getY()) << std::endl;
    std::cout << "distance de Manhattan agent-sortie : "<< maze.distanceManhattan(agent1.getX(), agent1.getY()) << std::endl;
    std::cout << std::endl;



/* //Lance l'exploration 1 fois (avec animation)

    agent1.explorer(maze, true); //l'agent avance au hasard jusqu'a la sortie, true = animation, false = pas d'animation


    std::cout << "nb de pas : " << agent1.getnbpas() << std::endl;
    std::cout << "nb de cases differentes visitees : " << agent1.getnbcases() << std::endl;
*/



    //VARABLES INDICATEURS DE PAS
    int sommepas = 0; //total des pas pour la moyenne

    int maxpas = 0; //plus grand nombre de pas 
    int numtestmaxpas = 0; //numéro du test qui a fait le plus de pas

    int minpas = 1000000000;//valeur de départ énorme le nb de pas n'a pas de plafond n'importe quel test fera moins
    int numtestminpas = 0;//numero du test qui a fait le moins de pas



    //VARIABNLES IONDICATEURS DE CASES
    int sommecases = 0; //total des cases, pour la moyenne

    //mm varaibles que pour le nb de pas
    int maxcase = 0;
    int numtestmaxcase = 0;

    int mincase = 252; //252 nb max de cases ds le maze donc n'importe quel test fera moins
    int numtestmincase = 0;





    //lancer les 100 tests
    for (int i = 1; i <= 100; i++) {

        Agent agent2(maze);
        agent2.explorationAleatoire(maze, false); //false pr enlever l'animation

        int pas = agent2.getnbpas();
        int cases = agent2.getnbcases();
        std::cout << "Test " << i << " : " << pas << " pas, " << cases << " cases différentes" << std::endl;

        if (pas > maxpas) {
            maxpas = pas;
            numtestmaxpas = i;      }
        if (pas < minpas) {
            minpas = pas;
            numtestminpas = i; }

        if (cases > maxcase) {
            maxcase = cases;
            numtestmaxcase = i;      }
        if (cases < mincase) {
            mincase = cases;
            numtestmincase = i; }

        sommepas = sommepas + pas;
        sommecases = sommecases + cases;
    }


    //parcoirs en profondeur 
    Agent agent3(maze);
    agent3.explorationProfondeur(maze, true);

    //affichage nb de pas
    std::cout << std::endl;
    std::cout << "PARCOURS ALEATOIRE :" << std::endl;

    std::cout << "nb de pas : " << std::endl;
    std::cout << "moyenne : " << sommepas / 100.0 << std::endl;
    std::cout << "max : " << maxpas << " test " << numtestmaxpas << std::endl;
    std::cout << "min : " << minpas << " test " << numtestminpas << std::endl;
    std::cout << std::endl;
    std::cout << "nb cases différentes explorées :" << std::endl;
    std::cout << "Moyenne : " << sommecases / 100.0 << std::endl;
    std::cout << "Max : " << maxcase << " test " << numtestmaxcase << std::endl;
    std::cout << "Min : " << mincase << " test " << numtestmincase << std::endl;

    std::cout << std::endl;
    std::cout << "PARCOURS PROFONDEUR :" << std::endl;    
    std::cout << "nb de cases dans ouvert : " << agent3.getnbcaseouvert() << std::endl;
    std::cout << "nb de cases dans fermé : " << agent3.getnbcaseferme() << std::endl;
    std::cout << "nb d'etats explores (ouvert + fermé) : " << agent3.getnbcaseouvert() + agent3.getnbcaseferme() << std::endl;

    return 0;
}
