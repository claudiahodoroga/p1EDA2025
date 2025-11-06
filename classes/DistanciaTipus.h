//
// Created by claud on 08/10/2025.
//
#ifndef DISTANCIA_TIPUS_H
#define DISTANCIA_TIPUS_H

#include <string>

enum class DistanciaTipus {
    MENYS_500 = 1,
    DE_500_A_2000 = 2,
    DE_2000_A_5000 = 3,
    DE_5000_A_10000 = 4,
    DE_10000_A_50000 = 5,
    DE_50000_A_100000 = 6,
    MES_100000 = 7
};

inline std::string obtenirNomDistancia(DistanciaTipus tipus) {
    switch (tipus) {
        case DistanciaTipus::MENYS_500: return "Menys de 500 metres";
        case DistanciaTipus::DE_500_A_2000: return "De 500 a 2.000 metres";
        case DistanciaTipus::DE_2000_A_5000: return "De 2.000 a 5.000 metres";
        case DistanciaTipus::DE_5000_A_10000: return "De 5.000 a 10.000 metres";
        case DistanciaTipus::DE_10000_A_50000: return "De 10.000 a 50.000 metres";
        case DistanciaTipus::DE_50000_A_100000: return "De 50.000 a 100.000 metres";
        case DistanciaTipus::MES_100000: return "Més de 100.000 metres";
        default: return "Distància desconeguda";
    }
}

#endif // DISTANCIA_TIPUS_H