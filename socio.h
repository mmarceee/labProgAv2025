
#ifndef SOCIO_H
#define SOCIO_H

#include <iostream>
#include <string>

#include "DataTypes/dtSocio.h"

using namespace std;

class Socio {
private:
    string CI;
    string nombre;
public:
    Socio(string CI ,string nombre);
    ~Socio();
    string getCi();
    string getNombre();
    void setCi(int);
    void setNombre(string nombre);
    DtSocio getDtSocio();
};

#endif //SOCIO_H
