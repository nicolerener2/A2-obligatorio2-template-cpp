#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

bool encontroSolucion = false;
long long mejorSolucion[6];

long long convertirANumero(string palabra, int* digitoPorLetra){
    long long numero = 0;

    for (int i = 0; i < (int)palabra.length(); i++) {
        int posicion = palabra[i] - 'A';
        numero = numero * 10 + digitoPorLetra[posicion];
    }
    return numero;
}

void guardarSolucion(int K, string* sumandos, string resultado, int* digitoPorLetra) {
    long long solucionActual[6];

    solucionActual[0] = convertirANumero(resultado, digitoPorLetra);

    for (int i = 0; i < K; i++) {
        solucionActual[i + 1] = convertirANumero(sumandos[i], digitoPorLetra);
    }

    bool esMejor = false;

    if (!encontroSolucion) {
        esMejor = true;
    }
    else {
        for (int i = 0; i <= K; i++) {
            if (solucionActual[i] < mejorSolucion[i]) {
                esMejor = true;
                break;
            }

            if (solucionActual[i] > mejorSolucion[i]) {
                break;
            }
        }
    }

    if (esMejor) {
        encontroSolucion = true;

        for (int i = 0; i <= K; i++) {
            mejorSolucion[i] = solucionActual[i];
        }
    }
}


void backtracking(int col, int sumandoActual, int sumaCol, int acarreo, int K, string* sumandos, string resultado, int* digitoPorLetra, bool* digitoUsado, bool* noPuedeSerCero) {
    if (col == (int)resultado.length()) {
        if (acarreo == 0) {
            guardarSolucion(K, sumandos, resultado, digitoPorLetra);
        }
        return;
    }

    if (sumandoActual < K) {
        string palabra = sumandos[sumandoActual];

        if (col >= (int)palabra.length()) {
            backtracking(col, sumandoActual + 1, sumaCol, acarreo, K, sumandos, resultado, digitoPorLetra, digitoUsado, noPuedeSerCero);
            return;
        }

        int posicionLetra = palabra.length() - 1 - col;
        char letraActual = palabra[posicionLetra];
        int indiceLetra = letraActual - 'A';

        if (digitoPorLetra[indiceLetra] != -1) {
            int digito = digitoPorLetra[indiceLetra];

            backtracking(col, sumandoActual + 1, sumaCol + digito, acarreo, K, sumandos, resultado, digitoPorLetra, digitoUsado, noPuedeSerCero);
        }
        else {
            for (int digito = 0; digito <= 9; digito++) {
                if (!digitoUsado[digito] &&
                    !(digito == 0 && noPuedeSerCero[indiceLetra])) {

                    digitoPorLetra[indiceLetra] = digito;
                    digitoUsado[digito] = true;

                    backtracking(col, sumandoActual + 1, sumaCol + digito, acarreo, K, sumandos, resultado, digitoPorLetra, digitoUsado, noPuedeSerCero);

                    digitoPorLetra[indiceLetra] = -1;
                    digitoUsado[digito] = false;
                }
            }
        }
        return;
    }

    int totalColumna = sumaCol + acarreo;
    int digitoResultado = totalColumna % 10;
    int nuevoAcarreo = totalColumna / 10;

    int posicionLetra = resultado.length() - 1 - col;
    char letraActual = resultado[posicionLetra];
    int indiceLetra = letraActual - 'A';

    if (digitoPorLetra[indiceLetra] != -1) {
        if (digitoPorLetra[indiceLetra] == digitoResultado) {
            backtracking(col + 1, 0, 0, nuevoAcarreo, K, sumandos, resultado, digitoPorLetra, digitoUsado, noPuedeSerCero);
        }
    }
    else {
        if (!digitoUsado[digitoResultado] && !(digitoResultado == 0 && noPuedeSerCero[indiceLetra])) {

            digitoPorLetra[indiceLetra] = digitoResultado;
            digitoUsado[digitoResultado] = true;

            backtracking(col + 1, 0, 0, nuevoAcarreo, K, sumandos, resultado, digitoPorLetra, digitoUsado, noPuedeSerCero);

            digitoPorLetra[indiceLetra] = -1;
            digitoUsado[digitoResultado] = false;
        }
    }
}


void resuelveAcertijo(int K, string* sumandos, string resultado){
    encontroSolucion = false;
    int digitoPorLetra[26];
    bool digitoUsado[10];
    bool noPuedeSerCero[26];

    for (int i=0; i<26; i++){
        digitoPorLetra[i] = -1;
        noPuedeSerCero[i] = false;
    }

    for (int i=0; i<10; i++){
        digitoUsado[i] = false;
    }

    for (int i=0; i<K; i++){
       string palabra = sumandos[i];    

       if (palabra.length() > resultado.length()) {
         cout << "imposible" << endl;
          return;
        }

       if(palabra.length() > 1){
        char primeraLetra = palabra[0];
        int posicion = primeraLetra - 'A';
        noPuedeSerCero[posicion] = true;
       }
    }
    if (resultado.length() > 1){
        char primeraLetra = resultado[0];
        int posicion = primeraLetra - 'A';
        noPuedeSerCero[posicion] = true;
    }
    backtracking(0, 0, 0, 0, K, sumandos, resultado, digitoPorLetra, digitoUsado, noPuedeSerCero);

    if (!encontroSolucion) {
        cout << "imposible" << endl;
    }
    else {
        for (int i = 0; i < K; i++) {
            if (i > 0) {
                cout << " + ";
            }
            cout << mejorSolucion[i + 1];
        }
        cout << " = " << mejorSolucion[0] << endl;
    }
}

int main(){
    int T;
    cin >> T;

    for (int i = 0; i <T; i++){
        int K;
        cin >> K;

        string* sumandos = new string[K];
        for (int j = 0; j < K; j++){
            cin >> sumandos[j];
        }

        string resultado;
        cin >> resultado;

        resuelveAcertijo(K, sumandos, resultado);

        delete[] sumandos;
    }
    return 0;
}