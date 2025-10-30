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

    void listarRec(No* no) {
        if (no != NULL) {
            listarRec(no->esq);
            cout << no->valor << " ";
            listarRec(no->dir);
        }
    }

    //funcao recursiva que encontra o maior valor
    int maiorValorRec(No* no) {
        if (no == NULL)
            return -1; // valor simbólico para árvore vazia

        //caso base: se não tem filhos pra direita, este é o maior
        if (no->dir == NULL)
            return no->valor;

        //Caso recursivo: avança para a direita
        return maiorValorRec(no->dir);
    }

public:
    ArvoreBinaria() {
        raiz = NULL;
    }

    void inserir(int valor) {
        raiz = inserirRec(raiz, valor);
    }

    void listarEmOrdem() {
        listarRec(raiz);
        cout << endl;
    }

    int maiorValor() {
        if (raiz == NULL) {
            cout << "arvore vazia!" << endl;
            return -1;
        }
        return maiorValorRec(raiz);
    }
};

int main() {
    ArvoreBinaria arv;
    int valores[] = {20, 5, 12, 36, 27, 45, 9, 2, 6, 17, 40};
    int n = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < n; i++)
        arv.inserir(valores[i]);
        
        cout << "=================================\n";

    cout << "arvore em ordem: ";
    arv.listarEmOrdem();

    int maior = arv.maiorValor();
    cout << "Maior valor da arvore: " << maior << endl;
    
     cout << "=================================\n";

    return 0;
}

