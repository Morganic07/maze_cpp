#ifndef AGENT_H
#define AGENT_H

#include "maze.h"

class Agent {

  private :
    int x, y;
    int nbpas; //chaque déplacement compte, même les retours en arrière
    int nbcases; //cases différentes visitées, en comptant la case de départ

  public :
    Agent();
    Agent(Maze& maze, int a, int b); //pose l'agent en (a,b)
    Agent(Maze& maze); //pose l'agent sur l'entrée du maze

    int getX();
    int getY();

    int observer(Maze& maze, char directions[4]); //regarde les 4 cases autour, range les directions libres dans le tableau "directions" et renvoi combien y en a
    char choisir(char directions[4], int nbdispo); //tire une direction au hasard
    void deplacer(Maze& maze, char direction); //avance d'une case dans la direction
    void explorer(Maze& maze, bool animer); //avance au hasard jusqu'a la sortie, animer = true pour voir l'animation

    int getnbpas();//renvoi le nombre de pas effectués
    int getnbcases();//renvoi le nombre de cases differentes visitées
};

#endif
