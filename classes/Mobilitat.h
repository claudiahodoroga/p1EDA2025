//
// Created by davidf on 05/09/2025
//

#ifndef MOBILITAT_H
#define MOBILITAT_H

#include "Distancia.h"
#include "eines_csv/eines.h"

#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

class Mobilitat {
    public:
    // constructor
        Mobilitat();
    // leer datos de CSV y guardar en las estructuras de datos
        int llegirDades(const string& path);
    // calcula los trayectos únicos de cada distancia después de leer todos los datos del archivo csv
        void calcularTrajectesUnics();
    // para una distancia, devuelve el número tipos de transporte en trayectos de esa distancia
        int nombreTransports(int distancia) const;
    // para un tipo de distancia, el número de personas que usa cada tipo de transporte (ordenados acendiente, mostrar al revés)
        vector<pair<string, int>> nombrePersonesPerTransport(int distancia) const;
    // por cada tipo de distancia, el transporte más rápido y el tiempo promedio
        vector<pair<string, double>> mesRapid() const;
    // trayecto de mayor duración en TIEMPO de todas las distancias
        pair<string,double> trajecteMesLlarg() const;
    // para cada distancia, los trayectos que no aparecen en la anterior
        vector<set<string>> trajectesNous() const;
    // para una distancia y comarcas, calcular el transporte más rápido y tiempo promedio
        pair<string, double> transportMesRapid(int km, string comarcaIn, string comarcaFi) const;
    // tiempo para en cada hora hacer un trayecto de distancia km, entre dos comarcas
        vector<double> tempsHores(int km, string comarcaIn, string comarcaFi, string transport) const;
        // pair<string, double> transportMesRapidHora(int km, int hora, string comarcaIn, string comarcaFi) const;
        // MesOptim transportOptim(int km, string comarcaIn, string comarcaFi) const;
        // TempsPerNivellEstudis tempsPerEstudi() const;
        // int nombreTrajectes(string tipusTrajecte) const;

    private:
    vector<Distancia> _vec_distancies; // del 1 al 7
};


#endif //MOBILITAT_H
