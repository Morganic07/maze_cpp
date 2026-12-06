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

// regarde les 4 cases autour, range les directions libres dans le tableau
// et renvoie combien il y en a
int Agent::observer(Maze& maze, int directions[4]) {
    int count = 0;

    if (maze.estLibre(x, y - 1)) {
        directions[count] = 0;
        count++;
    }
    if (maze.estLibre(x, y + 1)) {
        directions[count] = 1;
        count++;
    }
    if (maze.estLibre(x - 1, y)) {
        directions[count] = 2;
        count++;
    }
    if (maze.estLibre(x + 1, y)) {
        directions[count] = 3;
        count++;
    }

    return count;
}
