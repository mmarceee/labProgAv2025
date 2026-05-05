#include "spinning.h"
#include "DataTypes/dtSpinning.h"

#include <iostream>

//Constructores
Spinning::Spinning(int id, string nombre, Turno turno, int cantBicis) : Clase(id, nombre, turno) {
  this->cantBicis = cantBicis;
}

//Destructores
Spinning::~Spinning() {
  // cout << "Que en paz descance" << endl;
}

//Getters

int Spinning::getCantBicis() {
  return this->cantBicis;
}

//Setters

void Spinning::setcantBicis(int cantBicis) {
  this->cantBicis = cantBicis;
}
