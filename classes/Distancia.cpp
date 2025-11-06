//
// Created by claud on 06/10/2025.
//

#include "Distancia.h"

#include <float.h>

#include "Transport.h"

void Distancia::afegir(int id, int horaIn, int durada, const string &comarcaIn, const string &comarcaFi, const string &mitjaPrincipal, int edat, const string &estudis) {
    string nomTrajecte = comarcaIn + " - " + comarcaFi;

    map<string, Trajecte> mapTrajectes = _map_transports[mitjaPrincipal]; // crea una entrada para el transporte si no existe, accede si existe
    // buscar trayecto en el transporte
    map<string, Trajecte>::iterator it = mapTrajectes.find(nomTrajecte);
    if (it == mapTrajectes.end()) {
        // si no existe, añadir nuevo
        Trajecte t(horaIn, durada, comarcaIn, comarcaFi, id, edat, estudis);
        mapTrajectes.emplace(nomTrajecte, t);
    }
    else {
        // actualizar trayecto existente
        it->second.afegirPersona(horaIn, durada, id, edat, estudis);
    }

}

void Distancia::guardarTrajectesUnics(const set<string> &trajectes) {
    _trajectesUnics = trajectes;
}

// devolver total de tipos de transporte para la distancia
int Distancia::nombreTransports() const {
    return static_cast<int>(_map_transports.size());
}

// devolver total de personas que usan cada tipo de transporte
vector<pair<string, int>> Distancia::nombrePersonesPerTransport() const {
    vector<pair<string, int>> resultat;
    // obtener total para cada trayecto de cada transporte
    map<string, map<string, Trajecte>>::const_iterator itTransports = _map_transports.begin();
    while (itTransports != _map_transports.end()) {
        int nPersonesTransport = 0;
        map<string, Trajecte>::const_iterator itTrajecte = itTransports->second.begin();
        while (itTrajecte != itTransports->second.end()) {
            // obtener total y sumar
            nPersonesTransport += itTrajecte->second.obtNumPersones();
            ++itTrajecte;
        }
        resultat.emplace_back(itTransports->first, nPersonesTransport); // guardar nombre del transporte y total personas
        ++itTransports;
    }
    return resultat;
}

// devolver el tipo de transporte y el tiempo promedio del transporte más rápido de este tipo de distancia
pair<string,double> Distancia::mesRapid() const {
    pair<string, double> resultat;

    // si no hay transportes, devolver pair con valores por defecto
    if (_map_transports.empty()) {
        return {"--", 0.0};
    }

    double millorTemps = DBL_MAX; // menor = más rápido
    string millorTransport;

    // recorrer todos los transportes
    map<string, map<string, Trajecte>>::const_iterator itTransports = _map_transports.begin();
    while (itTransports != _map_transports.end()) {
        double tempsTotal = 0.0;
        int nTrajectes = 0;
        // recorrer todos los trayectos de cada transporte
        map<string, Trajecte>::const_iterator itTrajecte = itTransports->second.begin();
        while (itTrajecte != itTransports->second.end()) {
            tempsTotal += itTrajecte->second.obtTempsMitja();
            nTrajectes++;
            ++itTrajecte;
        }
        if (nTrajectes>0){
            double tempsPromig = tempsTotal/nTrajectes;
            if (tempsPromig < millorTemps) {
                millorTemps = tempsPromig;
                millorTransport = itTransports->first;
            }
        }
        ++itTransports;
    }
    resultat.first = millorTransport;
    resultat.second = millorTemps;
    return resultat;
}

// es igual que mesRapid, pero busca la duración mayor
pair<string, double> Distancia::trajecteMesLlarg() const {
    pair<string, double> resultat;

    if (_map_transports.empty()) {
        return {"--", 0.0};
    }

    double mesLlarg = 0.0;
    string mesLlargTransport;

    // recorrer todos los transportes
    map<string, map<string, Trajecte>>::const_iterator itTransports = _map_transports.begin();
    while (itTransports != _map_transports.end()) {
        double tempsTotal = 0.0;
        int nTrajectes = 0;
        // recorrer todos los trayectos de cada transporte
        map<string, Trajecte>::const_iterator itTrajecte = itTransports->second.begin();
        while (itTrajecte != itTransports->second.end()) {
            tempsTotal += itTrajecte->second.obtTempsMitja();
            nTrajectes++;
            ++itTrajecte;
        }
        if (nTrajectes>0){
            double tempsPromig = tempsTotal/nTrajectes;
            if (tempsPromig > mesLlarg) {
                mesLlarg = tempsPromig;
                mesLlargTransport = itTransports->first;
            }
        }
        ++itTransports;
    }
    resultat.first = mesLlargTransport;
    resultat.second = mesLlarg;
    return resultat;;
}

set<string> Distancia::obtTrajectesUnics() const {
    return _trajectesUnics;
}

set<string> Distancia::obtTrajectes() const {
    set<string> trajectes;
    map<string, map<string, Trajecte>>::const_iterator itTransports = _map_transports.begin();
    while (itTransports!= _map_transports.end()) {
        map<string, Trajecte>::const_iterator itTrajecte = itTransports->second.begin();
        while (itTrajecte != itTransports->second.end()) {
            trajectes.insert(itTrajecte->first);
            ++itTrajecte;
        }
        ++itTransports;
    }
    return trajectes;
}
