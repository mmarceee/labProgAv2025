#include "inscripcion.h"

Inscripcion::Inscripcion(int dia, int mes, int anio, Socio *socio, Clase *clase){
    this->fecha = Fecha(dia, mes, anio);
    this->socio = socio;
    this->clase = clase;
}

Inscripcion::~Inscripcion() {
    // Destructor
    // Aquí podrías liberar recursos si es necesario
}

void Inscripcion::setFecha(int dia, int mes, int anio) {
    this->fecha = Fecha(dia, mes, anio);
}

void Inscripcion::mostrar() {
    std::cout << "Fecha de Inscripcion: " << fecha.getDia() << "/" << fecha.getMes() << "/" << fecha.getAnio() << std::endl;
    // Aquí podrías mostrar más información sobre el socio y la clase
}

Fecha Inscripcion::getFecha() {
    return this->fecha;
}

Socio Inscripcion::getSocio() {
    return *this->socio;
}

Clase Inscripcion::getClase() {
    return *this->clase;
}

