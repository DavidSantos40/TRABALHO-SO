#include <iostream>
#include <fstream> 
#include <random>
#include <vector>
using namespace std;


void criarTamanhoMatriz(int &linha, int &coluna, ofstream &arquivo){

    cout << "Digite a linha: "<< endl;
    
    cin >> linha;

    cout << "Digite a coluna: " << endl;

    cin >> coluna;
    cout << endl;

    arquivo << linha << " " << coluna << "\n";
    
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


int main(){

    //criando um novo arquivo txt e caso já exista um novo arquivo ele só usa oq ja tem
    ofstream arquivo_matriz_1("matriz1.txt");

    int linha_matriz_1 = 0;
    int coluna_matriz_1 = 0;

    //Criando matriz1
    criarTamanhoMatriz(linha_matriz_1,coluna_matriz_1,arquivo_matriz_1);
    //arquivo_matriz_1 << linha << " " << coluna << "\n";
    criarArquivoMatriz(arquivo_matriz_1,linha_matriz_1,coluna_matriz_1);
   
    arquivo_matriz_1.close();

    cout <<"Matriz 1 criada" << endl;

    ofstream arquivo_matriz_2("matriz2.txt");

    int linha_matriz_2 = 0;
    int coluna_matriz_2 = 0;

    //criando arquivo 2
    criarTamanhoMatriz(linha_matriz_2,coluna_matriz_2, arquivo_matriz_2);

    criarArquivoMatriz(arquivo_matriz_2,linha_matriz_2,coluna_matriz_2);

    arquivo_matriz_2.close();

    cout << "Matriz 2 criada" << endl;

    return 0;
}