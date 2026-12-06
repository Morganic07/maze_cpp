#ifndef AGENT_H
#define AGENT_H

#include "maze.h"

class Agent {

  private :
    int x, y;

  public :
    Agent();
    Agent(Maze& maze, int a, int b); //pose l'agent en (a,b)
    Agent(Maze& maze); //pose l'agent sur l'entrée du maze

    int getX();
    int getY();

    //directions : 'h'=haut 'b'=bas 'g'=gauche 'd'=droite
    int observer(Maze& maze, char directions[4]);
    char choisir(char directions[4], int nbdispo); //tire une direction au hasard
    void deplacer(Maze& maze, char direction); //avance d'une case dans la direction
};

#endif
