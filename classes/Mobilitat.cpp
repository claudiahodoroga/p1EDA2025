//
// Created by claud on 06/10/2025.
//

#include "Mobilitat.h"
#include "Distancia.h"



// constructor con 7 tipos de distancia, del 0 al 6
Mobilitat::Mobilitat() {
    _vec_distancies = vector<Distancia>(7);
}

// validar datos
bool validarDades(int id, int edat, string estudis, int horaIn, int durada, string comarcaIn, string comarcaFi, string mitjaPrincipal, int dist) {
    return (id > 0 && edat > 0 && !estudis.empty() &&
            horaIn >= 0 && durada > 0 && !comarcaIn.empty() && !comarcaFi.empty() &&
            !mitjaPrincipal.empty() && dist > 0);
}

int calcularDistancia(int distancia) {
    if (distancia < 500) return 1;
    else if (distancia < 2000) return 2;
    else if (distancia < 5000) return 3;
    else if (distancia < 10000) return 4;
    else if (distancia < 50000) return 5;
    else if (distancia < 100000) return 6;
    else return 7;
}

void Mobilitat::calcularTrajectesUnics() {
    set<string> trajectesAnteriors;

    for (int i = 0; i < _vec_distancies.size(); i++) {
        set<string> trajectesActuals = _vec_distancies[i].obtTrajectes();
        set<string> trajectesUnics;
        // para cada actual, buscar si existe en anteriores
        set<string>::const_iterator it = trajectesActuals.begin();
        while (it != trajectesActuals.end()) {
            if (trajectesActuals.find(*it) == trajectesActuals.end()) {
                trajectesUnics.insert(*it);
            }
            ++it;
        }
        // guardar resultado en la distancia actual
        _vec_distancies[i].guardarTrajectesUnics(trajectesUnics);

        // fusionar actuales con anteriores para la siguiente iteración
        trajectesAnteriors.insert(trajectesActuals.begin(), trajectesActuals.end());
    }
}


// Función para leer los datos de un archivo CSV introducido por el usuario, y cargarlos a las estructuras de datos
int Mobilitat::llegirDades(const string &path) {
    ifstream f;
    f.open(path);

    if (f.is_open()) {
        // si se pudo abrir el archivo, leer y procesar datos
        string linea;
        vector<string> campos;
        int nDades = 0;
        getline(f, linea); // saltar linea de cabecera

        while (getline(f, linea)) {
            campos.clear();
            campos = tokens(linea, ',', true);

            if (campos.size() >= 23) { // procesar lineas que tengan todos los 23 datos
                try {
                    // procesar los campos de interés
                    int id = stoi(campos[0]);
                    int edat = stoi(campos[20]);
                    string estudis = campos[22];
                    int horaIn = stoi(campos[4]) % 24;  // Normalizar hora a rango de 0-23
                    int durada = stoi(campos[6]);
                    string comarcaIn = campos[8];
                    string comarcaFi = campos[9];
                    string mitjaPrincipal = campos[14];
                    int distancia = stoi(campos[7]);

                    // comprobar que los datos son válidos antes de cargarlos
                    if (validarDades(id, edat, estudis, horaIn, durada, comarcaIn, comarcaFi, mitjaPrincipal, distancia)) {
                        // añadir a dist-1 en el vector de distancias (0-6)
                        _vec_distancies[distancia-1].afegir(id, horaIn, durada, comarcaIn, comarcaFi, mitjaPrincipal, edat, estudis);
                        nDades++;
                    }
                } catch (const exception& e) {
                    cerr << "Error procesando línea: " << e.what() << endl;
                    continue;
                }
            }
        }
        f.close();
        // Calcular los trajectes únicos una vez cargados todos los datos
        if (nDades > 0) {
            calcularTrajectesUnics();
        } else {
            cerr << "No se procesaron datos válidos." << endl;
        }
        return nDades;
    }
    else {
        cerr << "No se pudo abrir el archivo: " << path << endl;
        return -1;
    }
}

// para una distancia dada, devolver el total de tipos diferentes de transporte (mitjaPrincipal)
int Mobilitat::nombreTransports(int distancia) const {
    if (distancia > 0 && distancia <= 7) {
        return _vec_distancies[distancia-1].nombreTransports();
    }
    else return -1;
}

// para una distancia dada, devolver el total de personas que usan cada tipo de transporte
vector<pair<string, int>> Mobilitat::nombrePersonesPerTransport(int distancia) const {
    vector<pair<string, int>> resultat;
    if (distancia > 0 && distancia <= 7) {
        resultat = _vec_distancies[distancia-1].nombrePersonesPerTransport();
    }
    return resultat; // vacío si la distancia es incorrecta
}

// para cada distancia (1-7), devolver el modo de transporte más rápido (menor tiempo) y su tiempo promedio
vector<pair<string, double>> Mobilitat::mesRapid() const {
    vector<pair<string, double>> resultat(_vec_distancies.size());

    for (int i=0; i<_vec_distancies.size(); i++) {
        resultat.push_back(_vec_distancies[i].mesRapid());
    }
    return resultat;
}

pair<string, double> Mobilitat::trajecteMesLlarg() const {
   // obtener trayecto con mayor tiempo promedio de todas las distancias
    double mesLlarg = 0.0;
    string nomMesLlarg = "";
    for (int i=0; i<_vec_distancies.size(); i++) {
        pair<string, double> mesLlargDist = _vec_distancies[i].trajecteMesLlarg();
        if (mesLlargDist.second > mesLlarg) {
            mesLlarg = mesLlargDist.second;
            nomMesLlarg = mesLlargDist.first;
        }
    }
    return pair<string, double>(nomMesLlarg, mesLlarg);
}

// para cada trayecto, los trayectos que no aparecen en el anterior
vector<set<string>> Mobilitat::trajectesNous() const {
    vector<set<string>> resultat;
    // guardar los tipos de trayecto de distancia 1 como referencia
    set<string> trajectesAnt = _vec_distancies[0].obtTrajectes();
    resultat.push_back(trajectesAnt);

    // comparar los tipos de las siguientes distancias con los de distancia anterior y guardar si no aparecen
    for (int i=1; i<_vec_distancies.size(); i++) {
        // comparar los tipos de trayecto de la distancia actual con los de la anterior
        set<string> trajectesAct = _vec_distancies[i].obtTrajectes();
        set<string> trajectesNous;

        set<string>::const_iterator itAct = trajectesAct.begin();

        while (itAct!=trajectesAct.end()) {
            if (trajectesAnt.find(*itAct) == trajectesAnt.end()) { // no se ha encontrado la instancia en los trayectos anteriores
                trajectesNous.insert(*itAct); // guardar los tipos de trayecto nuevos
            }
            ++itAct;
        }
        // actualizar anterior
        resultat.push_back(trajectesNous);
        trajectesAnt = trajectesAct;
    }
    return resultat;
}

// para una distancia y comarcas, calcular el transporte más rápido y tiempo promedio
pair<string, double> Mobilitat::transportMesRapid(int km, string comarcaIn, string comarcaFi) const {
    // convertir distancia a posición de vec_distancias
    int dist = calcularDistancia(km);
    // pedir más rápido para trayecto específico
    return _vec_distancies[dist-1].transportMesRapid(comarcaIn, comarcaFi);
} // TODO: debuggear, no calcula bien

vector<double> Mobilitat::tempsHores(int km, string comarcaIn, string comarcaFi, string transport) const {
    vector<double> resultat;
    return resultat;
}

