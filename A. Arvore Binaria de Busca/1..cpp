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

    No* menorNo(No* no) {
        No* atual = no;
        while (atual && atual->esq != NULL)
            atual = atual->esq;
        return atual;
    }

    No* removerRec(No* no, int valor) {
        if (no == NULL)
            return no;

        if (valor < no->valor)
            no->esq = removerRec(no->esq, valor);
        else if (valor > no->valor)
            no->dir = removerRec(no->dir, valor);
        else {
            //Caso 1 - Sem filhos:
            if (no->esq == NULL && no->dir == NULL) {
                delete no;
                return NULL;
            }
            //Caso 2 - Apenas filho a direita:
            else if (no->esq == NULL) {
                No* temp = no->dir;
                delete no;
                return temp;
            }
            //Cas 3 - apenas filho a esquerda:
            else if (no->dir == NULL) {
                No* temp = no->esq;
                delete no;
                return temp;
            }
            // Caso 4 - 2 filhos:
            No* temp = menorNo(no->dir);
            no->valor = temp->valor;
            no->dir = removerRec(no->dir, temp->valor);
        }
        return no;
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

    void remover(int valor) {
        raiz = removerRec(raiz, valor);
    }
};

int main() {
    ArvoreBinaria arv;

    int valores[] = {20, 5, 12, 36, 27, 45, 9, 2, 6, 17, 40};
    int n = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < n; i++)
        arv.inserir(valores[i]);
    
    cout << "==================================================\n";

    cout << "Arvore em ordem (inicial): ";
    arv.listarEmOrdem();

    arv.remover(9);
    cout << "Apos remover 9: ";
    arv.listarEmOrdem();

    arv.remover(5);
    cout << "Apos remover 5: ";
    arv.listarEmOrdem();

    arv.remover(20);
    cout << "Apos remover 20: ";
    arv.listarEmOrdem();
    
     cout << "==================================================";

    return 0;
}

