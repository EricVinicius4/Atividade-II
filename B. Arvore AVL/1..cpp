#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <cstdlib>

using namespace std;

class No {
public:
    string nome;
    char sexo;
    int idade;
    float peso;
    int altura;
    No* esq;
    No* dir;

    No(string n, char s, int i, float p) {
        nome = n;
        sexo = s;
        idade = i;
        peso = p;
        altura = 1; 
        esq = dir = NULL;
    }
};

class ArvoreAVL {
private:
    No* raiz;

    int altura(No* no) {
        if (no == NULL)
            return 0;
        return no->altura;
    }

    int fatorBalanceamento(No* no) {
        if (no == NULL)
            return 0;
        return altura(no->esq) - altura(no->dir);
    }

    void atualizarAltura(No* no) {
        no->altura = 1 + max(altura(no->esq), altura(no->dir));
    }

    No* rotacaoDireita(No* y) {
        No* x = y->esq;
        No* T2 = x->dir;

        x->dir = y;
        y->esq = T2;

        atualizarAltura(y);
        atualizarAltura(x);

        return x;
    }

    No* rotacaoEsquerda(No* x) {
        No* y = x->dir;
        No* T2 = y->esq;

        y->esq = x;
        x->dir = T2;

        atualizarAltura(x);
        atualizarAltura(y);

        return y;
    }

    No* balancear(No* no, const string& nome) {
        atualizarAltura(no);

        int bal = fatorBalanceamento(no);

        if (bal > 1 && nome < no->esq->nome)
            return rotacaoDireita(no);

        if (bal < -1 && nome > no->dir->nome)
            return rotacaoEsquerda(no);

        if (bal > 1 && nome > no->esq->nome) {
            no->esq = rotacaoEsquerda(no->esq);
            return rotacaoDireita(no);
        }

        if (bal < -1 && nome < no->dir->nome) {
            no->dir = rotacaoDireita(no->dir);
            return rotacaoEsquerda(no);
        }

        return no;
    }

    No* inserirRec(No* no, string nome, char sexo, int idade, float peso) {
        if (no == NULL)
            return new No(nome, sexo, idade, peso);

        if (nome < no->nome)
            no->esq = inserirRec(no->esq, nome, sexo, idade, peso);
        else if (nome > no->nome)
            no->dir = inserirRec(no->dir, nome, sexo, idade, peso);
        else
            return no; 

        return balancear(no, nome);
    }

    No* valorMinimoNo(No* no) {
        No* atual = no;
        while (atual->esq != NULL)
            atual = atual->esq;
        return atual;
    }

    No* removerRec(No* no, const string& nome) {
        if (no == NULL)
            return no;

        if (nome < no->nome)
            no->esq = removerRec(no->esq, nome);
        else if (nome > no->nome)
            no->dir = removerRec(no->dir, nome);
        else {
            if ((no->esq == NULL) || (no->dir == NULL)) {
                No* temp = no->esq ? no->esq : no->dir;

                if (temp == NULL) {
                    temp = no;
                    no = NULL;
                }
                else 
                    *no = *temp; 
                delete temp;
            }
            else {
                No* temp = valorMinimoNo(no->dir);

                no->nome = temp->nome;
                no->sexo = temp->sexo;
                no->idade = temp->idade;
                no->peso = temp->peso;

                no->dir = removerRec(no->dir, temp->nome);
            }
        }

        if (no == NULL)
            return no;

        return balancear(no, nome);
    }

    void listarRec(No* no) {
        if (no != NULL) {
            listarRec(no->esq);
            cout << "Nome: " << no->nome << ", Sexo: " << no->sexo
                 << ", Idade: " << no->idade << ", Peso: " << no->peso << endl;
            listarRec(no->dir);
        }
    }

    No* consultarRec(No* no, const string& nome) {
        if (no == NULL || no->nome == nome)
            return no;

        if (nome < no->nome)
            return consultarRec(no->esq, nome);
        else
            return consultarRec(no->dir, nome);
    }

public:
    ArvoreAVL() {
        raiz = NULL;
    }

    void inserir(string nome, char sexo, int idade, float peso) {
        raiz = inserirRec(raiz, nome, sexo, idade, peso);
    }

    void listarEmOrdem() {
        if (raiz == NULL) {
            cout << "A arvore esta vazia." << endl;
            return;
        }
        cout << "--- Listagem In-Order (Ordenada por NOME) ---" << endl;
        listarRec(raiz);
        cout << "--------------------------------------------" << endl;
    }

