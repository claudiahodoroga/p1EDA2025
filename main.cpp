//
// Created by claud on 02/10/2025.
//

#include "classes/Mobilitat.h"
#include "classes/DistanciaTipus.h"
#include "eines_csv/eines.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

/**
 * \brief Muestra el título de una sección con un formato especial.
 */
void mostraTitol(const string &titol){
    int ancho = titol.size() + 4;
    cout << string(ancho, '*') << endl;
    cout << "* " << titol << " *" << endl;
    cout << string(ancho, '*') << endl;
}

/**
 * \brief Muestra una línea de caracteres repetidos.
 */
void lineaChar(char c){
    int ancho = 15;
    cout << string(ancho, c) << endl;
}

// GESTIÓN DE INTERACCIÓN CON EL CLIENTE

//01: CARGAR DATOS
void cargarDatos(Mobilitat &m){
    mostraTitol("01: Llegir dades");
    cerr << "Introduce el nombre del archivo: ";
    //string fitxer;
    //cin >> fitxer;
    string fitxer = "../joc_proves/mobilitatLlarg.csv";
    int lectura = m.llegirDades(fitxer);
    if(lectura==-1){
        cerr << "No se ha leido el archivo correctamente." << endl;
        return;
    }
    else cout << "Numero de linies: " << lectura << endl;
}


// 02: NUMERO DE TRANSPORTES PARA UN TIPO DE DISTANCIA
void nTransports(Mobilitat &m) {
    mostraTitol("02: Nombre transports");
    cerr << "Introduce el tipo de distancia (1-7): ";
    int distancia;
    cin >> distancia;
    while (distancia<1 || distancia>7) {
        cerr << "Introduce una distancia del 1 al 7" << endl;
        cin >> distancia;
    }
    int total = m.nombreTransports(distancia);
    cout << "Distància " << obtenirNomDistancia(static_cast<DistanciaTipus>(distancia)) << " ==> " << total << endl;
}

// 03: NUMERO DE PERSONAS POR TRANSPORTE PARA UN TIPO DE DISTANCIA
void nPersonasPerTransport(Mobilitat &m) {
    mostraTitol("03: Nombre persones per transport");
    cerr << "Introduce el tipo de distancia (1-7): ";
    int distancia;
    cin >> distancia;
    while (distancia<1 ||distancia>7) {
        cerr << "Introduce una distancia del 1 al 7." << endl;
        cin >> distancia;
    }
    vector<pair<string, int>> totals = m.nombrePersonesPerTransport(distancia);
    cout << "Distància " << obtenirNomDistancia(static_cast<DistanciaTipus>(distancia)) << endl;

    // ordenar vector totals descendiente según número de personas y en empate, alfabéticamente según nombre
    sort(totals.begin(), totals.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;  // Descending by number of people
        }
        return a.first < b.first;  // Ascending alphabetically if tie
    });

    for (int i=0; i<totals.size(); i++) {
        cout << i << " : " << totals[i].first << " : " << totals[i].second << endl;
    }
}

// 04: TRANSPORTE MÁS RÁPIDO PARA CADA TIPO DE DISTANCIA, Y DURACIÓN DEL TRAYECTO PROMEDIO
void mesRapid(Mobilitat &m) {
    mostraTitol("04: Més ràpid");
    vector<pair<string, double>> resultats = m.mesRapid();
    for (int i=0; i<resultats.size(); i++) {
        cout << obtenirNomDistancia(static_cast<DistanciaTipus>(i+1)) << " : " << resultats[i].first << " => "  << resultats[i].second << endl;
    }
}

// 05: TIPO DE TRAYECTO MÁS LARGO Y DURACIÓN
void trajecteMesLlarg(Mobilitat &m) {
    mostraTitol("05. Trajecte més llarg");
    pair<string, double> resultat = m.trajecteMesLlarg();
    cout << "Trajecte més llarg: " << resultat.first << " => " << resultat.second << " minuts" << endl;
}

// 06: TRAYECTOS NUEVOS EN CADA TIPO DE DISTANCIA
void trajectesNous(Mobilitat &m) {
    mostraTitol("06. Trajectes nous");
    vector<set<string>> resultats = m.trajectesNous();
    for (int i=0; i<resultats.size(); i++) {
        cout << obtenirNomDistancia(static_cast<DistanciaTipus>(i+1)) << endl;
        set<string>::iterator it = resultats[i].begin();
        while (it != resultats[i].end()) {
            cout << "     " << *it << endl;
            ++it;
        }
    }
}

