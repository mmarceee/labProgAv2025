#include "dtSocio.h"

DtSocio::DtSocio(int Ci,string Nombre){
  this->CI = Ci;
  this->nombre = Nombre;
}

DtSocio::~DtSocio(){
  // cout << "fallecio epicamente" << endl;
}

int DtSocio::getCi(){
  return this->CI;
}

string DtSocio::getNombre(){
  return this->nombre;
}
