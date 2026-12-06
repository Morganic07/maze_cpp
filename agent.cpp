#include <cstdlib>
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
