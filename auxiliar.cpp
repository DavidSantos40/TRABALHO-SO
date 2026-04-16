#include <iostream>
#include <fstream> 
#include <random>
#include <vector>
using namespace std;


void criarTamanhoMatriz(int &linha, int &coluna, ofstream &arquivo, int arg_Linha, int arg_Coluna) {
    // Se os argumentos forem 0, significa que o usuário não passou nada no terminal
    if (arg_Linha == 0) {

        cout << "Digite a linha: ";
        cin >> linha;

        cout << "Digite a coluna: ";
        cin >> coluna;
    } else {

        linha = arg_Linha;

        coluna = arg_Coluna;
    }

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


int main(int argc, char *argv[]){

    int l1 = 0, c1 = 0, l2 = 0, c2 = 0;
    int arg_linha_matriz_1 = 0, arg_coluna_matriz_1 = 0, arg_linha_matriz_2 = 0, arg_coluna_matriz_2 = 0; // Auxiliares para o modo automático

    if (argc == 5) {
        arg_linha_matriz_1 = stoi(argv[1]);
        arg_coluna_matriz_1 = stoi(argv[2]);
        
        arg_linha_matriz_2 = stoi(argv[3]); arg_coluna_matriz_2 = stoi(argv[4]);
    }

    //criando um novo arquivo txt e caso já exista um novo arquivo ele só usa oq ja tem
    ofstream arquivo_matriz_1("matriz1.txt");

    int linha_matriz_1 = 0;
    int coluna_matriz_1 = 0;

    //Criando matriz1
    criarTamanhoMatriz(linha_matriz_1,coluna_matriz_1,arquivo_matriz_1,arg_linha_matriz_1,arg_coluna_matriz_1);
    //arquivo_matriz_1 << linha << " " << coluna << "\n";
    criarArquivoMatriz(arquivo_matriz_1,linha_matriz_1,coluna_matriz_1);
   
    arquivo_matriz_1.close();

    cout <<"Matriz 1 criada" << endl;

    ofstream arquivo_matriz_2("matriz2.txt");

    int linha_matriz_2 = 0;
    int coluna_matriz_2 = 0;

    //criando arquivo 2
    criarTamanhoMatriz(linha_matriz_2,coluna_matriz_2, arquivo_matriz_2,arg_linha_matriz_2,arg_coluna_matriz_2);

    criarArquivoMatriz(arquivo_matriz_2,linha_matriz_2,coluna_matriz_2);

    arquivo_matriz_2.close();

    cout << "Matriz 2 criada" << endl;

    return 0;
}