#include "clase.h"

#include <iostream>
#include <string>

using namespace std;

//constructores

Clase::Clase(int id, string nombre, Turno turno) {
    this->id = id;
    this->nombre = nombre;
    this->turno = turno;
}

//destructor
Clase::~Clase() {
    // cout << "Se eliminó la clase" << endl;
}

//setters

void Clase::setId(int ID) {
    this->id = ID;
}

void Clase::setNombre(string Nombre) {
    this->nombre = Nombre;
}

int Clase::getId() {
    return this->id;
}

string Clase::getNombre() {
    return this->nombre;
}

Turno Clase::getTurno() {
    return this->turno;
}

void Clase::setTurno(Turno Turno) {
    this->turno = Turno;
}

int Clase::cupo() {
    return 0;
}
