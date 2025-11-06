//
// Created by davidf on 05/09/2025
//

#ifndef PERSONA_H
#define PERSONA_H

#include <string>

using namespace std;

class Persona
{
    public:
        Persona(int id);
        Persona(int id, int edat, string estudis);
        int obtEdat(int id);
        string obtEstudis(int id);
        bool operator<(const Persona& persona) const;
        bool operator==(const Persona& p) const;

    private:
    int a_id;
    int a_edat;
    string a_estudis;
};

#endif // PERSONA_H
