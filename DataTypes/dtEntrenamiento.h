#ifndef DTENTRENAMIENTO_H
#define DTENTRENAMIENTO_H

#include <iostream>
#include <string>
#include "dtClase.h"

using namespace std;

class DtEntrenamiento : public DtClase {
  private:
    bool enRambla;
  public:
    DtEntrenamiento(int, string, Turno, bool);
    ~DtEntrenamiento();
    bool getEnRambla();
    friend ostream& operator<<(ostream& os, DtEntrenamiento* entrenamiento);
};

#endif //DTENTRENAMIENTO_H

