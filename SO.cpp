#include <iostream>
#include <fstream> 
#include <random>
#include <chrono>
#include <thread>

using namespace std;

// Puxando os dados do txt e jogando direto no vector alocado na memoria;
// Neste caso, to passando tudo por referencia pra evitar copias pesadas;
// Isso faz com que a gente poupe muita RAM na hora de carregar os arquivos;
void carregarMatriz(ifstream &arquivo_, vector<vector<int>> &matriz_, int &linha_, int &coluna_) {

    for (int i_ = 0; i_ < linha_; i_++) {

        for (int j_ = 0; j_ < coluna_; j_++) {

            // Lendo valor por valor do txt;
            // Neste caso, o cursor do arquivo vai andando sozinho;
            // Isso faz com que a matriz fique preenchida certinha na ordem;
            arquivo_ >> matriz_[i_][j_]; 

        }

    }
}

// Funcao principal que vai rodar o calculo da matriz inteira de forma sequencial;
// Neste caso, ela nao divide o trabalho e faz tudo de uma vez so no mesmo processador;
// Isso faz com que o programa seja mais simples mas demore mais em matrizes gigantes;
void multiplicarMatriz(vector<vector<int>> &matriz1_, vector<vector<int>> &matriz2_, int linha_matriz_1_, int coluna_matriz_1_, int linha_matriz_2_, int coluna_matriz_2_) {
    
    // Criando a matriz que vai guardar o resultado final do calculo;
    // Neste caso, ela ja nasce zerada pra gente poder somar os produtos depois;
    // Isso faz com que a gente nao pegue lixo de memoria;
    vector<vector<int>> matriz_resultado(linha_matriz_1_, vector<int>(coluna_matriz_2_, 0));

    // Iniciando o cronometro pra ver quanto tempo a CPU vai sofrer calculando isso;
    auto inicio_ = chrono::high_resolution_clock::now();

    // Loop triplo para fazer a multiplicacao de matriz classica;
    for (int i_ = 0; i_ < linha_matriz_1_; i_++) {

        for (int j_ = 0; j_ < coluna_matriz_2_; j_++) {

            for (int k = 0; k < coluna_matriz_1_; k++) {

                // Calculando o produto escalar padrao da multiplicacao;
                // Neste caso, acumulo o valor direto na posicao correta do resultado;
                // Isso faz com que a conta feche direitinho iterando pelas colunas e linhas;
                matriz_resultado[i_][j_] += matriz1_[i_][k] * matriz2_[k][j_];

            }

        }

    }

    // Parando o relogio assim que acaba o calculo pesado;
    auto fim_ = chrono::high_resolution_clock::now();
    
    // Convertendo o tempo que passou pra milissegundos pra bater com o roteiro;
    auto duracao_ = chrono::duration_cast<chrono::milliseconds>(fim_ - inicio_).count();

    // Montando o arquivo de saida fixo pro modo sequencial;
    ofstream arquivo_resultado_matriz_("resultado_sequencial.txt");

    // Gravando o cabecalho que o professor pediu no roteiro;
    // Neste caso, passamos as dimensoes totais da matriz que foi calculada;
    // Isso faz com que o resultado possa ser validado depois;
    arquivo_resultado_matriz_ << linha_matriz_1_ << " " << coluna_matriz_2_ << "\n";

    for (int i_ = 0; i_ < linha_matriz_1_; i_++) {

        for (int j_ = 0; j_ < coluna_matriz_2_; j_++) {

            // Escrevendo o c[linha][coluna] com indice comecando em 1;
            // Neste caso, eu somo +1 no i_ e no j_ so pra formatar a saida pro txt;
            arquivo_resultado_matriz_ << "c" << i_+1 << j_+1 << " " << matriz_resultado[i_][j_] << "\n";

        }
        
    }
    
    // Gravando o tempo total na ultima linha do arquivo;
    arquivo_resultado_matriz_ << duracao_ << "\n";

    arquivo_resultado_matriz_.close();

    // Imprimindo na tela pra saber que o PC terminou o trabalho;
    cout << "Multiplicação feita\nTempo em ms: " << duracao_ << " ms" << endl;
}

int main() {

    // Abrindo a primeira matriz pra leitura do disco;
    ifstream arquivo_matriz1("matriz1.txt");

    int linha_matriz_1_;
    int coluna_matriz_1_;

    // Pegando a primeira linha pra saber as dimensoes;
    arquivo_matriz1 >> linha_matriz_1_ >> coluna_matriz_1_;

    // Criando o espaco em memoria pra primeira matriz;
    // Neste caso, o vector gerencia a memoria sozinho de forma tranquila;
    // Isso faz com que a gente nao precise usar alocacao manual;
    vector<vector<int>> matriz_1_(linha_matriz_1_, vector<int>(coluna_matriz_1_));

    // Chamando a funcao pra preencher a matriz com os dados lidos;
    carregarMatriz(arquivo_matriz1,matriz_1_,linha_matriz_1_,coluna_matriz_1_);


    // Criando o espaco em memoria pra primeira matriz;
    ifstream arquivo_matriz2_("matriz2.txt");

    int linha_matriz_2_;
    int coluna_matriz_2_;

    arquivo_matriz2_>> linha_matriz_2_ >> coluna_matriz_2_;

    // Criando o espaco em memoria pra segunda matriz;
    vector<vector<int>> matriz_2_(linha_matriz_2_, vector<int>(coluna_matriz_2_));

    carregarMatriz(arquivo_matriz2_,matriz_2_,linha_matriz_2_,coluna_matriz_2_);

    // Mandando a "bucha" pesada pra funcão resolver;
    // Neste caso, eu passo tudo que ela precisa pra rodar de uma vez;
    // Neste caso, ela vai realizar a multiplicação nos elementos dentro da matriz;
    multiplicarMatriz(matriz_1_,matriz_2_,linha_matriz_1_,coluna_matriz_1_,linha_matriz_2_,coluna_matriz_2_);

    return 0;
}