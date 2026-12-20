#include <cstdlib> //rand et system("clear")
#include <unistd.h> //usleep
#include "agent.h"

Agent::Agent() {
    x = 0;
    y = 0;
}

Agent::Agent(Maze& maze, int a, int b) {
    x = a;
    y = b;
    maze.dessinerAgent(x, y);
}

//l'agent part de l'entrée et se dessine tout de suite sur la carte
Agent::Agent(Maze& maze) {
    //convertis l'entrée (indice du tableau) en coordonnée (x,y)
    x = maze.getEntree() % maze.getDimX(); 
    y = maze.getEntree() / maze.getDimX();
    maze.dessinerAgent(x, y); //pose l'agent sur l'entrée 
}

int Agent::getX() {
    return x;
}

int Agent::getY() {
    return y;
}




// regarde les 4 cases autour, range les directions libres dans le tableau et renvoie combien il y en a
int Agent::observer(Maze& maze, char directions[4]) {
    int nbdispo = 0; //nombre de direction libre

    if (maze.estLibre(x, y - 1)) { //(x,y-1) est la case au dessus de l'agent
        directions[nbdispo] = 'h';
        nbdispo++;
    }
    if (maze.estLibre(x, y + 1)) { //(x,y+1) est la case en dessous
        directions[nbdispo] = 'b';
        nbdispo++;
    }
    if (maze.estLibre(x - 1, y)) {//(x-1,y) est la case a gauche
        directions[nbdispo] = 'g';
        nbdispo++;
    }
    if (maze.estLibre(x + 1, y)) { //(x+1,y) est la case a droite
        directions[nbdispo] = 'd';
        nbdispo++;
    }

    return nbdispo;
}

// tire au hasard une des directions libres trouvées par observer
char Agent::choisir(char directions[4], int nbdispo) {
    return directions[rand() % nbdispo]; //rand() % nbdispo donne un nombre entre 0 et nbdispo-1
}

// change x ou y selon la direction, puis redessine l'agent sur la carte
void Agent::deplacer(Maze& maze, char direction) {
    if (direction == 'h') y--; //monter = ligne du dessus
    if (direction == 'b') y++;
    if (direction == 'g') x--;
    if (direction == 'd') x++;
    maze.dessinerAgent(x, y);
}



// boucle d'exploration : observer, choisir, se déplacer, jusqu'a la sortie
void Agent::explorationAleatoire(Maze& maze, bool animer) {
    nbpas = 0;
    nbcases = 1; //la case de départ compte

    int passages[21*12] = {0}; //liste chaque case du labyrinthe, 0 = jamais visitée, 1 = visitée une fois, 2 = visitée deux fois etc... Pour l'instant passage = [0,0,...,0]
    
    int dimX = maze.getDimX(); //largeur du labyrinthe, pour calculer l'indice y*dimX + x

    passages[y*dimX + x] = 1; //y*dimX + x : indice de la case de départ de l'agent dans le tableau. passage = [0,0,1,...,0]

    //tant que l'agent n'est pas sur la sortie
    while (maze.estSortie(x, y) == false) { //(x,y) = position de l'agent

        char directions[4];//tab des directions, contiendra (h,b,g,d)
        int nbdispo = observer(maze, directions); //rempli le tableau directions[] et renvoit cb y en as 
        char choix = choisir(directions, nbdispo); //choisi une direction au hasard
        deplacer(maze, choix); //déplace l'agent dans la direction choisie
        nbpas++;

        passages[y*dimX + x]++; //incrémente le nombre de passage sur la nouvelle case de l'agent.
        if (passages[y*dimX + x] == 1) { //premier passage = nouvelle case 
            nbcases++;
        }

        if (animer==true) { //animation : on redessine le labyrinthe à chaque pas
            system("clear"); //effacer l'écran 
            maze.afficherAscii();
            usleep(50000); //pause de 0,05 s
        }
    }

}

int Agent::getnbpas() { //recupere nbpas de explorer()
    return nbpas;
}

int Agent::getnbcases() { //recupere nbcases de explorer()
    return nbcases;
}





// parcours en profondeur d'abord
void Agent::explorationProfondeur(Maze& maze, bool animer) {

    int dimX = maze.getDimX(); //largeur du maze pr calculer l'indice y*dimX+x

    //au depart ouvert contient que la case de l'agent et fermé est vide
    ouvert[0] = y*dimX + x;
    nbcaseouvert = 1;
    nbcaseferme = 0;

    bool sortietrouve = false; //devient true qd on retire la sortie de ouvert


    while (sortietrouve == false ) {

        int caseactuelle = ouvert[nbcaseouvert -1]; //lis la case de ouvert qui est a la position nbcaseouvert, donc ce sera la derniere case ajoutée dans ouvert (-1 car l'index commence à 0) 
        nbcaseouvert--; //on la retire de la liste des cases à traiter



        //on pose l'agent sur caseactuelle        
        x = caseactuelle % dimX;
        y = caseactuelle / dimX;
        maze.dessinerAgent(x, y);

        if (animer == true) { //animation
            system("clear"); //effacer l'écran
            maze.afficherAscii();
            usleep(50000); //pause de 0.05s
        }

        //on teste si caseactuelle est la sortie
        if (maze.estSortie(x, y)) { 
            sortietrouve = true;
        } 
        
        //si c pas la sortie : 
        else {
            //la case actuelle va dans fermé
            ferme[nbcaseferme] = caseactuelle;
            nbcaseferme++;

            //rajt dans ouvert les voisins libres qui ne sont ni dans ouvert ni dans fermé
            //ordre fixe : haut bas gauche droite
            int haut = (y-1)* dimX+x;
            if (maze.estLibre(x, y - 1) && dansOuvert(haut) == false && dansFerme(haut) == false) {
                ouvert[nbcaseouvert] = haut;
                nbcaseouvert++;
            }
            int bas = (y + 1)*dimX+x;
            if (maze.estLibre(x, y+1) && dansOuvert(bas) == false && dansFerme(bas) == false) {
                ouvert[nbcaseouvert] = bas;
                nbcaseouvert++;
            }
            int gauche = y*dimX +(x-1);
            if (maze.estLibre(x-1, y) && dansOuvert(gauche) == false && dansFerme(gauche) == false) {
                ouvert[nbcaseouvert] = gauche;
                nbcaseouvert++;
            }
            int droite = y*dimX +(x+1);
            if (maze.estLibre(x+1, y) && dansOuvert(droite) == false && dansFerme(droite) == false) {
                ouvert[nbcaseouvert] = droite;
                nbcaseouvert++;
            }
        }
    }
}

//cherche la case dans ouvert, en comparant tt la liste case par case 
bool Agent::dansOuvert(int numcase) {

    for (int i = 0; i < nbcaseouvert; i++) {
        if (ouvert[i] == numcase) return true;
    }
    return false;
}

//pareil que dansOuvert
bool Agent::dansFerme(int numcase) {

    for (int i = 0; i < nbcaseferme; i++) {
        if (ferme[i] == numcase) return true;}
    return false;
}


int Agent::getnbcaseouvert() { //recupere nbcaseouvert de explorationProfondeur()
    return nbcaseouvert;
}

int Agent::getnbcaseferme() { //recupere nbcaseferme de explorationProfondeur()
    return nbcaseferme;
}