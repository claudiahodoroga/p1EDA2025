cmake_minimum_required(VERSION 4.0)
project(ej1)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include_directories(classes)
include_directories(eines_csv)

add_executable(ej1
        classes/Distancia.h
        classes/Mobilitat.h
        classes/Persona.h
        classes/Transport.h
        eines_csv/eines.cpp
        eines_csv/eines.h

        main.cpp
        classes/Mobilitat.cpp
        classes/Distancia.cpp
        classes/Transport.cpp
        classes/Persona.cpp
        classes/DistanciaTipus.h
        classes/Trajecte.cpp
        classes/Trajecte.h)
