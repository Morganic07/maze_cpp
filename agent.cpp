#include <iostream>
#include "agent.h"

Agent::Agent() {
    x= 0;
    y= 0;
}

Agent::Agent(int a, int b) {
    x= a;
    y= b;
}

Agent::Agent(const Agent& autreAgent) {
    x= autreAgent.x;
    y= autreAgent.y;
}

void Agent::setX(int a) {
    x= a;
}

void Agent::setY(int b) {
    y= b;
}

int Agent::getX() {
    return x;
}

int Agent::getY() {
    return y;
}
