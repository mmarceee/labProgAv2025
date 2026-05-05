#include <iostream>
#include "dtClase.h"
// Constructores:

DtClase::DtClase(int id, string nombre, Turno turno){
    this->id = id;
    this->nombre = nombre;
    this->turno = turno;
};

// Destructor:
DtClase::~DtClase(){
    //cout << "Se elimino la clase" << endl;
};

// Getters:
int DtClase::getId(){
    return this->id;
};

string DtClase::getNombre(){
    return this->nombre;
};


Turno DtClase::getTurno(){
    return this->turno;
};


