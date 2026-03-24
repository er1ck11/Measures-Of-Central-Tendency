#ifndef MEASURESOFCENTRALTENDENCY_HPP
#define MEASURESOFCENTRALTENDENCY_HPP

#include "DataSet.hpp"

class MeasuresOfCentralTendency {
private:
    int clases;
    int limitesInferior[10];
    int limitesSuperior[10];
    int frecuencia[10];

    double media;
    double mediana;
    double moda;

    void definirClases();
    void contarFrecuencias(DataSet ds);
    void asignarClase(double valor);
    int calcularTotal();
    double calcularXc(int i);

    void calcularMedia(DataSet ds);
    void calcularMediana(DataSet ds);
    void calcularModa(DataSet ds);

public:
    void calcular(DataSet ds);
    void imprimir();
};

#endif