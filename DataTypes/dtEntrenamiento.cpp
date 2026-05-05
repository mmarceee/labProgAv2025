#include "dtEntrenamiento.h"

//Constructores:
DtEntrenamiento::DtEntrenamiento(int id, string nombre, Turno turno, bool enRambla) : DtClase(id, nombre, turno) {
  this->enRambla = enRambla;
}

//Destructor
DtEntrenamiento::~DtEntrenamiento(){
  // cout << "Se elimino el entrenamiento" << endl;
}

//Getters
bool DtEntrenamiento::getEnRambla(){
  return this->enRambla;
}

ostream& operator<<(ostream& os, DtEntrenamiento* entrenamiento) {

  os << "Id: " << entrenamiento->getId() << endl;
  os << "Nombre: " << entrenamiento->getNombre() << endl;
  os << "Turno: " << entrenamiento->getTurno() << endl;
  os << "Entrenamiento en rambla: ";
  if(entrenamiento->getEnRambla()) {
    os << "Si" << endl;
  } else {
    os << "No" << endl;
  };
  return os;
}
