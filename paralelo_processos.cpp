#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <unistd.h>   
#include <sys/wait.h> 
#include <string>

using namespace std;

// Função responsável por carregar os dados do arquivo txt para a matriz;
// Neste caso passo as variáveis por referência para evitar cópias desnecessárias e poupar memória RAM;
// Isso faz com que a matriz original seja preenchida diretamente e sem copias;
void carregarMatriz(ifstream &arquivo_, vector<vector<int>> &matriz_, int &linha_, int &coluna_) {

    // Laço para iterar sobre a quantidade de colunas da matriz;
    // Isso faz com que cada elemento da linha seja lido sequencialmente;
    for (int i_ = 0; i_ < linha_; i_++) {

        for (int j_ = 0; j_ < coluna_; j_++) {

            // Lê o próximo número inteiro do arquivo e injeta na matriz bidimensional;
            arquivo_ >> matriz_[i_][j_]; 

        }

    }
}

// Funcao que o processo filho vai rodar pra calcular a sua fatia especifica da matriz;
// Neste caso, ele so precisa saber onde comeca e onde termina as linhas dele;
// Isso faz com que os processos nao se atropelem tentando calcular a mesma coisa;
void multiplicarParteProcesso(int id_processo_, int inicio_, int fim_, vector<vector<int>> &matriz1_, vector<vector<int>> &matriz2_, int coluna_matriz_1_, int coluna_matriz_2_) {
    
    // Descobrindo quantas linhas esse filho vai ter que processar;
    int quantidade_linhas_ = fim_ - inicio_;
    
    // Instancia uma matriz resultado local para guardar;
    // Neste caso a matriz já é iniciada contendo o valor zero em todas as posições;
    vector<vector<int>> matriz_resultado_(quantidade_linhas_, vector<int>(coluna_matriz_2_, 0));

    // Tempo de inicio para medir o tempo exato em que a thread começou a ser executada;

    auto tempo_inicio_ = chrono::high_resolution_clock::now();

    for (int i_ = inicio_; i_ < fim_; i_++) {

        for (int j_ = 0; j_ < coluna_matriz_2_; j_++) {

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

    string nome_arquivo_ = "resultado_processo_" + to_string(id_processo_) + ".txt";
    
    ofstream arquivo_res_(nome_arquivo_);

    // Grava o cabeçalho das dimensões dessa fatia processada;
    arquivo_res_ << quantidade_linhas_ << " " << coluna_matriz_2_ << "\n";

    for (int i_ = inicio_; i_ < fim_; i_++) {

        for (int j_ = 0; j_ < coluna_matriz_2_; j_++) {

            // Escrevendo o c[linha][coluna] com indice comecando em 1;
            // Neste caso, eu somo +1 no i e no j so pra formatar a saida pro txt;
            // Isso faz com que fique no formato c11, c12 que foi exigido;
            arquivo_res_ << "c" << i_+1 << j_+1 << " " << matriz_resultado_[i_ - inicio_][j_] << "\n";

        }

    }

    // Gravando o tempo total na ultima linha do arquivo e fechando ele;
    arquivo_res_ << duracao_ << "\n";
    arquivo_res_.close();

    // Imprimindo na tela so pra gente o processo rodando pelo terminal;
    // Neste caso, o getpid ajuda a ver que o fork realmente criou algo novo no SO;
    // Isso faz com que a gente tenha certeza que ta paralelo;
    cout << "Processo " << id_processo_ << " (PID: " << getpid() << ") terminou em " << duracao_ << " ms" << endl;
}

int main(int argc_, char* argv_[]) {

    // Verificando se foi passado os argumentos do jeito certo;
    if (argc_ != 4) {

        cout << "Uso: ./processos matriz1.txt matriz2.txt 4" << endl;

        return 1;
        
    }

    // Pegando as variaveis do terminal e passando pra string e int pra facilitar a vida;
    // Neste caso, o stoi ja converte a quantidade de processos direto pra inteiro;
    // Isso faz com que a gente ja use esses dados soltos mais pra frente;
    string arquivo_matriz_1_entrada_ = argv_[1];
    string arquivo_matriz_2_entrada_ = argv_[2];
    int num_processos_ = stoi(argv_[3]);
       
    // Abrindo a primeira matriz pra leitura;
    ifstream arquivo_matriz_1_(arquivo_matriz_1_entrada_);

    int linha_matriz_1_, coluna_matriz_1_;

    arquivo_matriz_1_ >> linha_matriz_1_ >> coluna_matriz_1_;

    vector<vector<int>> matriz1_(linha_matriz_1_, vector<int>(coluna_matriz_1_));

    carregarMatriz(arquivo_matriz_1_, matriz1_, linha_matriz_1_, coluna_matriz_1_);

    arquivo_matriz_1_.close();

    ifstream arquivo_matriz_2_(arquivo_matriz_2_entrada_);

    int linha_matriz_2_, coluna_matriz_2_;
    arquivo_matriz_2_ >> linha_matriz_2_ >> coluna_matriz_2_;

    vector<vector<int>> matriz2_(linha_matriz_2_, vector<int>(coluna_matriz_2_));

    carregarMatriz(arquivo_matriz_2_, matriz2_, linha_matriz_2_, coluna_matriz_2_);

    arquivo_matriz_2_.close();

    // Definindo a base de quantas linhas vao pra cada filho no inicio;
    int linhas_por_proc_ = linha_matriz_1_ / num_processos_;

    // Loop que vai de fato clonar e criar a arvore de processos;
    for (int i_ = 0; i_ < num_processos_; i_++) {

        pid_t pid_ = fork(); 

        if (pid_ < 0) {

            // Deu ruim na criacao do processo no sistema operacional;
            // Neste caso, e melhor abortar e retornar um erro logo;
            // Isso faz com que o programa nao rode quebrado;
            cerr << "Erro ao criar processo!" << endl;

            return 1;
            
        } else if (pid_ == 0) { 
            
            // Logica principal de quem e o processo filho;
            int inicio_ = i_ * linhas_por_proc_;

            // Tratamento pra quando a divisao de processos quebra e sobra resto;
            // Neste caso, o ultimo processo pega tudo que sobrou ate o final da matriz;
            // Isso faz com que nenhuma linha fique pra tras no calculo;
            int fim_ = (i_ == num_processos_ - 1) ? linha_matriz_1_ : (i_ + 1) * linhas_por_proc_;

            // Mandando o filho trabalhar na parte dele;
            multiplicarParteProcesso(i_, inicio_, fim_, matriz1_, matriz2_, coluna_matriz_1_, coluna_matriz_2_);
            
            // Depois que o filho termina a parte dele, ele morre com return 0 pra nao clonar de novo no for;
            return 0;
        }
    }

    // O pai cai direto aqui depois de criar os filhos e precisa aguardar eles terminarem;
    for (int i_ = 0; i_ < num_processos_; i_++) {

        // Neste caso, a gente roda o wait uma vez pra cada processo criado;
        // Isso faz com que a gente nao fique com processo zumbi rodando por ai;
        wait(NULL); 

    }

    cout << "Todos os processos finalizaram o trabalho!" << endl;
    
    return 0;
}