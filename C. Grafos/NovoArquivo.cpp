#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

#define INF 99999
#define vertex int

class Graph {
private:
    int V;
    int A;
    vector<vector<int> > adj;
    vector<vector<int> > dist;
    vector<int> grau;

public:
    Graph() {
        V = 0;
        A = 0;
    }

    void carregarDoArquivo(string nomeArquivo) {
        ifstream arquivo(nomeArquivo.c_str());
        if (!arquivo) {
            cout << "Erro ao abrir o arquivo." << endl;
            return;
        }
        arquivo >> V;
        adj.assign(V, vector<int>(V, 0));
        grau.assign(V, 0);
        int u, v, peso;
        while (arquivo >> u >> v >> peso) {
            if (u >= 0 && u < V && v >= 0 && v < V) {
                adj[u][v] = peso;
                grau[u]++;
                A++;
            }
        }
        arquivo.close();
        cout << "Grafo carregado com sucesso!" << endl;
    }

    void inserirAresta(int u, int v, int peso) {
        if (V == 0) {
            cout << "Grafo nao inicializado. Carregue um arquivo primeiro." << endl;
            return;
        }
        if (u < 0 || v < 0 || u >= V || v >= V) {
            cout << "Indice de vertice invalido." << endl;
            return;
        }
        if (adj[u][v] == 0) {
            adj[u][v] = peso;
            grau[u]++;
            A++;
        } else {
            adj[u][v] = peso;
        }
    }

    void removerAresta(int u, int v) {
        if (V == 0) {
            cout << "Grafo nao inicializado. Carregue um arquivo primeiro." << endl;
            return;
        }
        if (u < 0 || v < 0 || u >= V || v >= V) {
            cout << "Indice de vertice invalido." << endl;
            return;
        }
        if (adj[u][v] != 0) {
            adj[u][v] = 0;
            grau[u]--;
            A--;
        } else {
            cout << "Aresta nao existe." << endl;
        }
    }

    void listarGrafo() {
        if (V == 0) {
            cout << "Grafo vazio." << endl;
            return;
        }
        cout << "\nMatriz de adjacencia:\n";
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++)
                cout << adj[i][j] << " ";
            cout << endl;
        }
        cout << "\nGrau dos vertices:\n";
        for (int i = 0; i < V; i++)
            cout << "Vertice " << i << ": " << grau[i] << endl;
    }

    void floydWarshall() {
        if (V == 0) {
            cout << "Grafo vazio." << endl;
            return;
        }
        dist = adj;
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (i != j && dist[i][j] == 0)
                    dist[i][j] = INF;

        for (int k = 0; k < V; k++)
            for (int i = 0; i < V; i++)
                for (int j = 0; j < V; j++)
                    if (dist[i][k] + dist[k][j] < dist[i][j])
                        dist[i][j] = dist[i][k] + dist[k][j];

        cout << "\nMatriz de distancias (Floyd-Warshall):\n";
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][j] == INF)
                    cout << "INF ";
                else
                    cout << dist[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    Graph g;
    int opcao;
    string arquivo;
    int u, v, peso;

    do {
        cout << "\n--- MENU GRAFO ---" << endl;
        cout << "1. Carregar grafo do arquivo" << endl;
        cout << "2. Inserir aresta" << endl;
        cout << "3. Remover aresta" << endl;
        cout << "4. Listar grafo" << endl;
        cout << "5. Executar Floyd-Warshall" << endl;
        cout << "6. Sair" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1:
                cout << "Nome do arquivo: ";
                cin >> arquivo;
                g.carregarDoArquivo(arquivo);
                break;
            case 2:
                cout << "Vertice origem: ";
                cin >> u;
                cout << "Vertice destino: ";
                cin >> v;
                cout << "Peso: ";
                cin >> peso;
                g.inserirAresta(u, v, peso);
                break;
            case 3:
                cout << "Vertice origem: ";
                cin >> u;
                cout << "Vertice destino: ";
                cin >> v;
                g.removerAresta(u, v);
                break;
            case 4:
                g.listarGrafo();
                break;
            case 5:
                g.floydWarshall();
                break;
            case 6:
                cout << "Encerrando o programa..." << endl;
                break;
            default:
                cout << "Opcao invalida!" << endl;
        }
    } while (opcao != 6);

    return 0;
}