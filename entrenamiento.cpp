#include "entrenamiento.h"

using namespace std;

Entrenamiento::Entrenamiento(int id, string nombre, Turno turno, bool enRambla) : Clase(id, nombre, turno) {
    this->enRambla = enRambla;

}

Entrenamiento::~Entrenamiento() {
    // cout << "Se elimino el entrenamiento" << endl;
}

bool Entrenamiento::getEnRambla() {
    return this->enRambla;
}

void Entrenamiento::setEnRambla(bool EnRambla) {
    this->enRambla = EnRambla;
}


