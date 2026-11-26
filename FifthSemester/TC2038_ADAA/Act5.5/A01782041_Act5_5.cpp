// Regina Fernanda Portela Palacios - A01786698
// Paulina Cortez Balvanera - A01782041
// Actividad 5.5 Implementación A*

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <climits>
using namespace std;

int N;
vector<vector<int>> m;
vector<vector<int>> dist;
vector<vector<bool>> visitado;
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};
char dir[] = {'U', 'D', 'L', 'R'};

// Calcula la distancia Manhattan hasta el destino.
int heuristica(int r, int c)
{
    return abs(N - 1 - r) + abs(N - 1 - c);
}
struct Nodo
{
    int r, c, g, f;
    bool operator>(const Nodo &otro) const
    {
        return f > otro.f;
    }
};

// Busca el camino de menor costo utilizando A*.
int AStar()
{
    priority_queue<Nodo, vector<Nodo>, greater<Nodo>> abiertos;
    dist.assign(N, vector<int>(N, INT_MAX));
    dist[0][0] = 0;
    abiertos.push({0, 0, 0, heuristica(0, 0)});
    while (!abiertos.empty())
    {
        Nodo actual = abiertos.top();
        abiertos.pop();
        int r = actual.r;
        int c = actual.c;
        if (actual.g != dist[r][c])
            continue;
        if (r == N - 1 && c == N - 1)
            return actual.g;
        // Revisa los cuatro movimientos posibles.
        for (int i = 0; i < 4; i++)
        {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (nr >= 0 && nr < N && nc >= 0 && nc < N && m[nr][nc] == 1)
            {
                int nuevoG = actual.g + 1;
                if (nuevoG < dist[nr][nc])
                {
                    dist[nr][nc] = nuevoG;
                    abiertos.push({nr, nc, nuevoG, nuevoG + heuristica(nr, nc)});
                }
            }
        }
    }
    return -1;
}

// Imprime todos los caminos que tienen el costo mínimo.
void imprimirCaminos(int r, int c, int costo, string camino, int minimo)
{
    if (costo + heuristica(r, c) > minimo)
        return;
    if (r == N - 1 && c == N - 1)
    {
        if (costo == minimo)
            cout << camino << endl;
        return;
    }
    visitado[r][c] = true;
    for (int i = 0; i < 4; i++)
    {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (nr >= 0 && nr < N && nc >= 0 && nc < N && m[nr][nc] == 1 && !visitado[nr][nc])
        {
            imprimirCaminos(nr, nc, costo + 1, camino + dir[i], minimo);
        }
    }
    visitado[r][c] = false;
}

int main()
{
    cin >> N;
    if (N <= 0)
    {
        cout << "No hay solución" << endl;
        return 0;
    }
    m.resize(N, vector<int>(N));
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> m[i][j];
        }
    }
    if (m[0][0] == 0 || m[N - 1][N - 1] == 0)
    {
        cout << "No hay solución" << endl;
        return 0;
    }
    int minimo = AStar();
    if (minimo == -1)
    {
        cout << "No hay solución" << endl;
        return 0;
    }
    visitado.assign(N, vector<bool>(N, false));
    imprimirCaminos(0, 0, 0, "", minimo);
    return 0;
}

// Complejidad computacional: O(N^2)
// Casos de prueba:
/*
Caso 1:
4
1 0 0 0
1 1 0 1
1 1 0 0
0 1 1 1

Caso 2:
3
1 1 1
1 1 1
1 1 1

Caso 3:
4
1 0 0 0
0 1 0 0
0 0 1 0
0 0 0 1

Caso 4:
5
1 1 0 0 0
0 1 1 1 0
0 0 0 1 0
0 0 0 1 1
0 0 0 0 1
*/