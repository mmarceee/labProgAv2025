#ifndef CLASE_H
#define CLASE_H

#include <iostream>
#include <string>

#include "DataTypes/dtClase.h"

using namespace std;

class Clase {
    private:
        int id;
        string nombre;
        Turno turno;
    public:
        Clase(int, string, Turno);
        virtual ~Clase();
        int getId();
        string getNombre();
        Turno getTurno();
        void setId(int);
        void setNombre(string);
        void setTurno(Turno);
        int cupo();


};

#endif //CLASE_H