// 07: TRANSPORTE MÁS RÁPIDO PARA HACER UN TRAYECTO DE UNA DISTANCIA ENTRE DOS COMARCAS
void transportMesRapid(Mobilitat &m) {
    mostraTitol("07: Transport més ràpid");
    pair<string, double> resultat;
    int distancia;
    string comarcaIn;
    string comarcaFi;
    // calcula a partir de comarcaIn, comarcaFi, km
    cerr << "Introduce la distancia: ";
    cin >> distancia;
    // TODO: aceptar introducir espacios
    cerr << "Introduce la comarca de inicio: ";
    cin >> comarcaIn;
    cerr << "Introduce la comarca de fin: ";
    cin >> comarcaFi;

    resultat = m.transportMesRapid(distancia, comarcaIn, comarcaFi);

    cout << "Trasport més ràpid entre " << comarcaIn << " i " << comarcaFi << " => " << resultat.first << " : " << resultat.second << " minuts" << endl;
}

// 08: TIEMPO PROMEDIO PARA HACER UN TRAYECTO DE UNA DISTANCIA CON UN TRANSPORTE ENTRE DOS COMARCAS
void tempsHores(Mobilitat &m) {
    mostraTitol("08: Temps horas");

    vector<double> resultat;

}

// 15: MENÚ
void menu(){
    cerr << "MENU" << endl;
    lineaChar('*');
    cerr << "00. FINALIZAR PROGRAMA" << endl;
    cerr << "01. LEER DATOS" << endl;
    cerr << "02. NÚMERO DE TRANSPORTES DE UNA DISTANCIA" << endl;
    cerr << "03. NÚMERO DE PERSONAS POR TRANSPORTE DE UNA DISTANCIA" << endl;
    cerr << "04. TRANSPORTE MÁS RÁPIDO DE CADA DISTANCIA" << endl;
    cerr << "05. TRAYECTO MÁS LARGO" << endl;
    cerr << "06. TRAYECTOS NUEVOS DE CADA DISTANCIA" << endl;
    cerr << "07. TRANSPORTE MÁS RÁPIDO PARA HACER UN TRAYECTO DE UNA COMARCA A OTRA" << endl;
    cerr << "08. TIEMPO PROMEDIO NECESARIO PARA HACER UN TRAYECTO A CADA HORA" << endl;
    cerr << "09. TRANSPORTE MÁS RÁPIDO PARA HACER UN TRAYECTO ENTRE DOS COMARCAS A UNA HORA ESPECÍFICA" << endl;
    cerr << "10. TRANSPORTE Y HORA PARA HACER EL TRAYECTO DE UNA DISTANCIA MÁS RÁPIDO" << endl;
    cerr << "11. TIEMPO DE TRANSPORTE PROMEDIO SEGÚN NIVEL DE ESTUDIOS" << endl;
    cerr << "12. MINUTOS QUE TARDA LA PERSONA QUE MÁS CAMINA PARA IR A TRABAJAR" << endl;
    cerr << "13. MENU" << endl;
}

// gestión de opciones
void gestionarOpcion(string &opcioS, Mobilitat &m) {
    int opcio = stoi(opcioS);
    switch (opcio) {
        case 1:
            cargarDatos(m);
            break;
        case 2:
            nTransports(m);
            break;
        case 3:
            nPersonasPerTransport(m);
            break;
        case 4:
            mesRapid(m);
            break;
        case 5:
            trajecteMesLlarg(m);
            break;
        case 6:
            trajectesNous(m);
            break;
        case 7:
            transportMesRapid(m);
            break;
        case 13:
            menu();
            break;
        default:
            cerr << "Opción no válida. Introduce una opción de 1 a 13, o 0 para acabar." << endl;
            break;
    }
}

int main() {
    // objeto Mobilitat
    Mobilitat m;

    //menu();

    // pedir opcio mientras opcio != 0
    cerr << "Selecciona una opción: ";
    string opcio;
    cin >> opcio;
    while (opcio != "00" && opcio != "0") {
        gestionarOpcion(opcio, m);
        cerr << "Selecciona una opción: ";
        cin >> opcio;
    }

    cerr << "Finalizando el programa." << endl;

    return 0;
}