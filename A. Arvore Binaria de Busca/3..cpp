#include <iostream>
#include <string>
#include <vector>
using namespace std;

class No {
public:
    string nome;
    char sexo;
    int idade;
    float peso;
    No* esq;
    No* dir;

    No(string n, char s, int i, float p) {
        nome = n;
        sexo = s;
        idade = i;
        peso = p;
        esq = dir = NULL;
    }
};

class ArvoreBinaria {
private:
    No* raiz;

    No* inserirRec(No* no, string nome, char sexo, int idade, float peso) {
        if (no == NULL)
            return new No(nome, sexo, idade, peso);

        if (nome < no->nome)
            no->esq = inserirRec(no->esq, nome, sexo, idade, peso);
        else if (nome > no->nome)
            no->dir = inserirRec(no->dir, nome, sexo, idade, peso);

        return no;
    }

    void gerarListasRec(No* no, vector<string>& homens, vector<string>& mulheres) {
        if (no != NULL) {
            gerarListasRec(no->esq, homens, mulheres);

            if (no->sexo == 'M' || no->sexo == 'm')
                homens.push_back(no->nome);
            else if (no->sexo == 'F' || no->sexo == 'f')
                mulheres.push_back(no->nome);

            gerarListasRec(no->dir, homens, mulheres);
        }
    }

public:
    ArvoreBinaria() {
        raiz = NULL;
    }

    void inserir(string nome, char sexo, int idade, float peso) {
        raiz = inserirRec(raiz, nome, sexo, idade, peso);
    }

    void gerarListas(vector<string>& homens, vector<string>& mulheres) {
        gerarListasRec(raiz, homens, mulheres);
    }

    void listarEmOrdem() {
        listarRec(raiz);
        cout << endl;
    }

private:
    void listarRec(No* no) {
        if (no != NULL) {
            listarRec(no->esq);
            cout << no->nome << " (" << no->sexo << ") ";
            listarRec(no->dir);
        }
    }
};

int main() {
    ArvoreBinaria arv;

    arv.inserir("Carlos", 'M', 25, 70.5);
    arv.inserir("Amanda", 'F', 22, 58.2);
    arv.inserir("Bruno", 'M', 30, 80.1);
    arv.inserir("Fernanda", 'F', 27, 65.0);
    arv.inserir("Daniel", 'M', 35, 75.3);
    arv.inserir("Eduarda", 'F', 21, 54.7);
    
         cout << "=================================\n";

    cout << "arvore em ordem (por nome): ";
    arv.listarEmOrdem();
    cout << endl << endl;

    //geração das listas
    vector<string> homens;
    vector<string> mulheres;

    arv.gerarListas(homens, mulheres);


   cout << "Lista de Homens (M): ";
for (int i = 0; i < homens.size(); i++)
    cout << homens[i] << " ";
cout << endl;

cout << "Lista de Mulheres (F): ";
for (int i = 0; i < mulheres.size(); i++)
    cout << mulheres[i] << " ";
cout << endl;

    
         cout << "=================================\n";

    return 0;
}

