#ifndef INSCRIPCION_H
#define INSCRIPCION_H

#include "DataTypes/fecha.h"
#include "socio.h"
#include "clase.h"

class Inscripcion {
  private:
    Fecha fecha;
    Socio * socio;
    Clase * clase;
  public:
    Inscripcion(int dia, int mes, int anio, Socio *socio, Clase *clase);
    ~Inscripcion();
    void setFecha(int dia, int mes, int anio);
    Socio getSocio();
    Clase getClase();
    void mostrar();
    Fecha getFecha();
};

#endif //INSCRIPCION_H
