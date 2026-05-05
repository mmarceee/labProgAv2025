#include <iostream>
#include <string>
#include <cstring>
#include <stdexcept>
#include <cctype>
#include <limits>

#include "DataTypes/fecha.h"
#include "DataTypes/dtSocio.h"
#include "inscripcion.h"
#include "spinning.h"
#include "entrenamiento.h"


#define MAX_SOCIO 12
#define MAX_CLASES 5

using namespace std;

struct inscripciones {
    Inscripcion * inscriptos = nullptr;
    inscripciones * sig = nullptr;
    inscripciones * ant = nullptr;
};
typedef inscripciones * inscripcionPtr;

inscripcionPtr inscripcion = new inscripciones();

auto clases = new Clase*[MAX_CLASES];
auto socios = new Socio*[MAX_SOCIO];
int cantClases = 0;
int cantidadSocios = 0;

bool esCedula(const string& ci);
bool esNombre(const string& nombre);
bool existeClase(const string& idClase);
bool existeSocio(const string& ci);
void agregarSocio(const string& ci,const string& nombre);
bool existeClase(const int& idClase);
void agregarClase(DtClase* clase);
void agregarInscripcion(string ciSocio, int idClase, Fecha fecha);
void borrarInscripcion(string ciSocio, int idClase);
DtSocio ** obtenerInfoSociosPorClase (const int & idClase,const int & cantidadSocios);
DtClase* obtenerClase(int idClase);
string menu();
bool soloNumeros(string arr);
void allFunctions(string opcion);
void precargarDatos();

int main() {

    //precargarDatos(); //->HAY SOCIOS EN LA PREGARGA SIN ASIGNAR A CLASES
    string opcion = "1";

    while (opcion != "0") {
        opcion = menu();
    }
}

bool esCedula(const string& ci) {
    if (ci.length() < 6 || ci.length() > 8) {
        return false;
    }

    for(char aux : ci) {
        if(!isdigit(aux)) {
            return false;
        }
    }

    return true;
}

bool esNombre(const string& nombre){
    if(nombre.empty() || nombre == "\000" || nombre == "\n" || nombre == " ") {
        return false;
    }
    char aux[nombre.length() + 1];
    strcpy(aux, nombre.c_str());
    for (int i = 0; i < nombre.length(); i++) {
        if (!isalpha(aux[i])) {
            if(aux[i] == ' ') {
                if(!isalpha(aux[i + 1])) {
                    return false;
                }
            } else {
                return false;
            }
        }
    }
    return true;
}

bool existeSocio(const string& ci) {
    for (int i = 0; i < cantidadSocios; i++) {
        if (socios[i]->getCi() == ci){
            return true;
        }
    }
    return false;
}

