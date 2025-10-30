#include <iostream>
using namespace std;

class No {
public:
    int valor;
    int cont;     // contador de ocorrencias
    No* esq;
    No* dir;

    No(int v) {
        valor = v;
        cont = 1;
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
        else
            no->cont++; 

        return no;
    }

    No* menorNo(No* no) {
        while (no && no->esq != NULL)
            no = no->esq;
        return no;
    }

    No* removerRec(No* no, int valor) {
        if (no == NULL)
            return NULL;

        if (valor < no->valor)
            no->esq = removerRec(no->esq, valor);
        else if (valor > no->valor)
            no->dir = removerRec(no->dir, valor);
        else {
            if (no->cont > 1) {
                no->cont--; 
                return no;
            }

            if (no->esq == NULL) {
                No* temp = no->dir;
                delete no;
                return temp;
            } else if (no->dir == NULL) {
                No* temp = no->esq;
                delete no;
                return temp;
            }
  
            No* temp = menorNo(no->dir);
            no->valor = temp->valor;
            no->cont = temp->cont;
            temp->cont = 1;
            no->dir = removerRec(no->dir, temp->valor);
        }
        return no;
    }

    void listarRec(No* no) {
        if (no != NULL) {
            listarRec(no->esq);
            cout << no->valor << "(" << no->cont << ") ";
            listarRec(no->dir);
        }
    }

public:
    ArvoreBinaria() {
        raiz = NULL;
    }

    void inserir(int valor) {
        raiz = inserirRec(raiz, valor);
    }

    void remover(int valor) {
        raiz = removerRec(raiz, valor);
    }

    void listarEmOrdem() {
        listarRec(raiz);
        cout << endl;
    }
};

int main() {
    ArvoreBinaria arv;

    int valores[] = {10, 5, 15, 10, 20, 5, 10, 15};
    int n = sizeof(valores) / sizeof(valores[0]);
    
     cout << "=================================\n";

    for (int i = 0; i < n; i++)
        arv.inserir(valores[i]);
        

    cout << "Arvore com contadores: ";
    arv.listarEmOrdem(); 

    arv.remover(10); 
    arv.remover(5);  

    cout << "Apos remover 10 e 5 (uma ocorrência cada): ";
    arv.listarEmOrdem(); 

    arv.remover(10); 
    arv.remover(10); 
    cout << "Apos remover todas as ocorrências de 10: ";
    arv.listarEmOrdem(); 

 cout << "=================================\n";
    return 0;
}

