#ifndef AGENT_H
#define AGENT_H

#include "maze.h"

class Agent {

  private :
    int x, y;
    int nbpas; //chaque déplacement compte, même les retours en arrière
    int nbcases; //cases différentes visitées, en comptant la case de départ

    //parcours en profondeur : une case est rangée par son indice y*dimX + x
    int ouvert[21*12]; //cases repérées mais pas encore traitées
    int nbcaseouvert; //nombre de cases dans ouvert
    int ferme[21*12]; //cases déjà traitées
    int nbcaseferme; //nombre de cases dans ferlé

  public :
    Agent();
    Agent(Maze& maze, int a, int b); //pose l'agent en (a,b)
    Agent(Maze& maze); //pose l'agent sur l'entrée du maze

    int getX();
    int getY();

    int observer(Maze& maze, char directions[4]); //regarde les 4 cases autour, range les directions libres dans le tableau "directions" et renvoi combien y en a
    char choisir(char directions[4], int nbdispo); //tire une direction au hasard
    void deplacer(Maze& maze, char direction); //avance d'une case dans la direction
    void explorationAleatoire(Maze& maze, bool animer); //avance au hasard jusqu'a la sortie, animer = true pour voir l'animation

    int getnbpas();//renvoi le nombre de pas effectués
    int getnbcases();//renvoi le nombre de cases differentes visitées

    
    void explorationProfondeur(Maze& maze, bool animer); //parcours en profondeur
    bool dansOuvert(int numcase); //true si la case est dans ouvert
    bool dansFerme(int numcase); //true si la case est dans fermé

    int getnbcaseouvert(); //get nb de cases dans ouvert
    int getnbcaseferme(); //get nb cases dans fermé
};

#endif
