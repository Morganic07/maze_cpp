#ifndef AGENT_H
#define AGENT_H

#include "maze.h"

class Agent {
private :
  int x; // position des colonnes de l'agent
  int y; // position des lignes de l'agent

public :
  Agent(); // constructeur par défaut
  Agent(int a, int b); // constructeur avec paramètres
  Agent(const Agent& other); // constructeur de copie

  void setX(int a); 
  void setY(int b);
  int getX();
  int getY();

};

#endif
