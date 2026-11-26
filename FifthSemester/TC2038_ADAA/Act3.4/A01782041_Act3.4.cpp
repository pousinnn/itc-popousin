//Act 3.4
//Pau Cortez Balvanera | A01782041

//Proposito:
//vamos a implementar los algoritmos de Prim y Kruskal para encontrar el arbol de expansion minima 
//(mst) de un grafo no dirigido utilizando minheap, lista de adyacencia y unionfind para obtener
//el costo minimo y las aristas que forman el MST.

//importamos nuestras librerias
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>
#include <numeric>

using namespace std;

//estructura para representar una arista del grafo
//consideramos el nodo de inicio, de destino y el costo
struct Edge {
    int start;
    int end;
    long long weight;

    //vamos a usar lo del min-heap para comparar (greater) su peso
    bool operator>(const Edge& other) const {
        return weight > other.weight;
    }
};

// guardamso los resultados del peso total, la arista y confirma si se puede
struct MSTResult {
    long long totalCost;
    vector<Edge> edges;
    bool possible;
};

// para hacer el unionfind
class UnionFind {
    //guardamos el padre de los nodos y el rank 
private:
    vector<int> parent;
    vector<int> rank;
    //iniciamos los nodos
public:
    UnionFind(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        //cada nodo empieza como su propio padre
        iota(parent.begin(), parent.end(), 0);
    }

    //encuentra el representante de cada nodo
    int find(int node) {
        // condicion por si no es su propio padre
        if (parent[node] != node) {
            parent[node] = find(parent[node]);
        }
        // regresamos al que es su padre fake
        return parent[node];
    }

    //une dos conjuntos diferentes
    void unite(int a, int b) {
        //buscamos el representante de cada uno
        int rootA = find(a);
        int rootB = find(b);
        //por si ya son del mismo
        if (rootA == rootB) {
            return;
        }
        //comparamos para unir
        if (rank[rootA] < rank[rootB]) {
            parent[rootA] = rootB;
        }
        else if (rank[rootA] > rank[rootB]) {
            parent[rootB] = rootA;
        }
        else {
            //si tienen la misma los unimoss uno al otro
            parent[rootB] = rootA;

            // aumentamos al nuevo representante
            rank[rootA]++;
        }
    }
};

// para prim
MSTResult prim(int n, const vector<vector<pair<int, long long>>>& adj) {
    //si los nodos fueron agregados a lo de mst
    vector<bool> visited(n, false);
    //minheap para obtener primero la arista de menor peso
    priority_queue<Edge, vector<Edge>, greater<Edge>> minHeap;

    //iniciamos el resultado
    MSTResult result;
    result.totalCost = 0;
    result.possible = false;

    // comenzamos desde el nodo 0 (y ponemos que no hay nodo previous)
    minHeap.push({-1, 0, 0});
    //ciclo mientras existan elementos en el Min-Heap
    while (!minHeap.empty()) {
        // tomamos el elemento con menor peso
        Edge top = minHeap.top();
        //guardamos sus datos 
        int previous = top.start;
        int current = top.end;
        long long weight = top.weight;
        //eliminamos del minheap
        minHeap.pop();

        //si ya fue revisado, se ignora
        if (visited[current]) {
            continue;
        }
        //marcamos como visitado
        visited[current] = true;
        //si existe un nodo anterior se agrega
        if (previous != -1) {
            result.edges.push_back({previous, current, weight});
            //sumamos al total
            result.totalCost += weight;
        }

        //recorremos todos los vecinos del nodo actual y tenemos nodo vecino y peso
        for (const auto& neighbor : adj[current]) {
            int nextNode = neighbor.first;
            long long nextWeight = neighbor.second;
            //en caso que no, se agrega al minheap
            if (!visited[nextNode]) {
                minHeap.push({current, nextNode, nextWeight});
            }
        }
    }

    //n - 1 es para que este conectado el mst y regresamos el result
    result.possible = (result.edges.size() == (size_t)(n - 1));
    return result;
}

