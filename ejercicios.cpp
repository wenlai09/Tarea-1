#include "ejercicio.h"

using namespace std;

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