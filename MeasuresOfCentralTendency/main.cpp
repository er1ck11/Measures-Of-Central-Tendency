#include <iostream>
#include "DataSet.hpp"
#include "MeasuresOfCentralTendency.hpp"

using namespace std;

int main() {
    DataSet ds;
    ds.printData();

    MeasuresOfCentralTendency ft;
    ft.calcular(ds);
    ft.imprimir();

    return 0;
}