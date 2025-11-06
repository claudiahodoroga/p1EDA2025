//
// Created by davidf on 05/09/2025
//

#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <string>
#include <iomanip>
#include <algorithm>
#include <map>
#include <list>
#include <set>

#include "Persona.h"
#include "Trajecte.h"

using namespace std;

class Transport {
    public:
    // constructor  por defecto
        Transport();
    // constructor de transporte con el nombre del tipo de transporte
        Transport(const string & mitjaPrincipal);
    // añade a map_transporte, en una persona, un trayecyo
        void afegir(int id, int ordre, const string &tipusTrajecte, int horaIn, int durada, const string &comarcaIn, const string &comarcaFi, int edat, const string &estudis);
    // devuelve el nombre del tipo de transporte
        string obtenirNom() const;
    // devuelve el número de personas que usan este modo de transporte
        int obtenirNombrePersones() const;
    // devuelve el tiempo promedio de los trayectos de este tipo de transporte; acepta comarcas de inicio y fin para filtrar
        double obtenirTempsPromig(string comarcaIn, string comarcaFi) const;
    // compara dos tipos de transporte y devuelve true si son iguales, false si no
       // bool operator==(const Transport& m) const;
    // devuelve el tiempo más largo y el tipo de los trayectos de ese transporte
        pair<string, double> obtenirMesLlarg() const;
    // devuelve los tipos de trayecto que hay de un transporte
        set<string> obtTrajectes() const;

private:
    string nom; // identificador del tipo de transporte,  mitjaPrincipal
    map<Trajecte, list<Persona>> map_trajectes; //para cada trayecto, una lista de personas que lo han hecho

};

#endif // TRANSPORT_H
