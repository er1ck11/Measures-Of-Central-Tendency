#include "MeasuresOfCentralTendency.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

void MeasuresOfCentralTendency::definirClases() {
    clases = 6;

    limitesInferior[0] = 25; limitesSuperior[0] = 33;
    limitesInferior[1] = 34; limitesSuperior[1] = 42;
    limitesInferior[2] = 43; limitesSuperior[2] = 51;
    limitesInferior[3] = 52; limitesSuperior[3] = 60;
    limitesInferior[4] = 61; limitesSuperior[4] = 69;
    limitesInferior[5] = 70; limitesSuperior[5] = 78;

    for (int i = 0; i < clases; i++)
        frecuencia[i] = 0;
}

void MeasuresOfCentralTendency::contarFrecuencias(DataSet ds) {
    double* datos = ds.getData();
    int n = ds.getSize();

    for (int i = 0; i < n; i++) {
        asignarClase(datos[i]);
    }
}

void MeasuresOfCentralTendency::asignarClase(double valor) {
    for (int j = 0; j < clases; j++) {
        if (valor >= limitesInferior[j] && valor <= limitesSuperior[j]) {
            frecuencia[j]++;
            return;
        }
    }
}

void MeasuresOfCentralTendency::calcular(DataSet ds) {
    definirClases();
    contarFrecuencias(ds);

    int total = calcularTotal();

    // MEDIA
    double suma = 0;
    for (int i = 0; i < clases; i++) {
        suma += frecuencia[i] * calcularXc(i);
    }
    media = suma / total;

    // MEDIANA
    int Fa = 0;
    int mitad = total / 2;
    int claseMediana = 0;

    for (int i = 0; i < clases; i++) {
        Fa += frecuencia[i];
        if (Fa >= mitad) {
            claseMediana = i;
            break;
        }
    }

    int FaAnterior = Fa - frecuencia[claseMediana];
    double L = limitesInferior[claseMediana];
    double f = frecuencia[claseMediana];
    double c = limitesSuperior[claseMediana] - limitesInferior[claseMediana] + 1;

    mediana = L + ((mitad - FaAnterior) / f) * c;

    // MODA
    int claseModa = 0;
    int maxFrecuencia = frecuencia[0];
    int contadorMax = 1;

    for (int i = 1; i < clases; i++) {
        if (frecuencia[i] > maxFrecuencia) {
            maxFrecuencia = frecuencia[i];
            claseModa = i;
            contadorMax = 1;
        }
        else if (frecuencia[i] == maxFrecuencia) {
            contadorMax++;
        }
    }

    if (contadorMax > 1) {
        moda = -1; // significa que no hay una sola moda
    }
    else {
        int f1 = frecuencia[claseModa];
        int f0 = (claseModa == 0) ? 0 : frecuencia[claseModa - 1];
        int f2 = (claseModa == clases - 1) ? 0 : frecuencia[claseModa + 1];

        double Lm = limitesInferior[claseModa];
        double cModa = limitesSuperior[claseModa] - limitesInferior[claseModa] + 1;

        moda = Lm + ((double)(f1 - f0) / ((f1 - f0) + (f1 - f2))) * cModa;
    }
}

int MeasuresOfCentralTendency::calcularTotal() {
    int total = 0;
    for (int i = 0; i < clases; i++)
        total += frecuencia[i];
    return total;
}

double MeasuresOfCentralTendency::calcularXc(int i) {
    return (limitesInferior[i] + limitesSuperior[i]) / 2.0;
}

void MeasuresOfCentralTendency::imprimir() {

    int total = calcularTotal();

    int Fa = 0;
    double Fra = 0;

    cout << "\nTABLA DE FRECUENCIAS\n\n";
    cout << "Clase  LimiteClase  f   Xc   Fa   fr   fra   %\n";

    for (int i = 0; i < clases; i++) {

        double Xc = calcularXc(i);
        Fa += frecuencia[i];

        double fr = (double)frecuencia[i] / total;
        Fra += fr;
        double porcentaje = fr * 100;

        cout << fixed << setprecision(2);

        cout << i + 1 << "      "
            << limitesInferior[i] << "-" << limitesSuperior[i] << "        "
            << frecuencia[i] << "   "
            << Xc << "   "
            << Fa << "   "
            << fr << "   "
            << Fra << "   "
            << porcentaje << "%\n";
    }

    cout << "\nTOTAL n = " << total << endl;
	cout << "\nMedidas de Tendencia Central:\n";
	cout << "Media: " << media << endl;
	cout << "Mediana: " << mediana << endl;
    if (moda == -1)
        cout << "Moda: No existe (multimodal o frecuencias iguales)" << endl;
    else
        cout << "Moda: " << moda << endl;
}