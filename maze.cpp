#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <stdexcept>
#include "maze.h"

Maze::Maze() {
    dimX=21;
    dimY=12;
    entree=-1;
    sortie=-1;
    for (int i=0; i<dimX*dimY; i++){
        map[i]=0;
        asciiMap[i]=' ';
    }
}
   
Maze::Maze(std::string filename, int x, int y) {
    dimX = x;
    dimY = y;


    std::ifstream f(filename);
    for (int i=0; i < dimX * dimY; i++) {
        f >> map[i];
        if (map[i] == 2) {
            entree = i;}
        if (map[i] == 3) {
            sortie = i;}
    } f.close();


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
        
        if (i > 0 && i % dimX== 0){
            std::cout << std::endl;}
        
        std::cout << asciiMap[i] << ' '; }
    
        std::cout << std::endl;
}

void Maze::setAgent(int x, int y) {

    if (x >= dimX || y >= dimY){return;}

    // L'ancienne position 4 retrouve sa valeur normale.
    for (int i = 0; i < dimX * dimY; i++) {
        if (map[i] == 4) {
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

    // La nouvelle position est representee par 4 dans map et par A en ascii.
    int index = y * dimX + x;
    map[index] = 4;
    asciiMap[y * dimX + x] = 'A';
}

bool Maze::estLibre(int x, int y) {
    if (x < 0 || x >= dimX || y < 0 || y >= dimY) {
        return false;
    }
    int valeur = map[y * dimX + x];
    return valeur == 0 || valeur == 2 || valeur == 3 || valeur == 4;
}

bool Maze::estSortie(int x, int y) {
    if (x < 0 || x >= dimX || y < 0 || y >= dimY) {
        return false;
    }
    return y * dimX + x == sortie;
}

float Maze::distanceEuclidienne(int xAgent, int yAgent) {
    // Calcul des coordonnées de la sortie
    int xSortie = sortie % dimX;
    int ySortie = sortie / dimX;

    // Calcul de la distance euclidienne
    float dx = xSortie - xAgent;
    float dy = ySortie - yAgent;

    return std::sqrt(dx*dx+dy*dy);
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
    if (x < 0 || x >= dimX || y < 0 || y >= dimY) {
        return -1; //  Valeur d'erreur car les coordonnées sont hors limites
    } 
    else {
        return map[y * dimX + x]; // Retourne la valeur de la case correspondante
    }   
}

int Maze::getEntree() {
    return entree;
}