    void remover(const string& nome) {
        No* antes = consultarRec(raiz, nome);
        raiz = removerRec(raiz, nome);
        if (antes != NULL && consultarRec(raiz, nome) == antes) {
            cout << "Erro na remocao." << endl;
        } else if (antes != NULL) {
            cout << "No '" << nome << "' removido com sucesso." << endl;
        } else {
            cout << "No '" << nome << "' nao encontrado." << endl;
        }
    }

    void consultar(const string& nome) {
        No* resultado = consultarRec(raiz, nome);
        if (resultado != NULL) {
            cout << "No encontrado:" << endl;
            cout << "Nome: " << resultado->nome << ", Sexo: " << resultado->sexo
                 << ", Idade: " << resultado->idade << ", Peso: " << resultado->peso << endl;
        } else {
            cout << "No '" << nome << "' nao encontrado." << endl;
        }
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

    void gerarListas(vector<string>& homens, vector<string>& mulheres) {
        homens.clear();
        mulheres.clear();
        gerarListasRec(raiz, homens, mulheres);
    }

};

void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void menu(ArvoreAVL& arv) {
    int opcao;
    string nome;
    char sexo;
    int idade;
    float peso;
    vector<string> homens;
    vector<string> mulheres;

    do {
        limparTela();
        cout << "=================================" << endl;
        cout << "      MENU - ARVORE AVL (NOME)   " << endl;
        cout << "=================================" << endl;
        cout << "1. Inserir No (F1)" << endl;
        cout << "2. Listar Todos (F2)" << endl;
        cout << "3. Remover No (F3)" << endl;
        cout << "4. Consultar No (F4)" << endl;
        cout << "5. Gerar Listas (Item 3 Original)" << endl;
        cout << "0. Sair" << endl;
        cout << "=================================" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;
        
        cin.ignore(1000, '\n'); 

        limparTela();

        switch (opcao) {
            case 1:
                cout << "=================================" << endl;
                cout << "         INSERCAO DE NO          " << endl;
                cout << "=================================" << endl;
                cout << "Nome: ";
                getline(cin, nome);
                cout << "Sexo (M/F): ";
                cin >> sexo;
                cout << "Idade: ";
                cin >> idade;
                cout << "Peso: ";
                cin >> peso;
                arv.inserir(nome, sexo, idade, peso);
                cout << "No inserido/atualizado (AVL balanceada)." << endl;
                break;
            case 2:
                cout << "=================================" << endl;
                cout << "          LISTAGEM (F2)          " << endl;
                cout << "=================================" << endl;
                arv.listarEmOrdem();
                break;
            case 3:
                cout << "=================================" << endl;
                cout << "           REMOCAO (F3)          " << endl;
                cout << "=================================" << endl;
                cout << "Nome a remover: ";
                getline(cin, nome);
                arv.remover(nome);
                break;
            case 4:
                cout << "=================================" << endl;
                cout << "          CONSULTA (F4)          " << endl;
                cout << "=================================" << endl;
                cout << "Nome a consultar: ";
                getline(cin, nome);
                arv.consultar(nome);
                break;
            case 5:
                cout << "=================================" << endl;
                cout << "        GERACAO DE LISTAS        " << endl;
                cout << "=================================" << endl;
                arv.gerarListas(homens, mulheres);
                
                cout << "Lista de Homens (M): ";
                for (size_t i = 0; i < homens.size(); i++)
                    cout << homens[i] << " ";
                cout << endl;

                cout << "Lista de Mulheres (F): ";
                for (size_t i = 0; i < mulheres.size(); i++)
                    cout << mulheres[i] << " ";
                cout << endl;
                break;
            case 0:
                cout << "Saindo do programa." << endl;
                break;
            default:
                cout << "Opcao invalida. Tente novamente." << endl;
        }

        if (opcao != 0) {
            cout << endl << "Pressione ENTER para continuar...";
            cin.ignore();
        }

    } while (opcao != 0);
}

int main() {
    ArvoreAVL arv;

   
    cout << "=================================" << endl;

    cout << "=================================" << endl;
    cout << "arvore em ordem (por nome): " << endl;
    arv.listarEmOrdem();
    cout << "=================================" << endl;

    vector<string> homens;
    vector<string> mulheres;
    arv.gerarListas(homens, mulheres);

    cout << "=================================" << endl;
    cout << "Lista de Homens (M): ";
    for (size_t i = 0; i < homens.size(); i++)
        cout << homens[i] << " ";
    cout << endl;

    cout << "Lista de Mulheres (F): ";
    for (size_t i = 0; i < mulheres.size(); i++)
        cout << mulheres[i] << " ";
    cout << endl;
    cout << "=================================" << endl;

    cout << endl << "Pressione ENTER para acessar o Menu de Opcoes...";
    cin.ignore();
    menu(arv);

    return 0;
}
