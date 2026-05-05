
#ifndef ENTRENAMIENTO_H
#define ENTRENAMIENTO_H

#include <iostream>
#include <string>

#include "DataTypes/dtEntrenamiento.h"
#include "clase.h"

using namespace std;

class Entrenamiento : public Clase {
private:
    bool enRambla;
public:
     Entrenamiento(int, string, Turno, bool);
    ~Entrenamiento();
    bool getEnRambla();
    void setEnRambla(bool);
};

#endif //ENTRENAMIENTO_H
