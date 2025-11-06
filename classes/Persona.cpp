//
// Created by claud on 06/10/2025.
//

#include "Persona.h"

// constructor de persona con su id, marcar edad y estudios por defecto
Persona::Persona(int id) : a_id(id) {
    a_edat = 0;
    a_estudis = "";
}

// función para obtener la edad de una persona con su id
int Persona::obtEdat(int id) {
    return a_edat;
}

// función para obtener los estudios de una persona con su id
string Persona::obtEstudis(int id) {
    return a_estudis;
}

// constructor de persona con todos los datos
Persona::Persona(int id, int edat, const string estudis)
    : a_id(id), a_edat(edat), a_estudis(estudis)
{}

// comprobarlos por id, deberían ser ids únicas a cada persona
bool Persona::operator<(const Persona& persona) const {
    return a_id < persona.a_id;
}

bool Persona::operator==(const Persona& p) const {
    return a_id == p.a_id;
}

