#include <iostream>
using namespace std;

class No {
public:
    int valor;
    No* esq;
    No* dir;

    No(int v) {
        valor = v;
        esq = dir = NULL;
    }
};

class ArvoreBinaria {
private:
    No* raiz;

    No* inserirRec(No* no, int valor) {
        if (no == NULL)
            return new No(valor);

        if (valor < no->valor)
            no->esq = inserirRec(no->esq, valor);
        else if (valor > no->valor)
            no->dir = inserirRec(no->dir, valor);

        return no;
    }

    bool cheiaRec(No* no) {
        if (no == NULL)
            return true;
        if ((no->esq == NULL && no->dir != NULL) || (no->esq != NULL && no->dir == NULL))
            return false;
        return cheiaRec(no->esq) && cheiaRec(no->dir);
    }

public:
    ArvoreBinaria() {
        raiz = NULL;
    }

    void inserir(int valor) {
        raiz = inserirRec(raiz, valor);
    }

    bool estaCheia() {
        return cheiaRec(raiz);
    }

    void listarEmOrdem() {
        listarRec(raiz);
        cout << endl;
    }

private:
    void listarRec(No* no) {
        if (no != NULL) {
            listarRec(no->esq);
            cout << no->valor << " ";
            listarRec(no->dir);
        }
    }
};

int main() {
    ArvoreBinaria arv;
    int n, valor;
    
      cout << "=================================\n";

    cout << "Quantos valores deseja inserir? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Digite o valor " << i + 1 << ": ";
        cin >> valor;
        arv.inserir(valor);
    }

    cout << "Arvore em ordem: ";
    arv.listarEmOrdem();

    if (arv.estaCheia())
        cout << "A arvore esta cheia." << endl;
    else
        cout << "A arvore NAO esta cheia." << endl;
        
          cout << "=================================\n";

    return 0;
}

