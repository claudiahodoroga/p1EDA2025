//
// Created by claud on 06/10/2025.
//

#include "Distancia.h"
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
        resultat.push_back(make_pair(itTransports->first, nPersonesTransport)); // guardar nombre del transporte y total personas
        ++itTransports;
    }
    return resultat;
}

// devolver el tipo de transporte y el tiempo promedio del transporte más rápido de este tipo de distancia
pair<string,double> Distancia::mesRapid() const {
    map<double, string> tempsTransports;

    // si no hay transportes, devolver pair con valores por defecto
    if (_map_transports.empty()) {
        return {"--", 0.0};
    }

    map<string, Transport>::const_iterator it = _map_transports.begin();
    while (it != _map_transports.end()) {
        string tipus = it->first;
        double tempsPromig = it->second.obtenirTempsPromig("", "");
        tempsTransports[tempsPromig] = tipus; // si hay empates, solo se guarda uno de los elementos
        ++it;
    }

    // si no se añadió ningún trayecto válido
    if (tempsTransports.empty()) {
        return {"--", 0.0};
    }

    map<double, string>::const_iterator itMin = tempsTransports.begin(); // mapa guarda ordenado por key ascendiente, así que menor está al principio
    pair<string, double> resultat = {itMin->second, itMin->first};
    return resultat;
}

// es igual que mesRapid, pero busca el trayecto más lento
pair<string, double> Distancia::trajecteMesLlarg() const {
    map<double, string> tempsTransports;

    // si no hay transportes para esta distancia, devolver valores por defecto
    if (_map_transports.empty()) {
        return {"--", 0.0};
    }

    map<string, Transport>::const_iterator it = _map_transports.begin();
    while (it != _map_transports.end()) {
        // pedir el tiempo más largo de cada tipo de transporte
        pair<string, double> mesLlarg = it->second.obtenirMesLlarg();
        tempsTransports[mesLlarg.second] = mesLlarg.first; // si hay empates, solo se guarda uno de los elementos
        ++it;
    }

    // si no se añadió ningún trayecto válido
    if (tempsTransports.empty()) {
        return {"--", 0.0};
    }

    // devolver el más largo de todos
    map<double, string>::const_reverse_iterator itMax = tempsTransports.rbegin(); // map guarda ordenado por key ascendiente, así que mayor está al final
    pair<string, double> resultat = {itMax->second, itMax->first};
    return resultat;
}

set<string> Distancia::obtTrajectes() const {
    set<string> tipusTrajectes;
    map<string, Transport>::const_iterator itTransports = _map_transports.begin();
    while (itTransports!= _map_transports.end()) {
        set<string> trajectesTransport = itTransports->second.obtTrajectes(); // obtener tipos de trayecto del transporte
        tipusTrajectes.insert(trajectesTransport.begin(), trajectesTransport.end()); // inserir contenidos del nuevo set obtenido
        ++itTransports; // repetir con todos los tipos de transporte para una distancia
    }
    return tipusTrajectes;
}

pair<string, double> Distancia::transportMesRapid(string comarcaIn, string comarcaFi) const {
    map<double, string> tempsMesRapid;
    // si no hay transportes, devolver valores por defecto
    if (_map_transports.empty()) {
        return {"NO TROBAT", 0.0};
    }

    // buscar transporte más rápido para esta distancia
    map<string, Transport>::const_iterator it = _map_transports.begin();
    while (it != _map_transports.end()) {
        string tipus = it->first;
        double tempsPromig = it->second.obtenirTempsPromig(comarcaIn, comarcaFi); // obtener más rápido para un trayecto concreto
        tempsMesRapid[tempsPromig] = tipus;
        ++it;
    }

    // si no se añadió ningún transporte válido
    if (tempsMesRapid.empty()) {
        return {"NO TROBAT", 0.0};
    }

    // map guarda ordenado por key ascendiente; menor tiempo está al principio
    map<double, string>::const_iterator itMin = tempsMesRapid.begin();
    pair<string, double> resultat = {itMin->second, itMin->first};
    return resultat;
}
