#include <iostream>
#include <fstream> 
#include <vector>
#include <chrono>
#include <thread> // Biblioteca essencial para usar Threads
#include <string> // Para manipular o nome do arquivo

using namespace std;


void carregarMatriz(ifstream &arquivo, vector<vector<int>> &matriz, int &linha, int &coluna) {

    for (int i = 0; i < linha; i++) {

        for (int j = 0; j < coluna; j++) {

            arquivo >> matriz[i][j]; 

        }

    }

}

