#include <iostream>
#include <vector>
#include <climits>
#include <queue>

using namespace std;

struct Aresta {
    long long int destino;
    long long int custo;
    long long int tempoDeConstrucao;
    long long int custoDeConstrucao;

    Aresta(long long int dest, long long int c, long long int t, long long int cc)
        : destino(dest), custo(c), tempoDeConstrucao(t), custoDeConstrucao(cc) {}
};

class Grafo {
public:
    long long int V;
    vector<vector<Aresta>> adj;
    long long int maiorTempoDeConstrucao = 0;

    Grafo(long long int vertices) {
        V = vertices;
        adj.resize(vertices);
    }

    void addAresta(long long int u, long long int v, long long int custo, long long int tempoDeConstrucao, long long int custoDeConstrucao) {
        adj[u].emplace_back(v, custo, tempoDeConstrucao, custoDeConstrucao);
        adj[v].emplace_back(u, custo, tempoDeConstrucao, custoDeConstrucao); // Se o grafo for não-direcionado
        maiorTempoDeConstrucao = max(maiorTempoDeConstrucao, tempoDeConstrucao);
    }


void dijkstra() {
    vector<long long int> distanciasMinimas(V, LLONG_MAX);
    vector<long long int> anoMinimo(V, 0);
    priority_queue<pair<long long int, long long int>, vector<pair<long long int, long long int>>, greater<pair<long long int, long long int>>> pq;

    distanciasMinimas[0] = 0;
    pq.push({0, 0});
    long long int anoMinimoDistancias = 0;

    while (!pq.empty()) {
        long long int u = pq.top().second;
        pq.pop();

        if (distanciasMinimas[u] == LLONG_MAX) continue;

        for (const auto& aresta : adj[u]) {
            long long int v = aresta.destino;
            long long int vDistancia = aresta.custo + distanciasMinimas[u];
            long long int vAno = aresta.tempoDeConstrucao;

            if (vDistancia < distanciasMinimas[v]) {
                distanciasMinimas[v] = vDistancia;
                pq.push({vDistancia, v});
                anoMinimo[v] = vAno;
            } else if (vDistancia == distanciasMinimas[v]) {
                if (vAno < anoMinimo[v]) {
                    pq.push({vDistancia, v});
                    anoMinimo[v] = vAno;
                }
            }
        }
    }

    for (long long int i = 0; i < V; i++) {
        cout << distanciasMinimas[i] << endl;
    }

    for (long long int i = 1; i < V; i++) {
        long long int ano = anoMinimo[i];
        if (ano > anoMinimoDistancias) anoMinimoDistancias = ano;
    }
    cout << anoMinimoDistancias << endl;
}


    long long int prim() {
        vector<long long int> pai(V, -1);
        vector<long long int> custoDeConstrucao(V, INT_MAX);
        vector<bool> mst(V, false);

        custoDeConstrucao[0] = 0;

        // Use uma fila de prioridade (heap) para armazenar os custos dos vértices.
        priority_queue<pair<long long int, long long int>, vector<pair<long long int, long long int>>, greater<pair<long long int, long long int>>> pq;
        pq.push({0, 0}); // Inicie a fila de prioridade com o vértice 0.

        while (!pq.empty()) {
            long long int u = pq.top().second;
            pq.pop();

            mst[u] = true;

            for (const auto& aresta : adj[u]) {
                long long int v = aresta.destino;
                long long int custoCC = aresta.custoDeConstrucao;

                if (!mst[v] && custoCC < custoDeConstrucao[v]) {
                    pai[v] = u;
                    custoDeConstrucao[v] = custoCC;
                    pq.push({custoCC, v}); // Adicione o vértice v à fila de prioridade.
                }
            }
        }

        long long int custoTotal = 0;
        for (long long int i = 0; i < V; i++) {
            custoTotal += custoDeConstrucao[i];
        }

        return custoTotal;
    }

int primAno() {
    vector<int> tempoDeConstrucao(V, INT_MAX);
    vector<bool> mst(V, false);

    tempoDeConstrucao[0] = 0;

    int custoTotal = 0;

    priority_queue<pair<int, int>> pq;
    pq.push({0, 0});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (mst[u]) continue;

        mst[u] = true;
        custoTotal = max(custoTotal, tempoDeConstrucao[u]);

        for (const auto& aresta : adj[u]) {
            int v = aresta.destino;
            int tempo = aresta.tempoDeConstrucao;

            if (!mst[v] && tempo < tempoDeConstrucao[v]) {
                tempoDeConstrucao[v] = tempo;
                pq.push({-tempoDeConstrucao[v], v});
            }
        }
    }

    return custoTotal;
}


private:
    long long int minCusto(vector<long long int>& distancia, vector<bool>& visitado) {
        long long int minimo = LLONG_MAX;
        long long int minimoIndice = -1;

        for (long long int v = 0; v < V; v++) {
            if (!visitado[v] && distancia[v] <= minimo) {
                minimo = distancia[v];
                minimoIndice = v;
            }
        }

        return minimoIndice;
    }

};

int main() {

    long long int vertices = 0;
    long long int arestas = 0;
    long long int verticeU = 0;
    long long int verticeV = 0;
    long long int anoDeConstrucao = 0;
    long long int distancia = 0;
    long long int custoDeConstrucao = 0;

    cin >> vertices >> arestas;

    Grafo grafo(vertices);

    for(long long int i = 0; i < arestas; i++){
        cin >> verticeU >> verticeV >> anoDeConstrucao >> distancia >> custoDeConstrucao;
        grafo.addAresta((verticeU - 1), (verticeV - 1), distancia, anoDeConstrucao, custoDeConstrucao);
    }

    grafo.dijkstra();
    cout << grafo.primAno() << endl;
    cout << grafo.prim() << endl;

    return 0;
}
