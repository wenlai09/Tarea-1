#include "ejercicio.h"

using namespace std;

Ejercicio::Ejercicio(int cod, string nom, int inte, int t, string desc) {
    codigo = cod;
    nombre = nom;
    intensidad = inte;
    tiempo = t;
    descripcion = desc;
    ultimaSemanaUsado = -1;
}

void Ejercicio::mostrarinfo() {
    cout << "------------------------------------------" << endl;
    cout << "ID: " << codigo << " | " << nombre << endl;
    cout << "Intensidad Nivel: " << intensidad << " | Tiempo: " << tiempo << " min." << endl;
    cout << "Descripcion: " << descripcion << endl;
}

Cardio::Cardio(int cod, string nom, int inte, int t, string desc, string maq)
    : Ejercicio(cod, nom, inte, t, desc) {
    maquina = maq;

}

void Cardio::mostrarinfo() {
    Ejercicio::mostrarinfo();
    cout << "Tipo: Cardiovascular | Maquina requerida: " << maquina << endl;
}

Fuerza::Fuerza(int cod, string nom, int inte, int t, string desc, int s)
    : Ejercicio(cod, nom, inte, t, desc) {
    series = s;
}

void Fuerza::mostrarinfo() {
    Ejercicio::mostrarinfo();
    cout << "Tipo: Fuerza | Series recomendadas: " << series << endl;
}