//
// Created by claud on 18/10/2025.
//

#include "Trajecte.h"

Trajecte::Trajecte(int horaIn, int durada, const string &comarcaIn, const string &comarcaFi, int id, int edat, const string &estudis)
    : _comarcaIn(comarcaIn), _comarcaFi(comarcaFi), _horesInici(), _tempsMitja(0.0){
    _horesInici[horaIn] = true;
    _persones.emplace(id, edat, estudis);
    _tempsMitja = durada;
}

void Trajecte::afegirPersona(int horaIn, int durada, int id, int edat, const string &estudis) {
    _horesInici[horaIn] = true;
    _persones.emplace(id, edat, estudis);
    actualitzarTempsMitja(durada);
}

int Trajecte::obtNumPersones() const {
    return static_cast<int>(_persones.size());
}

double Trajecte::obtTempsMitja() const {
    return _tempsMitja;
}

vector<bool> Trajecte::obtHoresInici() const {
    return _horesInici;
}

set<Persona> Trajecte::obtPersones() const {
    return _persones;
}