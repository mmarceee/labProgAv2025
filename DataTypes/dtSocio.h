
#ifndef DTSOCIO_H
#define DTSOCIO_H

#include <iostream>
#include <string>

using namespace std;

class DtSocio {
  private:
    int CI;
    string nombre;
  public:
    DtSocio(int,string);
    ~DtSocio();
    int getCi();
    string getNombre();
  };

#endif //DTSOCIO_H
