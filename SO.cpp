#include <iostream>
#include <fstream> 
#include <random>
#include <chrono>
#include <thread>

using namespace std;



void criarTamanhoMatriz(int* linha, int* coluna){

    int linhaMatriz;
    int colunaMatriz;

    cout << "Digite a linha: "<< endl;
    
    cin >> linhaMatriz;

    *linha = linhaMatriz;

    cout << "Digite a coluna: " << endl;
    cin >> colunaMatriz;

    *coluna = colunaMatriz;
    
}


void criarArquivoMatriz(ofstream &arquivo, int &linha, int &coluna){

    for (int i = 0; i < linha; i++) {

        for (int j = 0; j < coluna; j++) {

            int numeroAleatorioColuna = rand() % 100;
            arquivo << numeroAleatorioColuna << " ";

        }

        arquivo << "\n";
    }

}


void carregarMatriz(ifstream &arquivo, vector<vector<int>> &matriz, int &linha, int &coluna) {

    for (int i = 0; i < linha; i++) {

        for (int j = 0; j < coluna; j++) {

            arquivo >> matriz[i][j]; 

        }

    }
}


void multiplicarMatriz(vector<vector<int>> &matriz1, vector<vector<int>> &matriz2, int linha_matriz_1, int coluna_matriz_1, int linha_matriz_2, int coluna_matriz_2) {
    
    // 1. IMPORTANTE: Criar a matriz com o tamanho correto e zerada
    vector<vector<int>> matriz_resultado(linha_matriz_1, vector<int>(coluna_matriz_2, 0));

    
    auto inicio = chrono::high_resolution_clock::now();

    
    for (int i = 0; i < linha_matriz_1; i++) {

        for (int j = 0; j < coluna_matriz_2; j++) {

            for (int k = 0; k < coluna_matriz_1; k++) {

                matriz_resultado[i][j] += matriz1[i][k] * matriz2[k][j];

            }

        }

    }

    
    auto fim = chrono::high_resolution_clock::now();
    
    auto duracao = chrono::duration_cast<chrono::milliseconds>(fim - inicio).count();

    ofstream arquivo_resultado_matriz("resultado_multiplicação_matriz.txt");

    arquivo_resultado_matriz << linha_matriz_1 << " " << coluna_matriz_2 << "\n";

    for (int i = 0; i < linha_matriz_1; i++) {

        for (int j = 0; j < coluna_matriz_2; j++) {
           
            arquivo_resultado_matriz << "c" << i+1 << j+1 << " " << matriz_resultado[i][j] << "\n";

        }
        //animacaoCalculando();
    }
    
    arquivo_resultado_matriz << duracao << "\n";

    arquivo_resultado_matriz.close();

    cout << "Multiplicação feita\nTempo em ms: " << duracao << " ms" << endl;
}

int main() {


    //criando um novo arquivo txt e caso já exista um novo arquivo ele só usa oq ja tem
    ofstream arquivo_matriz_1("matriz1.txt");

    int linha_matriz_1 = 0;
    int coluna_matriz_1 = 0;

    //Criando matriz1
    criarTamanhoMatriz(&linha_matriz_1,&coluna_matriz_1);
    //arquivo_matriz_1 << linha << " " << coluna << "\n";
    criarArquivoMatriz(arquivo_matriz_1,linha_matriz_1,coluna_matriz_1);
   
    arquivo_matriz_1.close();

    cout <<"Matriz 1 criada" << endl;

    vector<vector<int>> matriz_1(linha_matriz_1, vector<int>(coluna_matriz_1));


    ifstream arquivo_leitura_matriz1("matriz1.txt");

    carregarMatriz(arquivo_leitura_matriz1,matriz_1,linha_matriz_1,coluna_matriz_1);


    ofstream arquivo_matriz_2("matriz2.txt");

    int linha_matriz_2 = 0;
    int coluna_matriz_2 = 0;

    //criando arquivo 2
    criarTamanhoMatriz(&linha_matriz_2,&coluna_matriz_2);

    criarArquivoMatriz(arquivo_matriz_2,linha_matriz_2,coluna_matriz_2);

    arquivo_matriz_2.close();

    cout << "Matriz 2 criada" << endl;
    //matriz com tamanho dinamico
    vector<vector<int>> matriz_2(linha_matriz_2, vector<int>(coluna_matriz_2));

    ifstream arquivo_leitura_matriz2("matriz2.txt");

    carregarMatriz(arquivo_leitura_matriz2,matriz_2,linha_matriz_2,coluna_matriz_2);

    multiplicarMatriz(matriz_1,matriz_2,linha_matriz_1,coluna_matriz_1,linha_matriz_2,coluna_matriz_2);

    return 0;
}