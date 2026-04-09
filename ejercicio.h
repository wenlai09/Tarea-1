#include <iostream>
#include <string>

using namespace std;

// Clase base que define los atributos generales de cualquier ejercicio
class Ejercicio {
protected: // Permite que las clases hijas (Cardio/Fuerza) hereden y usen estas variables
    int codigo;
    string nombre;
    int intensidad;
    int tiempo;
    string descripcion;
    int ultimaSemanaUsado;

public: // Constructor inicializa un objeto ejercicio con sus valores basicos
    Ejercicio(int cod, string nom, int inte, int t, string desc)
        : codigo(cod), nombre(nom), intensidad(inte), tiempo(t), descripcion(desc), ultimaSemanaUsado(-1) {}
    // Destructor virtual Asegura que la memoria de las clases hijas se libere correctamente
    virtual ~Ejercicio() {}

    // Getters metodos para obtener la lectura de los valores de los atributos protegidos
    int getId() { return codigo; }
    int getIntensidad() { return intensidad; }
    int getTiempo() { return tiempo; }
    int getUltimaSemana() { return ultimaSemanaUsado; }

    // Setters metodo para poder modificar los valores de los atributos de forma segura
    void setNombre(string n) { nombre = n; }
    void setIntensidad(int i) { intensidad = i; }
    void setTiempo(int t) { tiempo = t; }
    void setDescripcion(string d) { descripcion = d; }
    void setUltimaSemana(int sem) { ultimaSemanaUsado = sem; }

    // permite el poliformismo para que cada clase hija muestre su informacion 
    virtual void mostrarinfo() {
        string nivelTexto;
        switch(intensidad) {
            case 1: nivelTexto = "Basico"; break;
            case 2: nivelTexto = "Intermedio"; break;
            case 3: nivelTexto = "Avanzado"; break;
            case 4: nivelTexto = "Alto rendimiento"; break;
            default: nivelTexto = "No definido";
        }
        cout << "\n[ID: " << codigo << "] " << nombre << endl;
        cout << "Nivel: " << nivelTexto << " | Tiempo: " << tiempo << " min" << endl;
        cout << "Desc: " << descripcion << endl;
    }
};

// herencia de Ejercicios Cardiovasculares hereda caracteristicas de ejercicios de cardio
class Cardio : public Ejercicio {
    string maquina;
public:
    Cardio(int cod, string nom, int inte, int t, string desc, string maq)
        : Ejercicio(cod, nom, inte, t, desc), maquina(maq) {}
    // sobreescribe el metodo del padre para incluir info especifica de cardio
    void mostrarinfo() override {
        Ejercicio::mostrarinfo();
        cout << "Tipo: Cardio | Maquina: " << maquina << endl;
    }
};

// Herencia de Ejercicios de Fuerza hereda caracteristicas de ejercicios de fuerza
class Fuerza : public Ejercicio {
    int series;
public: // constructor de fuerza llama al constructor del padre y añade las series
    Fuerza(int cod, string nom, int inte, int t, string desc, int s)
        : Ejercicio(cod, nom, inte, t, desc), series(s) {}
    // sobreescribe el metodo del padre para incluir info especifica de fuerza
    void mostrarinfo() override {
        Ejercicio::mostrarinfo();
        cout << "Tipo: Fuerza | Series: " << series << endl;
    }
};