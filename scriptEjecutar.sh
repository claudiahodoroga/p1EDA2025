#!/bin/bash

# Conversión a formato Unix
dos2unix classes/*.h classes/*.cpp eines_csv/*.h eines_csv/*.cpp *.cpp *.txt 2>/dev/null

# Limpiar archivos objeto y ejecutable anterior
rm -f *.o exec

# Compilar todos los archivos (con include path)
g++ -c -I. classes/*.cpp eines_csv/*.cpp main.cpp

# Crear ejecutable si la compilación fue exitosa
if [ $? -eq 0 ]; then
    g++ -o exec *.o
    chmod 707 exec
    
    # Ejecutar con archivo de test corto (el archivo de texto contiene los comandos)
    echo "Ejecutando con inMobilitatCurtE2.txt..."
    ./exec < inMobilitatCurtE2.txt 1> curtOut.txt 2> /dev/null
    
    # Ejecutar con archivo de test largo
    echo "Ejecutando con inMobilitatLlargE2.txt..."
    ./exec < inMobilitatLlargE2.txt 1> llargOut.txt 2> /dev/null
    
    echo "Completado. Salidas en curtOut.txt y llargOut.txt"
else
    echo "Error en la compilación"
fi
