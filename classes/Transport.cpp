//
// Created by claud on 06/10/2025.
//
#include "Transport.h"

Transport::Transport() : nom(""){}

// constructor con el nombre para crear objeto Transport al llamar afegit desde Distancia
Transport::Transport(const string & mitjaPrincipal) : nom(mitjaPrincipal){};

// añadir a una persona un trayecto. se asume que los datos ya han sido validados
void Transport::afegir(int id, int ordre, const string &tipusTrajecte, int horaIn, int durada, const string &comarcaIn, const string &comarcaFi, int edat, const string &estudis) {
    // crear objeto Persona para guardar en el map como key
    Persona p = Persona(id, edat, estudis);
    // crear objeto Trajecte para guardar en la lista de Persona
    Trajecte t = Trajecte(ordre, tipusTrajecte, horaIn, durada, comarcaIn, comarcaFi);
    // buscar persona en el mapa
    map<Persona, list<Trajecte>>:: const_iterator itPersona = map_persones.find(p);
    if (itPersona == map_persones.end()) {
        // si la persona no existe, inserir nueva con lista vacía
        map_persones[p] = list<Trajecte>();
    }
    // añadir el trayecto nuevo a la lista; si existe la persona, se actualiza la lista. si no, se añade a la lista vacía
    // todo: inserir ordenadamente segun ordre ?
    map_persones[p].push_back(t);
}

string Transport::obtenirNom() const {
    return nom;
}

int Transport::obtenirNombrePersones() const {
    // como se guarda en un map, el nº de personas es el tamaño del map de un transporte en una distancia
    return static_cast<int>(map_persones.size());
}

// tiempo promedio de los trayectos del transporte
double Transport::obtenirTempsPromig(string comarcaIn, string comarcaFi) const {
    // calcular con la durada de los trayectos de cada persona
    auto itPersona = map_persones.begin();
    double tempsTotal = 0.0;
    int nTrajectes = 0;
    // para cada persona en el mapa
    while (itPersona!=map_persones.end()) {
        // calcular el tiempo promedio de los trayectos de cada persona
        auto itTrajecte = itPersona->second.begin(); // recorrer lista de trayectos
        bool sumar = true;
        while (itTrajecte!=itPersona->second.end()) {
            // comprobar comarcas si hace falta
            if (!comarcaIn.empty() && !comarcaFi.empty()) {
                string nomTrajecte = itTrajecte->obtNomTrajecte();
                if((comarcaIn + " - " + comarcaFi) != nomTrajecte) {
                    sumar = false; // solo sumar si coinciden los trayectos
                }
            }
            if (sumar) {
                tempsTotal += itTrajecte->obtDuradaTrajecte();
                nTrajectes++;
            }
            ++itTrajecte;
        }
        ++itPersona;
    }
    if (nTrajectes != 0) {
        return tempsTotal / static_cast<double>(nTrajectes); // promedio de tiempo por trayecto
    }
    else return 0.0; // evitar divisiones por 0
}

// trayecto de mayor duración del transporte
pair<string, double> Transport::obtenirMesLlarg() const {
    // calcular el trayecto más largo de cada persona
    map<Persona, list<Trajecte>>:: const_iterator itPersona = map_persones.begin();
    double mesLlarg = 0.0;
    string nomMesLlarg = "";
    while (itPersona!=map_persones.end()) {
        auto itTrajecte = itPersona->second.begin();
        while (itTrajecte!=itPersona->second.end()) {
            if (itTrajecte->obtDuradaTrajecte() > mesLlarg) {
                mesLlarg = itTrajecte->obtDuradaTrajecte();
                nomMesLlarg = itTrajecte->obtNomTrajecte();
            }
            ++itTrajecte;
        }
        ++itPersona;
    }

    return make_pair(nomMesLlarg, mesLlarg);
}

// guardar los nombres de los tipos de trayecto de un transporte
set<string> Transport::obtTrajectes() const {
    set<string> trajectes;
    map<Persona, list<Trajecte>>::const_iterator itPersona = map_persones.begin();
    while (itPersona!=map_persones.end()) {
        list<Trajecte>::const_iterator itTrajecte = itPersona->second.begin();
        while (itTrajecte!=itPersona->second.end()) {
            string nomTrajecte = itTrajecte->obtNomTrajecte();
            trajectes.insert(nomTrajecte);
            ++itTrajecte;
        }
        ++itPersona;
    }
    return trajectes;
}

// hace falta ? por ahora no lo uso
// bool Transport::operator==(const Transport &m) const {
//
// }

