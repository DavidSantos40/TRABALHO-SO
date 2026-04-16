#include <iostream>
#include <fstream> 
#include <vector>
#include <chrono>
#include <thread> 
#include <string> 

using namespace std;

// Função responsável por carregar os dados do arquivo txt para a matriz;
// Neste caso passo as variáveis por referência para evitar cópias desnecessárias e poupar memória RAM;
// Isso faz com que a matriz original seja preenchida diretamente e sem copias;
void carregarMatriz(ifstream &arquivo_, vector<vector<int>> &matriz_, int &linha_, int &coluna_) {

    // Laço para iterar sobre a quantidade de linhas da matriz;
    for (int i_ = 0; i_ < linha_; i_++) {

        // Laço para iterar sobre a quantidade de colunas da matriz;
        // Isso faz com que cada elemento da linha seja lido sequencialmente;
        for (int j_ = 0; j_ < coluna_; j_++) {

            // Lê o próximo número inteiro do arquivo e injeta na matriz bidimensional;
            arquivo_ >> matriz_[i_][j_]; 

        }

    }

}

// Função base que será executada por cada thread individualmente para calcular uma fatia da matriz de resultado;
// Neste caso, cada thread foca exclusivamente nas linhas delimitadas entre inicio e fim;
// Isso faz com que o processamento paralelo ocorra sem colisões de escrita em endereços iguais de memória;
void multiplicarParteMatriz(int id_thread_, int inicio_, int fim_, const vector<vector<int>> &matriz1_, const vector<vector<int>> &matriz2_, int coluna_matriz_1_, int coluna_matriz_2_) {
    
    // Calcula o escopo de trabalho específico para esta thread;
    int quantidade_de_linhas_de_cada_thread_ = fim_ - inicio_;
    
    // Instancia uma matriz resultado local para guardar os produtos apenas desta thread;
    // Neste caso a matriz já é iniciada contendo o valor zero em todas as posições;
    vector<vector<int>> matriz_resultado_(quantidade_de_linhas_de_cada_thread_, vector<int>(coluna_matriz_2_, 0));

    // Tempo de inicio para medir o tempo exato em que a thread começou a ser executada;
    auto tempo_inicio_ = chrono::high_resolution_clock::now();

    for (int i_ = inicio_; i_ < fim_; i_++) {

        for (int j_ = 0; j_ < coluna_matriz_2_; j_++) {

            // Neste caso, k itera sobre as colunas da matriz 1 e as linhas da matriz 2;
            for (int k_ = 0; k_ < coluna_matriz_1_; k_++) {

                // Produto escalar sendo somado e injetado na posição apropriada;
                // Isso faz com que a matemática da multiplicação linear seja completada;
                matriz_resultado_[i_ - inicio_][j_] += matriz1_[i_][k_] * matriz2_[k_][j_];

            }

        }

    }

    // Tempo de fim para medir o término do fim da thread;
    auto tempo_fim_ = chrono::high_resolution_clock::now();

    // Duração total da medição do tempo;
    auto duracao_ = chrono::duration_cast<chrono::milliseconds>(tempo_fim_ - tempo_inicio_).count();

    // Criação do arquivo resultado da thread executada;
    string nome_arquivo_ = "resultado_thread_" + to_string(id_thread_) + ".txt";

    ofstream arquivo_resultado_matriz_(nome_arquivo_);

    // Grava o cabeçalho das dimensões dessa fatia processada;
    arquivo_resultado_matriz_ << quantidade_de_linhas_de_cada_thread_ << " " << coluna_matriz_2_ << "\n";

    for (int i_ = inicio_; i_ < fim_; i_++) {

        for (int j_ = 0; j_ < coluna_matriz_2_; j_++) {
                        
            // Escrevendo o c[linha][coluna] com indice comecando em 1;
            // Neste caso, eu somo +1 no i e no j so pra formatar a saida pro txt;
            // Maneira que foi exigida;
            arquivo_resultado_matriz_ << "c" << i_+1 << j_+1 << " " << matriz_resultado_[i_ - inicio_][j_] << "\n";

        }

    }

    // Gravando o tempo total na ultima linha do arquivo e fechando ele;
    arquivo_resultado_matriz_ << duracao_ << "\n";
    
    // Fecha de forma correta o arquivo;
    arquivo_resultado_matriz_.close();

    cout << "Thread " << id_thread_ << " terminou em " << duracao_ << " ms" << endl;

}

