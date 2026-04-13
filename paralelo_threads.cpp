#include <iostream>
#include <fstream> 
#include <vector>
#include <chrono>
#include <thread> //biblioteca para uso de implementação
#include <string> 

using namespace std;


void carregarMatriz(ifstream &arquivo, vector<vector<int>> &matriz, int &linha, int &coluna) {

    for (int i = 0; i < linha; i++) {

        for (int j = 0; j < coluna; j++) {

            arquivo >> matriz[i][j]; 

        }

    }

}

void multiplicarParteMatriz(int id_thread, int inicio, int fim, const vector<vector<int>> &matriz1, const vector<vector<int>> &matriz2, int coluna_matriz_1, int coluna_matriz_2) {
    
    int quantidade_de_linhas_de_cada_thread = fim - inicio;
    
    vector<vector<int>> matriz_resultado(quantidade_de_linhas_de_cada_thread, vector<int>(coluna_matriz_2, 0));

    auto tempo_inicio = chrono::high_resolution_clock::now();

    for (int i = inicio; i < fim; i++) {

        for (int j = 0; j < coluna_matriz_2; j++) {

            for (int k = 0; k < coluna_matriz_1; k++) {

                matriz_resultado[i - inicio][j] += matriz1[i][k] * matriz2[k][j];

            }

        }

    }

    auto tempo_fim = chrono::high_resolution_clock::now();

    auto duracao = chrono::duration_cast<chrono::milliseconds>(tempo_fim - tempo_inicio).count();

    string nome_arquivo = "resultado_thread_" + to_string(id_thread) + ".txt";

    ofstream arquivo_resultado_matriz(nome_arquivo);

    arquivo_resultado_matriz << quantidade_de_linhas_de_cada_thread << " " << coluna_matriz_2 << "\n";

    for (int i = inicio; i < fim; i++) {

        for (int j = 0; j < coluna_matriz_2; j++) {
                        
            arquivo_resultado_matriz << "c" << i+1 << j+1 << " " << matriz_resultado[i - inicio][j] << "\n";

        }

    }

    arquivo_resultado_matriz << duracao << "\n";
    arquivo_resultado_matriz.close();

    cout << "Thread " << id_thread << " terminou em " << duracao << " ms" << endl;

}

int main(int argc, char* argv){








    return 0;
}
