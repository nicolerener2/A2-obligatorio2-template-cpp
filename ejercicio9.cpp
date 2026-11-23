#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

int memo[1002][1002][2];

int calcularLikes(int ronda, int ventaja, int bailoAntes, int K, int* golesA, int* likes){
    if (ronda > K) return 0;
    if (memo[ronda][ventaja][bailoAntes] != -1){
        return memo[ronda][ventaja][bailoAntes];
    }

    int ventajaNueva = ventaja + golesA[ronda];

    int noBailar = calcularLikes(ronda+1, ventajaNueva, 0, K, golesA, likes);
    int mejorResultado = noBailar;

    if(ventajaNueva > 0){
        int likesGanados = likes[ronda];

        if(bailoAntes == 1){
            likesGanados = likesGanados/2;
        }
        int bailar = likesGanados + calcularLikes(ronda + 1, ventajaNueva -1, 1, K, golesA, likes);


        if (bailar > mejorResultado){
            mejorResultado = bailar;
        }
    }
    memo[ronda][ventaja][bailoAntes] = mejorResultado;
    return mejorResultado;
}

int maximizarLikes(int K, int* golesA, int* likes){
    for (int ronda = 1; ronda <= K; ronda++){
        for (int ventaja = 0; ventaja <= K; ventaja++){
            for (int bailoAntes = 0; bailoAntes <=1; bailoAntes++){
                memo[ronda][ventaja][bailoAntes] = -1;
            }
        }
    }
    return calcularLikes(1, 0, 0, K, golesA, likes);
}


int main()
{
    int K;
    cin >> K;

    int* golesA = new int[K+1];
    for (int i=1; i<= K; i++){
        cin >> golesA[i];
    }

    int* likes = new int[K+1];
    for (int i=1; i<=K; i++){
        cin >> likes[i];
    }

    int maximaCantLikes = maximizarLikes(K, golesA, likes);

    cout << maximaCantLikes << endl;   

    delete[] golesA;
    delete[] likes;

    return 0;
}