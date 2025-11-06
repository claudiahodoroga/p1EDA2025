//
// Created by claud on 18/10/2025.
//

#ifndef EJ1_TRAJECTE_H
#define EJ1_TRAJECTE_H

#include <string>
#include <iomanip>
#include <algorithm>
#include <map>
#include <list>
#include <set>
#include <vector>

#include "Persona.h"

using namespace std;

class Trajecte {
public:
    // constructor por defecto
    Trajecte() : _horesInici(24, false), _tempsMitja(0) {}
    // constructor de objeto con toda su información
    Trajecte(int horaIn, int durada, const string &comarcaIn, const string &comarcaFi, int id, int edat, const string &estudis);
    // añade una persona y actualiza los datos de un traayecto
    void afegirPersona(int horaIn, int durada, int id, int edat, const string &estudis);
    // devuelve el número de personas que han realizado el trayecto
    int obtNumPersones() const;
    // devuelve la duración promedia del trayecto
    double obtTempsMitja() const;
    // devuelve "comarcaIn - comarcaFi"
    string obtNomTrajecte() const;
    // devuelve las posibles horas de inicio de un trayecto
    vector<bool> obtHoresInici() const;
    // devuelve las personas que realizan un trayecto
    set<Persona> obtPersones() const;

private:
    // Actualiza el tiempo promedio cada vez que se añade información a un trayecto
    void actualitzarTempsMitja(int durada) {
        _tempsMitja = static_cast<double>(((_tempsMitja * (_persones.size() - 1)) + durada) / _persones.size());
   }
    string _comarcaIn, _comarcaFi;
    vector<bool> _horesInici;
    double _tempsMitja;
    set<Persona> _persones;
};


#endif //EJ1_TRAJECTE_H