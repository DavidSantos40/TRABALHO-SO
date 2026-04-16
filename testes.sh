#!/bin/bash

# 1. Compilação com os SEUS nomes de arquivos
g++ auxiliar.cpp -o auxiliar
g++ SO.cpp -o sequencial
g++ paralelo_threads.cpp -o threads -pthread
g++ paralelo_processos.cpp -o processos

# 2. Configurações iniciais
TAMANHOS=(100 200 400 800 1600 3200 6400)
THREADS_PROC=(2 4 8 16)
REPETICOES=10

echo "Iniciando bateria de testes..."
echo "Tamanho;Tipo;Config;Media_Tempo_ms" > resultados_finais.csv

for N in "${TAMANHOS[@]}"; do
    echo "---------------------------------------"
    echo "Testando matrizes ${N}x${N}..."
    
    ./auxiliar $N $N $N $N > /dev/null

    # --- TESTE SEQUENCIAL ---
    soma_tempo=0
    for i in $(seq 1 $REPETICOES); do
        ./sequencial > /dev/null
        if [ -f "resultado_sequencial.txt" ]; then
            tempo=$(tail -n 1 resultado_sequencial.txt | tr -d '\r')
            soma_tempo=$((soma_tempo + tempo))
        fi
    done
    media=$((soma_tempo / REPETICOES))
    echo "$N;Sequencial;1;$media" >> resultados_finais.csv

    # --- TESTE THREADS ---
    for T in "${THREADS_PROC[@]}"; do
        soma_tempo=0
        for i in $(seq 1 $REPETICOES); do
            ./threads matriz1.txt matriz2.txt $T > /dev/null
            
            maior_tempo=0
            for id in $(seq 0 $((T-1))); do
                arquivo="resultado_thread_${id}.txt"
                if [ -f "$arquivo" ]; then
                    t_thread=$(tail -n 1 "$arquivo" | tr -d '\r')
                    if [[ "$t_thread" =~ ^[0-9]+$ ]]; then
                        if [ "$t_thread" -gt "$maior_tempo" ]; then maior_tempo=$t_thread; fi
                    fi
                fi
            done
            soma_tempo=$((soma_tempo + maior_tempo))
        done
        media=$((soma_tempo / REPETICOES))
        echo "$N;Threads;$T;$media" >> resultados_finais.csv
    done

    # --- TESTE PROCESSOS ---
    for P in "${THREADS_PROC[@]}"; do
        soma_tempo=0
        for i in $(seq 1 $REPETICOES); do
            ./processos matriz1.txt matriz2.txt $P > /dev/null
            maior_tempo=0
            for id in $(seq 0 $((P-1))); do
                arquivo="resultado_processo_${id}.txt"
                if [ -f "$arquivo" ]; then
                    t_proc=$(tail -n 1 "$arquivo" | tr -d '\r')
                    if [[ "$t_proc" =~ ^[0-9]+$ ]]; then
                        if [ "$t_proc" -gt "$maior_tempo" ]; then maior_tempo=$t_proc; fi
                    fi
                fi
            done
            soma_tempo=$((soma_tempo + maior_tempo))
        done
        media=$((soma_tempo / REPETICOES))
        echo "$N;Processos;$P;$media" >> resultados_finais.csv
    done
done

echo "Testes da sequencia, processos e threads concluidos"