//
// Created by davidf on 05/09/2025
//

#ifndef DISTANCIA_H
#define DISTANCIA_H

#include "Transport.h"

#include <string>
#include <vector>
#include <map>
#include <list>
#include <set>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

class Distancia {
    public:
    // constructor por defecto, inicializa un objeto Distancia vacío
        Distancia(){}
    // añade, al tipo de distancia, un nuevo trayecto a una persona dentro del tipo de transporte mitjaPrincipal
        void afegir(int id, int horaIn, int durada, const string &comarcaIn, const string &
                    comarcaFi, const string &mitjaPrincipal, int edat, const string &estudis);
    // guarda los trayectos únicos para una distancia
        void guardarTrajectesUnics(const set<string> & trajectes);
    // devuelve el total de transportes diferentes para el tipo de distancia
        int nombreTransports() const;
    // devuelve los trayectos únicos de una distancia
        set<string> obtTrajectesUnics() const;
    // devuelve el total de personas que usan cada tipo de transporte para el tipo de distancia, ordenado acendiente
        vector<pair<string, int>> nombrePersonesPerTransport() const;
    // devuelve el tipo de transporte más rápido y su tiempo promedio del tipo de distancia
        pair<string,double> mesRapid() const;
    // devuelve el tipo de trayecto y la duración para el trayecto más largo en tiempo de un tipo de distancia
        pair<string, double> trajecteMesLlarg() const;
    // devuelve los tipos de trayecto de una distancia
        set<string> obtTrajectes() const;
    // devuelve el transporte más rápido para un trayecto y su tiempo promedio
        pair<string, double> transportMesRapid(string comarcaIn, string comarcaFi) const;

    private:
    // contiene un map de trayectos para cada tipo de transporte
    map<string, map<string, Trajecte>> _map_transports; // key: mitjaPrincipal
    set<string> _trajectesUnics; // guarda los trayectos que son únicos para cada distancia
};


#endif // DISTANCIA_H
