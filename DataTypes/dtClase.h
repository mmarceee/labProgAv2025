#ifndef DTCLASE_H
#define DTCLASE_H

enum Turno{ Manana, Tarde, Noche };

#include <iostream>
#include <string>

using namespace std;

    class DtClase {
        private:
            int id;
            string nombre;
            Turno turno;
        public:
            DtClase(int, string, Turno);
            virtual ~DtClase();
            int getId();
            string getNombre();
            Turno getTurno();

    };

#endif //DTCLASE_H
