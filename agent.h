#ifndef AGENT_H
#define AGENT_H

class Agent {
  
  private :
    int x, y;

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
