#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

struct Producto{
    int peso;
    int satisfaccion;
    int categoria;
};

int calcularSatisfaccionMaxima(Producto* productos, int N, int W, int L0, int L1, int L2, int L3) {
    int limitesPorCategoria[4] = {L0, L1, L2, L3};

    int mejorSatisfaccionPorPeso[1001];
    int satisfaccionPorCantidadYPeso[4][1001];

    for (int peso = 0; peso <= W; peso++) {
        mejorSatisfaccionPorPeso[peso] = -1;
    }
    mejorSatisfaccionPorPeso[0] = 0;

    for (int categoriaActual = 0; categoriaActual < 4; categoriaActual++) {
        int limiteActual = limitesPorCategoria[categoriaActual];

        for (int cantidad = 0; cantidad <= limiteActual; cantidad++) {
            for (int peso = 0; peso <= W; peso++) {
                satisfaccionPorCantidadYPeso[cantidad][peso] = -1;
            }
        }

        for (int peso = 0; peso <= W; peso++) {
            satisfaccionPorCantidadYPeso[0][peso] = mejorSatisfaccionPorPeso[peso];
        }

        for (int i = 0; i < N; i++) {
            if (productos[i].categoria == categoriaActual) {
                int pesoProducto = productos[i].peso;
                int satisfaccionProducto = productos[i].satisfaccion;

                for (int cantidad = limiteActual; cantidad >= 1; cantidad--) {
                    for (int peso = W; peso >= pesoProducto; peso--) {
                        int satisfaccionAnterior = satisfaccionPorCantidadYPeso[cantidad - 1][peso - pesoProducto];
                        if (satisfaccionAnterior != -1) {
                            int satisfaccionComprando = satisfaccionAnterior + satisfaccionProducto;

                            if (satisfaccionComprando > satisfaccionPorCantidadYPeso[cantidad][peso]) {
                                satisfaccionPorCantidadYPeso[cantidad][peso] = satisfaccionComprando;
                            }
                        }
                    }
                }
            }
        }

        for (int peso = 0; peso <= W; peso++) {
            mejorSatisfaccionPorPeso[peso] = satisfaccionPorCantidadYPeso[0][peso];
            for (int cantidad = 1; cantidad <= limiteActual; cantidad++) {
                if (satisfaccionPorCantidadYPeso[cantidad][peso] > mejorSatisfaccionPorPeso[peso]) {
                    mejorSatisfaccionPorPeso[peso] = satisfaccionPorCantidadYPeso[cantidad][peso];
                }
            }
        }
    }

    int satisfaccionMaxima = 0;

    for (int peso = 0; peso <= W; peso++) {
        if (mejorSatisfaccionPorPeso[peso] > satisfaccionMaxima) {
            satisfaccionMaxima = mejorSatisfaccionPorPeso[peso];
        }
    }

    return satisfaccionMaxima;
}


int main()
{
    int N; 
    int W;
    cin >> N >> W;

    int L0, L1, L2, L3;
    cin >> L0 >> L1 >> L2 >> L3;

    Producto* productos = new Producto[N];

    for (int i=0; i<N; i++){
        cin >> productos[i].peso;
        cin >> productos[i].satisfaccion;
        cin >> productos[i].categoria;
    }

    int satisfaccionMaxima = calcularSatisfaccionMaxima(productos, N, W, L0, L1,  L2, L3);
    
    cout << satisfaccionMaxima << endl;

    delete[] productos;
    return 0;
}