void agregarSocio(const string& ci, const string& nombre) {
    try {
        if (!esCedula(ci))
            throw invalid_argument("La cedula no es valida");

        if (!esNombre(nombre))
            throw invalid_argument("El nombre no es valido");

        if (existeSocio(ci))
            throw invalid_argument("Ya existe un socio con esa cedula");

        if(cantidadSocios >= MAX_SOCIO)
            throw invalid_argument("Se ha alcanzado el limite maximo de socios registrados");
        else
            socios[cantidadSocios++] = new Socio(ci, nombre);

    } catch (invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

bool existeClase(const int& idClase){
    for (int i = 0; i < cantClases; i++) {
        if (clases[i] != nullptr && clases[i]->getId() == idClase) {
            return true;
        }
    }
    return false;
}

void agregarClase(DtClase* clase) {
  try {
    if(clase->getId() <= 0)
        throw invalid_argument("El id de la clase no es valido");

    if(clase->getNombre().empty() || soloNumeros(clase->getNombre()))
        throw invalid_argument("El nombre de la clase no es valido");

    if(clase->getTurno() != Manana && clase->getTurno() != Tarde && clase->getTurno() != Noche)
      throw invalid_argument("El turno de la clase no es valido");

    if(existeClase(clase->getId()))
        throw invalid_argument("Ya existe una clase con ese ID");

    if(cantClases >= MAX_CLASES)
        throw invalid_argument("Se ha alcanzado el limite maximo de clases registradas");

    DtEntrenamiento* ent = dynamic_cast<DtEntrenamiento*>(clase);
    DtSpinning* spin = dynamic_cast<DtSpinning*>(clase);

    if(ent != nullptr) {
        clases[cantClases++] = new Entrenamiento(ent->getId(), ent->getNombre(), ent->getTurno(), ent->getEnRambla());
    } else {
        if(spin != nullptr) {
            clases[cantClases++] = new Spinning(spin->getId(), spin->getNombre(), spin->getTurno(), spin->getCantBicis());
        } else {
            throw invalid_argument("Tipo de clase no valido");
        }
    }

  } catch(const invalid_argument& e) {
    cout << "Error: " << e.what() << endl;
  }
}

void agregarInscripcion(string ciSocio, int idClase, Fecha fecha) {
    try {
        if (!existeSocio(ciSocio))
            throw invalid_argument("El socio no existe");

        if (idClase <= 0)
            throw invalid_argument("El id de la clase no es valido"); 

        int j = 0;
        for (j; j <= cantidadSocios; j++) {
            if (socios[j]->getCi() == ciSocio)
                break;
        }
        for (int i = 0; i < cantClases; i++) {
            if (clases[i]->getId() == idClase) {
                if (inscripcion->inscriptos == nullptr) {
                    inscripcion->inscriptos = new Inscripcion(fecha.getDia(), fecha.getMes(), fecha.getAnio(), socios[j], clases[i]);
                    inscripcion->sig = nullptr;
                    inscripcion->ant = nullptr;
                } else {
                    auto newInscripcion = new inscripciones();
                    newInscripcion->inscriptos = new Inscripcion(fecha.getDia(), fecha.getMes(), fecha.getAnio(), socios[j], clases[i]);
                    newInscripcion->sig = inscripcion;
                    inscripcion->ant = newInscripcion;
                    inscripcion = newInscripcion;
            }
                return;
            }
        }
        throw invalid_argument("La clase no existe");
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

void borrarInscripcion(string ciSocio, int idClase) {
    try {
        if (!existeSocio(ciSocio))
            throw invalid_argument("El socio no existe");

        if (idClase <= 0)
            throw invalid_argument("El id de la clase no es valido");

        inscripciones* aux = inscripcion;

        while (aux != nullptr) {
            if (aux->inscriptos != nullptr && aux->inscriptos->getSocio().getCi() == ciSocio && aux->inscriptos->getClase().getId() == idClase ) {
                if(aux == inscripcion) {
                    inscripcion = aux->sig;
                    if (inscripcion != nullptr) {
                        inscripcion->ant = nullptr;
                    }
                } else if (aux->sig == nullptr) {
                    aux->ant->sig = nullptr;
                } else {
                    aux->ant->sig = aux->sig;
                    aux->sig->ant = aux->ant;
                }
                delete aux->inscriptos;
                delete aux;
                cout << "Inscripcion borrada con exito" << endl;
                return;
            }
            aux = aux->sig;
        }

    }catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

DtSocio ** obtenerInfoSociosPorClase (const int & idClase,const int & cantSocios) {
    try {
        if (!existeClase(idClase))
            throw invalid_argument("El id de la clase no es valido");
        
        if (cantSocios <= 0)
            throw invalid_argument("La cantidad de socios no es valida");

        inscripcionPtr aux = inscripcion;
        DtSocio ** sociosClase = new DtSocio*[cantSocios];

        sociosClase[0] = nullptr;

        int haySocios = 0;

        while(aux != nullptr) {
            if (aux->inscriptos != nullptr && aux->inscriptos->getClase().getId() == idClase && haySocios <= cantSocios) {
                sociosClase[haySocios] = new DtSocio(stoi(aux->inscriptos->getSocio().getCi()), aux->inscriptos->getSocio().getNombre());
                if(haySocios < cantSocios) {
                    sociosClase[haySocios + 1] = nullptr;
                } else{
                    throw invalid_argument("Se ha alcanzado el limite maximo de socios");
                }
                haySocios++;
            }
            aux = aux->sig;
        }
        
        return sociosClase;

    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
    }
}

DtClase* obtenerClase(int idClase) {
    try {
        if (idClase <= 0)
            throw invalid_argument("El id de la clase no es valido");

        for (int i = 0; i < cantClases; i++) {
            if (clases[i] != nullptr && clases[i]->getId() == idClase) {
                Entrenamiento* ent = dynamic_cast<Entrenamiento*>(clases[i]);
                Spinning* spin = dynamic_cast<Spinning*>(clases[i]);
                if (ent != nullptr) {
                    return new DtEntrenamiento(clases[i]->getId(), clases[i]->getNombre(), clases[i]->getTurno(), ent->getEnRambla());
                } else if (spin != nullptr) {
                    return new DtSpinning(clases[i]->getId(), clases[i]->getNombre(), clases[i]->getTurno(), spin->getCantBicis());
                }
            }
        }
        throw invalid_argument("No se encontro la clase");
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << endl;
        return nullptr;
    }
}


string menu() {

    string opcion;

    cout << endl;
    cout << " /$$      /$$                              " << endl;
    cout << "| $$$    /$$$                              " << endl;
    cout << "| $$$$  /$$$$  /$$$$$$  /$$$$$$$  /$$   /$$" << endl;
    cout << "| $$ $$/$$ $$ /$$__  $$| $$__  $$| $$  | $$" << endl;
    cout << "| $$  $$$| $$| $$$$$$$$| $$  \\ $$| $$  | $$" << endl;
    cout << "| $$\\  $ | $$| $$_____/| $$  | $$| $$  | $$" << endl;
    cout << "| $$ \\/  | $$|  $$$$$$$| $$  | $$|  $$$$$$/" << endl;
    cout << "|__/     |__/ \\_______/|__/  |__/ \\______/ " << endl
         << endl;

    cout << "============================================" << endl;
    cout << "=                OPCIONES                  =" << endl;
    cout << "============================================" << endl << endl;

    cout << "----------------------------------------------" << endl;
    cout << "| 1. Agregar Socio                           |" << endl; //OK
    cout << "| 2. Agregar Clase                           |" << endl; //OK
    cout << "| 3. Agregar Inscripcion                     |" << endl; //OK
    cout << "| 4. Borrar Inscripcion                      |" << endl; //OK
    cout << "| 5. Obtener Informacion de Socios por Clase |" << endl; //OK
    cout << "| 6. Obtener Informacion de Clase            |" << endl; //OK
    cout << "| 0. Salir                                   |" << endl;
    cout << "----------------------------------------------" << endl;
    cout << "Ingrese una opcion: ";
    try{
        cin >> opcion;
    
        if (opcion == "0")
            return opcion;
    
        allFunctions(opcion);

    }
    catch(const exception& e)
    {
        cout << "Error: " << e.what() << '\n';
    }
    

    return opcion;
}

bool soloNumeros(string arr){
    int i = 0;
    for(; i < arr.length(); i++){
        if (!isdigit(arr[i])) {
            return false;
        }
    }
    return true;
}

void allFunctions(string opcion) {
        if (opcion == "1") {
            string ci;
            string nombre;
            cout << "Ingrese la cedula del socio: ";
            cin >> ci;
            // cout << ci << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ingrese el nombre del socio: ";
            getline(cin, nombre);
            agregarSocio(ci, nombre);

        } else if (opcion == "2") {
            string id;
            string nombre;
            string t;
            cout << "Ingrese el ID de la clase: ";
            cin >> id;
            if(!soloNumeros(id))
                throw invalid_argument("ID no valido");
            cout << "Ingrese el nombre de la clase: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, nombre);
            cout << "Ingrese el turno (0: Manana, 1: Tarde, 2: Noche): ";
            getline(cin, t);
            Turno turno;
            if (t == "0") {
                turno = Manana;
            } else if (t == "1") {
                turno = Tarde;
            } else if (t == "2") {
                turno = Noche;
            } else {
                throw invalid_argument("Turno no valido");
            }

            cout << "Es Spinning (1) o Entrenamiento (2): ";
            string tipoClase;
            cin >> tipoClase;
            
            DtClase *clase;

            if(tipoClase == "1") {
                string cantBicicletas;
                cout << "Ingrese la cantidad de bicicletas: ";
                cin >> cantBicicletas;
                if(!soloNumeros(cantBicicletas))
                    throw invalid_argument("Cantidad de bicicletas no valida");
                clase = new DtSpinning(stoi(id), nombre, turno, stoi(cantBicicletas));
                agregarClase(clase);
                delete clase;

            } else if(tipoClase == "2") {
                string enRambla;
                cout << "Es en rambla (1) o no (0): ";
                cin >> enRambla;
                if(!soloNumeros(enRambla))
                    throw invalid_argument("Valor no valido");
                if(enRambla == "1") {
                    clase = new DtEntrenamiento(stoi(id), nombre, turno, true);
                    agregarClase(clase);
                    delete clase;
                } else if(enRambla == "0") {
                    clase = new DtEntrenamiento(stoi(id), nombre, turno, false);
                    agregarClase(clase);
                    delete clase;
                } else {
                    throw invalid_argument("Valor no valido");
                }
            } else {
                throw invalid_argument("Tipo de clase no valido");
            }

        } else if (opcion == "3") {
            string ciSocio, dia, mes, anio;
            bool validarFecha = false;
            string idClase;
            cout << "Ingrese la cedula del socio: ";
            cin >> ciSocio;
            if(!esCedula(ciSocio))
                throw invalid_argument("Cedula no valida");
            cout << "Ingrese el ID de la clase: ";
            cin >> idClase;
            if(!soloNumeros(idClase))
                throw invalid_argument("ID no valido");
            while (!validarFecha) {
                cout << "Ingrese el dia: ";
                cin >> dia;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ingrese el mes: ";
                cin >> mes;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ingrese el anio: ";
                cin >> anio;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (soloNumeros(dia) && soloNumeros(mes) && soloNumeros(anio)) {
                    validarFecha = true;
                } else {
                    throw invalid_argument("Fecha no valida");
                }
            } 
            Fecha fecha = Fecha(stoi(dia), stoi(mes), stoi(anio));

            agregarInscripcion(ciSocio, stoi(idClase), fecha);

        } else if (opcion == "4") {
            string ciSocioBorrar, idClaseBorrar;
            cout << "Ingrese la cedula del socio: ";
            cin >> ciSocioBorrar;

            if (!esCedula(ciSocioBorrar))
                throw invalid_argument("Cedula no valida");

            cout << "Ingrese el ID de la clase: ";
            cin >> idClaseBorrar;

            if (!soloNumeros(idClaseBorrar))
                throw invalid_argument("ID no valido");
            
            borrarInscripcion(ciSocioBorrar, stoi(idClaseBorrar));
            
        } else if (opcion == "5") {
            string idClaseInfo;
            cout << "Ingrese el ID de la clase: ";
            cin >> idClaseInfo;
            if (!soloNumeros(idClaseInfo) || !existeClase(stoi(idClaseInfo))) {
                throw invalid_argument("ID no valido");
            }
            
            DtSocio ** sociosClase = obtenerInfoSociosPorClase(stoi(idClaseInfo), cantidadSocios);
            int i = 0;
            cout << endl;
            if (sociosClase[i] != nullptr) {
                while (sociosClase[i] != nullptr) {
                    cout << "CI: " << sociosClase[i]->getCi() << ", Nombre: " << sociosClase[i]->getNombre() << endl;
                    delete sociosClase[i];
                    i++;
                }
            } else
                cout << "No hay socios inscriptos en la clase" << endl;
            
        } else if (opcion == "6") {
            string idClaseInfo2;
                cout << "Ingrese el ID de la clase: ";
                cin >> idClaseInfo2;

            if (!soloNumeros(idClaseInfo2) || !existeClase(stoi(idClaseInfo2)))
                throw invalid_argument("ID no valido");

            DtClase* clase = obtenerClase(stoi(idClaseInfo2));
            if (dynamic_cast<DtEntrenamiento*>(clase)) {
                cout << dynamic_cast<DtEntrenamiento*>(clase) << endl;
            } else if((dynamic_cast<DtSpinning*>(clase))){
                cout << dynamic_cast<DtSpinning*>(clase) << endl;
            }
            else {
                cout << "No se encontro la clase" << endl;
            }
            
        } else {
            throw invalid_argument("Opcion no valida");
        }
}


void precargarDatos(){
    agregarSocio("12345678", "Juan Perez");
    agregarSocio("87654321", "Maria Gomez");
    agregarSocio("11111111", "Pedro Rodriguez");
    agregarSocio("22222222", "Ana Martinez");
    agregarSocio("33333333", "Ana Martinez");
    agregarSocio("44444444", "Luis Fernandez");
    agregarSocio("55555555", "Laura Sanchez");
    agregarSocio("66666666", "Carlos Ramirez");
    agregarSocio("77777777", "Sofia Torres");
    agregarSocio("88888888", "Javier Lopez");
    agregarSocio("99999999", "Lucia Gonzalez");
    agregarSocio("10101010", "Diego Morales");

}