#ifndef SPINNING_H
#define SPINNING_H

#include <iostream>
#include <string>

#include "clase.h"
#include "DataTypes/dtSpinning.h"

using namespace std;

class Spinning : public Clase {
    private:
      int cantBicis;
    public:
      Spinning(int, string, Turno, int);
      ~Spinning();
      int getCantBicis();
      void setcantBicis(int);
};

#endif //SPINNING_H