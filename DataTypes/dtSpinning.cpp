#include "dtSpinning.h"

class dtClase;

//Constructores:
DtSpinning::DtSpinning(int id, string nombre, Turno turno, int cantBicis) : DtClase(id, nombre, turno){
  this->cantBicis = cantBicis;
};

//Destructor
DtSpinning::~DtSpinning(){
  // cout << "Se eliminó la clase de spinning" << endl;
};

//Getters
int DtSpinning::getCantBicis(){
  return this->cantBicis;
};



ostream& operator<<(ostream& os, DtSpinning* spinning) {
  os << "Id: " << spinning->getId() << endl;
  os << "Nombre: " << spinning->getNombre() << endl;
  os << "Turno: " << spinning->getTurno() << endl;
  os << "Cantidad de Bicicletas: " << spinning->getCantBicis() << endl;
  return os;
}
