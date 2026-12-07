#include <iostream> 
#include <fstream> //std::ifstream
#include <cmath> //std::sqrt, std::abs
#include "maze.h"

Maze::Maze() {
    dimX=21;
    dimY=12;
    entree=-1; //-1 = pas d'entrée car 0 à 251 sont des vraies cases 
    sortie=-1;
    for (int i=0; i<dimX*dimY; i++){ //pour chaque case, mettre 0 dans la liste map et en ascii afficher des espaces 
        map[i]=0;
        asciiMap[i]=' ';
    }
}
   
Maze::Maze(std::string filename, int x, int y) {
    dimX = x;
    dimY = y;


    std::ifstream f(filename);
    for (int i=0; i < dimX * dimY; i++) {
        f >> map[i]; //lit le cases (nombres) du fichier et le range dans la case i du tableau map 

        //si une de ces cases est 2 ou 3, alors entree/sortie est située case i
        if (map[i] == 2) {
            entree = i;}
        if (map[i] == 3) {
            sortie = i;}
    } f.close();


    //on convertis les valeurs de map en valeur ascii
    for (int i =0; i < dimX*dimY; i++) {
        if (map[i] == 0) {
            asciiMap[i] = ' ';
        } else if (map[i] == 1) {
            asciiMap[i] = '#';
        } else if (map[i] == 2) {
            asciiMap[i] = 'E';
        } else if (map[i] == 3) {
            asciiMap[i] = 'S';
        } else if (map[i] ==4){
            asciiMap[i] = 'A';
        }
    }
}

void Maze::afficherAscii(){
    for (int i = 0; i < dimX * dimY; i++) {    
        
        if (i > 0 && i % dimX== 0){ //si on arrive à la fin d'une ligne 
            std::cout << std::endl;}//on saute une ligne 
        
        std::cout << asciiMap[i] << ' '; }//print les cases du tableau ascii, avec des espaces pour l'esthétique
    
        std::cout << std::endl;//esthétique 
}

void Maze::dessinerAgent(int x, int y) { //sera appelée dans Agent pour mettre la carte à jour quand l'agent va bouger

    //position 4 retrouve sa valeur normale.
    for (int i = 0; i < dimX * dimY; i++) {
        if (map[i] == 4) { //si la case de l'agent était l'entrée/sortie/0, on me à jour map et asciiMap 
            if (i == entree) {
                map[i] = 2; 
                asciiMap[i] = 'E';
            } else if (i == sortie) {
                map[i] = 3;
                asciiMap[i] = 'S';
            } else {
                map[i] = 0;
                asciiMap[i] = ' ';
            }
        }
    }

    int index = y*dimX + x; //formule pr convertir la position (x,y) de l'agent en index dans un tab 1 dimension
    map[index] = 4 ; //nouvelle position = 4 dans map 
    asciiMap[y * dimX + x] = 'A'; //et A dans asciiMap
}

bool Maze::estLibre(int x, int y) {
    if (x < 0 || x >= dimX || y < 0 || y >= dimY) { //toutes les cases en dehors du plan
        return false;
    }
    int valeur = map[y * dimX + x];
    return valeur == 0 || valeur == 2 || valeur == 3 ; //si valeur est une case vide, une entrée ou une sortie alors ca renvoit true  
}

bool Maze::estSortie(int x, int y) {
    return y * dimX + x == sortie; //si la case est une sortie renvoit True
}

float Maze::distanceEuclidienne(int xAgent, int yAgent) {
    //sortie est un indice dans le tableau 1D, donc on doit le convertir en coordonnées (x,y)
    int xSortie = sortie % dimX; //sortie vaut y*dimX+x , donc on utilise ces formules pr retrouver x et y 
    int ySortie = sortie / dimX;

    //calcul de la distance euclidienne
    float a = xSortie - xAgent;
    float b = ySortie - yAgent;
    return std::sqrt(a*a+b*b);
}

int Maze::distanceManhattan(int xAgent, int yAgent) {

    int xSortie = sortie % dimX;
    int ySortie = sortie / dimX;

    int dx = std::abs(xSortie - xAgent);
    int dy = std::abs(ySortie - yAgent);

    return dx+dy;
}

int Maze::getDimX() {
    return dimX;
}

int Maze::getDimY() {
    return dimY;
}

int Maze::getCase(int x, int y) {
    return map[y * dimX + x];
}

int Maze::getEntree() {
    return entree;
}

