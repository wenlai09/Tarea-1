#include <iostream>
#include <vector>
#include <string>
#include "ejercicio.h"

using namespace std;

// funcion que carga los ejercicio base al iniciar el programa
void cargarDatosIniciales(vector<Ejercicio*>& lista) {
    // Ejercicios de Fuerza
    // Argumentos: ID, Nombre, intensidad, Tiempo, Descripcion, Series
    lista.push_back(new Fuerza(101, "Press de Banca", 3, 45, "Ejercicio de pecho con barra", 4));
    lista.push_back(new Fuerza(102, "Sentadillas", 4, 50, "Sentadilla profunda con barra", 4));
    lista.push_back(new Fuerza(103, "Peso Muerto", 4, 40, "Levantamiento de peso muerto convencional", 3));

    // Ejercicios de Cardio
    // Argumentos: ID, Nombre, Intensidad, Tiempo, Descripcion, Maquina
    lista.push_back(new Cardio(201, "Trote en Cinta", 2, 30, "Trote ligero a ritmo constante", "Cinta de correr"));
    lista.push_back(new Cardio(202, "Bicicleta", 2, 45, "Ciclismo de intensidad moderada", "Bicicleta Estatica"));
    lista.push_back(new Cardio(203, "Saltar la cuerda", 3, 15, "Saltos continuos para coordinacion", "Cuerda"));
}

int main() {
    vector<Ejercicio*> dbEjercicio; // Vector que almacena punteros a la clase base
    cargarDatosIniciales(dbEjercicio);

    int opcion = -1;

    // Interfaz de usuario para gestionar tu rutina
    while (opcion != 0) {
        cout << "\n==========Gestor de Rutina==========" << endl;
        cout << "1. Crear un Ejercicio" << endl;
        cout << "2. Actualizar un Ejercicio" << endl;
        cout << "3. Eliminar un Ejercicio" << endl;
        cout << "4. Consultar la info de un ejercicio" << endl;
        cout << "5. Buscar por intensidad" << endl;
        cout << "6. Generar Rutina" << endl;
        cout << "0. Salir del Programa" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: { // Crea y agrega un nuevo objeto Cardio o Fuerza al vector
                int c, i, t, tipo, s; string n, d, m;
                cout << "Tipo (1.Cardio, 2.Fuerza): "; cin >> tipo;
                cout << "ID: "; cin >> c;
                cout << "Intensidad (1: Basico, 2: Intermedio, 3: Avanzado, 4: Alto rendimiento): "; cin >> i;
                cout << "Tiempo (min): "; cin >> t;
                cin.ignore();
                cout << "Nombre: "; getline(cin, n);
                cout << "Descripcion: "; getline(cin, d);

                if (tipo == 1) {
                    cout << "Maquina: "; getline(cin, m);
                    dbEjercicio.push_back(new Cardio(c, n, i, t, d, m));
                }   else {
                    cout << "Series: "; cin >> s;
                    dbEjercicio.push_back(new Fuerza(c, n, i, t, d, s));
                }
                cout << ">> Creado con exito." << endl;
                break;
            }

            case 2: { // Busca por ID y modifica los datos usando setters
                int idBusq;
                cout << "ID del ejercicio a modificar: "; cin >> idBusq;
                bool hallando = false;
                for (auto e : dbEjercicio) {
                    if (e->getId() == idBusq) {
                        string n, d; int i, t;
                        cin.ignore();
                        cout << "Nuevo Nombre: "; getline(cin, n);
                        cout << "Nueva Desc: "; getline(cin, d);
                        cout << "Nueva Intensidad (1-4): "; cin >> i;
                        cout << "Nuevo Tiempo (min): "; cin >> t;

                        // llamaremos a los setters del .h
                        e->setNombre(n);
                        e->setDescripcion(d);
                        e->setIntensidad(i);
                        e->setTiempo(t);
                        e->setUltimaSemana(-1);

                        cout << ">> Datos actualizados." << endl;
                        hallando = true; break;
                    }
                }
                if (!hallando) cout << ">> ID no encontrado." << endl;
                break;
            }

            case 3: { // Elimina  un ejercicio buscando por su ID
                int idBorrar;
                cout << "ID a eliminar: "; cin >> idBorrar;
                for (size_t i = 0; i < dbEjercicio.size(); i++) {
                    if (dbEjercicio[i]->getId() == idBorrar) {
                        delete dbEjercicio[i];
                        dbEjercicio.erase(dbEjercicio.begin() + i);
                        cout << ">> Eliminado." << endl;
                        break;
                    }
                }
                break;
            }

            case 4: {
                int idInfo;
                cout << "Ingrese ID: "; cin >> idInfo;
                for (auto e : dbEjercicio) {
                    if (e->getId() == idInfo) e->mostrarinfo();
                }
                break;
            }

            case 5: {
                int nvl;
                cout << "Nivel a buscar (1: Basico, 2: Intermedio, 3: Avanzado, 4: Alto rendimiento): "; cin >> nvl;
                for (auto e : dbEjercicio) {
                    if (e->getIntensidad() == nvl) e->mostrarinfo();
                }
                break;
            }

            case 6: { // Filtra ejercicios por nivel y verifica que no se repitan de la semana anterior
                int nvl, cant, sem, tTotal = 0, cont = 0;
                cout << "Intensidad de la rutina (1: Basico, 2: Intermedio, 3: Avanzado, 4: Alto rendimiento): "; cin >> nvl;
                cout << "Cantidad de ejercicios: "; cin >> cant;
                cout << "Semana actual (numero): "; cin >> sem;

                cout << "\n--- RUTINA GENERADA ---" << endl;
                for (auto e : dbEjercicio) {
                    if (e->getIntensidad() == nvl && e->getUltimaSemana() != sem -1) {
                        e->mostrarinfo();
                        tTotal += e->getTiempo();
                        e->setUltimaSemana(sem);
                        if (++cont == cant) break;
                    }
                }
                cout << ">> TIEMPO TOTAL ESTIMADO: " << tTotal << " min." << endl;
                break;
            }

            case 0:
                cout << "Saliendo del programa..." << endl;
                break;

            default:
                cout << "Opcion no valida, intente nuevamente." << endl;
        }
}
    for (auto e : dbEjercicio) delete e; // Limpia toda la memoria dinámica antes de salir
    return 0;
}

