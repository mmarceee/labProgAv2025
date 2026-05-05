#include "socio.h"

Socio::Socio(string CI, string nombre) {
    this->CI = CI;
    this->nombre = nombre;
}
Socio::~Socio(){
    // cout << "Se elimino el socio" << endl;
}

string Socio::getCi() {
    return this->CI;
}

string Socio::getNombre() {
    return nombre;
}

void Socio::setCi(int ci) {
    this->CI = to_string(ci);
}

void Socio::setNombre(string Nombre) {
    this->nombre = Nombre;
}

DtSocio Socio::getDtSocio() {
    return DtSocio(stoi(CI), nombre);
}

