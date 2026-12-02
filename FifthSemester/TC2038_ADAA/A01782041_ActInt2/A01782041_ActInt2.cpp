//Actividad Integradora 2
//Nicolás Casillas Larrañaga | A01787292
//Paulina Cortez Balvanera | A01782041
//Regina Fernanda Portela Palacios | A01786698

/*
Proposito:
Encontrar la forma optima de conectar un conjunto de colonias
mediante fibra y calcular la ruta más corta para visitar
cada colonia exactamente una vez y regresar al origen.
*/

/*
otras fuentes: https://glyphy.io/es/cool-symbols/arrows
https://www.quora.com/Are-there-any-good-examples-of-the-Held-Karp-algorithm-in-C++-Hard-to-find-example-code-to-solve-the-traveling-salesman-problem-Everyone-wants-to-just-talk-about-theory-and-not-show-how-to-actually-do-it-What-is-the-big-secret
https://hektorprofe.github.io/cpp/30-miscelanea/01-operadores-bit-a-bit/
https://learn.microsoft.com/es-es/cpp/cpp/bitwise-exclusive-or-operator-hat?view=msvc-170
*/

//librerias
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

//para el infinito con un valor muy grande
const long long INF = 1e18;

//convertimos el numero de colonia a una letra
char nombreColonia(int n) {
    return 'A' + n;
}

//lectura de matriz
void leerDatos(vector<vector<long long>>& grafo) {
    int n;
    cin >> n;

    //creamos la matriz de adyacencias
    grafo.assign(n, vector<long long>(n));
    //leemos las distancias 
    for (int i= 0; i < n; i++) {
        for (int j= 0; j < n; j++) {
            cin >> grafo[i][j];
        }
    }
}

//parte 1: prim
//encontramos el arbol de expansión miinima para conectar las colonias
void prim(vector<vector<long long>>& grafo) {
    int n = grafo.size();
    //creamos los vectores
    vector<long long> distancia(n, INF);
    vector<int> padre(n, -1);
    vector<bool> visitado(n, false);

    //desde la primera (A).
    distancia[0]= 0;
    long long costoTotal= 0;
    //recorremos todas las colonias
    for (int i = 0; i < n; i++) {
        int actual= -1;
        //buscamos la colonia no visitada
        for (int j = 0; j < n; j++) {
            if (!visitado[j] && (actual == -1 || distancia[j] < distancia[actual])) {
                actual= j;
            }
        }

        //para eel grafo desconectado (no conection)
        if (actual== -1 || distancia[actual] == INF) {
            cout << "No es posible conectar todas las colonias." << endl;
            return;
        }
        //marcamos como visitada.
        visitado[actual] = true;
        //sumamos el peso de la conexión.
        costoTotal += distancia[actual];

        //revisamos el resto de conexiones
        for (int j = 0; j < n; j++) {
            if (!visitado[j] && grafo[actual][j] > 0 && grafo[actual][j] < distancia[j]) {
                distancia[j] = grafo[actual][j];
                padre[j] = actual;
            }
        }
    }

    //conexion elegida
    cout << "I. Cableado fibra:" << endl;
    for (int i = 1; i < n; i++) {
        cout << "(" << nombreColonia(padre[i]) << "," << nombreColonia(i) << ") " << grafo[i][padre[i]] << endl;
    }
    cout << "Distancia total: " << costoTotal << endl;
}

//parte 2: held-karp
//para la ruta más corta que visita cada colonia una vez y regresa al origen
void viajero(vector<vector<long long>>& grafo) {
    int n = grafo.size();
    //caso para una sola colonia.
    if (n == 1) {
        cout << "2. Ruta de personal:" << endl;
        cout << "A → A" << endl;
        cout << "Distancia total: 0" << endl;
        return;
    }

    //limitamos N
    if (n > 19) {
        cout << "Cantidad de colonias demasiado grande " << "para esta implementacion exacta." << endl;
        return;
    }

    //calculamos las combinaciones
    //el origen (A) no se incluye
    int cantidad = 1 << (n - 1);
    //dp guarda la distancia minima de las colonias y de final
    vector<vector<long long>> dp(
        cantidad, vector<long long>(n, INF)
    );
    //guardamos la colonia anterior
    vector<vector<int>> padre(
        cantidad, vector<int>(n, -1)
    );

    //iniciamos desde la A
    for (int j = 1; j < n; j++) {
        if (grafo[0][j] > 0) {
            int mask = 1 << (j - 1);
            dp[mask][j] = grafo[0][j];
        }
    }

    //recorremos laas combinaciones
    for (int mask = 1; mask < cantidad; mask++) {
        for (int actual = 1; actual < n; actual++) {
            // Verificamos la colonia actual
            if (!(mask & (1 << (actual - 1)))) {
                continue;
            }

            //si no existe ruta, seguimops
            if (dp[mask][actual] == INF) {
                continue;
            }

            //intentamos agregar una colonia nueva
            for (int siguiente = 1; siguiente < n; siguiente++) {
                int bit= 1 << (siguiente - 1);
                //verificamos que no esta visitada.
                if (mask & bit) {
                    continue;
                }
                //verificamos la conexion
                if (grafo[actual][siguiente] <= 0) {
                    continue;
                }
                //creamos una nueva
                int nuevoMask = mask | bit;
                // Calculamos la nueva distancia.
                long long nuevoCosto = dp[mask][actual] + grafo[actual][siguiente];
                //guardamos la distancia en caso de una mejor
                if (nuevoCosto < dp[nuevoMask][siguiente]) {
                    dp[nuevoMask][siguiente] = nuevoCosto;
                    padre[nuevoMask][siguiente] = actual; //col anterios
                }
            }
        }
    }

    //la mascara que funciona para las colonias
    int mascaraCompleta = cantidad - 1;
    long long mejorCosto = INF;
    int ultimo = -1;

    //buscamos la best ruta agregando el regreso
    for (int i = 1; i < n; i++) {
        if (dp[mascaraCompleta][i] == INF || grafo[i][0] <= 0) {
            continue;
        }

        long long costo = dp[mascaraCompleta][i] + grafo[i][0];
        if (costo < mejorCosto) {
            mejorCosto = costo;
            ultimo = i;
        }
    }

    //por si no encontramos una ruta
    if (ultimo == -1) {
        cout << "no hay ruta completa" << endl;
        return;
    }

    //reconstruimos el recorrido (con padre)
    vector<int> ruta;
    int mask = mascaraCompleta;
    int actual = ultimo;
    while (actual != -1) {
        ruta.push_back(actual);
        int anterior = padre[mask][actual];
        //quitamos la colonia actual de la mascara (xor)
        mask ^= (1 << (actual - 1));
        actual = anterior;
    }

    //invertimos la ruta para start desde A.
    reverse(ruta.begin(), ruta.end());
    //show el recorrido.
    cout << "2. Ruta de personal:" << endl;
    cout << "A";
    for (int i = 0; i < ruta.size(); i++) {
        cout << " → " << nombreColonia(ruta[i]);
    }

    //para mostrar la colonia de origen.
    cout << " → A" << endl;
    cout << "Distancia total: " << mejorCosto << endl;
}

//nuestro main
int main() {
    vector<vector<long long>> grafo;
    //leemos datos
    leerDatos(grafo);
    // para arbol de expansión minima
    prim(grafo);
    //para ruta más corta.
    viajero(grafo);
    return 0;
}