//para kruskal
MSTResult kruskal(int n, const vector<vector<pair<int, long long>>>& adj) {
    // vector para almacenar grafo
    vector<Edge> allEdges;
    //ciclo para recorred los nodos
    for (int i = 0; i < n; i++) {
        for (const auto& neighbor : adj[i]) {
            int nextNode = neighbor.first;
            long long weight = neighbor.second;
            // guardamos una vez porque el grafo es no dirigido
            if (i < nextNode) {
                allEdges.push_back({i, nextNode, weight});
            }
        }
    }

    //ordenamos de menor a mayor, comparando ambos
    sort(allEdges.begin(), allEdges.end(),
        [](const Edge& a, const Edge& b) {
            // Primero comparamos los pesos
            if (a.weight != b.weight) {
                return a.weight < b.weight;
            }
            //ciclos por si los pesos son iguales, comparamos el primer nodo y luego el otro
            if (a.start != b.start) {
                return a.start < b.start;
            }
            return a.end < b.end;
        }
    );

    //estructura para unionfind para detectar ciclos
    UnionFind uf(n);
    MSTResult result;
    result.totalCost = 0;
    result.possible = false;
    for (const Edge& edge : allEdges) {
        // encontrar a quien pertence cada root
        int rootA = uf.find(edge.start);
        int rootB = uf.find(edge.end);

        //si son de diferentes se agrega y suma el peso y se unen ambos
        if (rootA != rootB) {
            result.edges.push_back(edge);
            result.totalCost += edge.weight;
            uf.unite(rootA, rootB);
        }
        //para cuando lleguemos a n-1
        if (result.edges.size() == (size_t)(n - 1)) {
            break;
        }
    }
    //verify si es posible y regresamos resultado
    result.possible = (result.edges.size() == (size_t)(n - 1));
    return result;
}

//funcion principal
//para guardar los casos de prueba (nombre, cantidad y las edges)
struct TestCase {
    string name;
    int n;
    vector<Edge> edges;
};

//main: casos de prueba
int main() {
    vector<TestCase> tests = {
        // caso 1: ejemplo de la tarea
        {
            "caso 1",
            4,
            {
                {0, 1, 1},
                {0, 2, 3},
                {0, 3, 4},
                {1, 2, 2},
                {2, 3, 5}
            }
        },

        // caso 2: un solo nodo
        {
            "caso 2",
            1,
            {}
        },

        // caso 3: para grafo desconectado
        {
            "caso 3",
            5,
            {
                {0, 1, 4},
                {1, 2, 6},
                {3, 4, 2}
            }
        },

        // caso 4: normal
        {
            "caso 4",
            5,
            {
                {0, 1, 4},
                {0, 2, 2},
                {1, 2, 1},
                {1, 3, 5},
                {2, 3, 8},
                {2, 4, 10},
                {3, 4, 2}
            }
        }
    };

    //recorremos todos los casos
    for (const TestCase& test : tests) {
        cout << "\n........." << endl;
        cout << "caso: " << test.name << endl;
        cout << "valores iniciales:" << endl;
        cout << test.n << " " << test.edges.size() << endl;

        for (const Edge& edge : test.edges) {
            cout << edge.start << " " << edge.end << " " << edge.weight << endl;
        }
        cout << "\n resultado de mst:" << endl;

        //para lista de adyacencia
        vector<vector<pair<int, long long>>> adj(test.n);
        //para las edges del grafo
        for (const Edge& edge : test.edges) {
            adj[edge.start].push_back({edge.end, edge.weight});
            adj[edge.end].push_back({edge.start, edge.weight});
        }

        MSTResult primResult = prim(test.n, adj); //para prim
        MSTResult kruskalResult = kruskal(test.n, adj); //para kruskal
        // ciclo para encontraron un MST, considerando peso
        if (!primResult.possible || !kruskalResult.possible) {
            cout << "no hay un mst" << endl;
            continue;
        }
        if (primResult.totalCost != kruskalResult.totalCost) {
            cout << "Los resultados de Prim y Kruskal no coinciden" << endl;
            continue;
        }

        // ordenar de inicial a final
        sort(primResult.edges.begin(), primResult.edges.end(),
            [](const Edge& a, const Edge& b) {
                if (a.start != b.start) {
                    return a.start < b.start;
                }
                return a.end < b.end;
            }
        );

        // mostrar peso y edges
        cout << primResult.totalCost << endl;
        for (const Edge& edge : primResult.edges) {
            cout << edge.start << " " << edge.end << " " << edge.weight << endl;
        }
    }
    return 0;
}