// Parametro argc e argv para leitura de linha de comando;
int main(int argc_, char* argv_[]){

    // Captação das configurações inseridas no terminal pelo usuário ou shell script;
    // Isso faz com que as referências para os txt e a quantidade desejada fiquem acessíveis;
    string nome_arquivo_1_ = argv_[1];
    string nome_arquivo_2_ = argv_[2];
    int numero_threads_ = stoi(argv_[3]); 

    ifstream arquivo_matriz1_(nome_arquivo_1_);

    int linha_matriz_1_, coluna_matriz_1_;

    // Captura inicial e rápida das dimensões de linha e coluna pelo cabeçalho do arquivo;
    arquivo_matriz1_ >> linha_matriz_1_ >> coluna_matriz_1_;

    // Vetor da matriz primaria;
    vector<vector<int>> matriz_1_(linha_matriz_1_, vector<int>(coluna_matriz_1_));

    carregarMatriz(arquivo_matriz1_, matriz_1_, linha_matriz_1_, coluna_matriz_1_);

    arquivo_matriz1_.close();

    // Início espelhado da operação de leitura para a segunda matriz necessária;
    // Neste caso, o mesmo protocolo de captura de linha matriz 2 e coluna matriz 2 se aplica;
    ifstream arquivo_matriz2_(nome_arquivo_2_);

    int linha_matriz_2_, coluna_matriz_2_;

    arquivo_matriz2_ >> linha_matriz_2_ >> coluna_matriz_2_;

    // Isso faz com que as estruturas possuam o mesmo modelo flexível e limpo do framework C++ STL;
    vector<vector<int>> matriz_2_(linha_matriz_2_, vector<int>(coluna_matriz_2_));

    carregarMatriz(arquivo_matriz2_, matriz_2_, linha_matriz_2_, coluna_matriz_2_);

    arquivo_matriz2_.close();

    // Inicialização da lista que servirá de gerenciadora global dos ponteiros das threads em execução;
    vector<thread> lista_de_threads_;
    
    // Divisão pelo número de threads solicitadas;
    int linhas_por_thread_ = linha_matriz_1_ / numero_threads_;

    // Iterador que fará a geração e o despacho individual das fatias de contexto;
    for (int id_ = 0; id_ < numero_threads_; id_++) {
        
        // Define em que linha do vector de memória essa thread começará a ler;
        int inicio_ = id_ * linhas_por_thread_;
        int fim_;

        // Avaliação condicional para remediar resto de divisões imperfeitas em matrizes ímpares ou desiguais;
        // Neste caso, se a thread engatilhada for a última da fila ela assume a sobra restante total;
        if (id_ == numero_threads_ - 1) {

            fim_ = linha_matriz_1_;

        } else {

            fim_ = (id_ + 1) * linhas_por_thread_;

        }
        
        // Isso faz com que não haja colapso e esgotamento da memória por cópias excessivas;
        lista_de_threads_.push_back(thread(multiplicarParteMatriz, id_, inicio_, fim_, ref(matriz_1_), ref(matriz_2_), coluna_matriz_1_, coluna_matriz_2_));

    }

    
    // Neste caso, a linha 191 impede que o main process final abort e mate os procesos filhas;
    for (int id_ = 0; id_ < numero_threads_; id_++) {
        
        lista_de_threads_[id_].join(); 

    }

    
    cout << "Threads finalizados." << endl;

    return 0;
}