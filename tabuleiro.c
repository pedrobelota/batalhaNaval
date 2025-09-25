#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tabuleiro.h"

/* Função para criar e inicializar o tabuleiro do jogo
 * Aloca dinamicamente uma matriz 10x10 de Coordenadas
 * Inicializa todas as posições com água ('0') e não visitadas (0)
 * Define a semente para números aleatórios usando o tempo atual */
Coordenada** criarTabuleiro() {
    srand((unsigned) time(NULL));  // Inicializa gerador de números aleatórios
    Coordenada **matriz = (Coordenada**) malloc(TAMANHO * sizeof(Coordenada*));
    
    // Aloca cada linha da matriz
    for (int i = 0; i < TAMANHO; i++) {
        matriz[i] = (Coordenada*) malloc(TAMANHO * sizeof(Coordenada));
        
        // Inicializa cada célula do tabuleiro
        for (int j = 0; j < TAMANHO; j++) {
            matriz[i][j].conteudo = '0'; // Água em todas as posições
            matriz[i][j].visitada = 0;   // Nenhuma posição visitada
        }
    }
    return matriz;  // Retorna o tabuleiro criado
}

/* Função para posicionar minas aleatoriamente no tabuleiro
 * Parâmetros: tabuleiro e quantidade de minas
 * Gera posições aleatórias até encontrar locais vazios
 * Marca as posições com 'M' (mina) */
void incluirMinas(Coordenada **tabuleiro, int n_minas) {
    for (int m = 0; m < n_minas; m++) {
        int linha, coluna;
        // Busca posição válida (água)
        do {
            linha = rand() % TAMANHO;    // Linha aleatória
            coluna = rand() % TAMANHO;   // Coluna aleatória
        } while (tabuleiro[linha][coluna].conteudo != '0');
        tabuleiro[linha][coluna].conteudo = 'M';  // Coloca mina
    }
}

/* Função para posicionar navios verticais no tabuleiro
 * Parâmetros: tabuleiro e quantidade de navios
 * Cada navio ocupa 2 posições verticais consecutivas
 * Verifica se há espaço antes de posicionar */
void incluirNavios(Coordenada **tabuleiro, int n_navios) {
    for (int n = 0; n < n_navios; n++) {
        int linha, coluna;
        // Busca posição válida para navio vertical
        do {
            linha = rand() % (TAMANHO - 1);  // Garante espaço vertical
            coluna = rand() % TAMANHO;
        } while (tabuleiro[linha][coluna].conteudo != '0' || 
                 tabuleiro[linha+1][coluna].conteudo != '0');
        // Posiciona navio (2 células verticais)
        tabuleiro[linha][coluna].conteudo = 'N';
        tabuleiro[linha+1][coluna].conteudo = 'N';
    }
}

/* Função para posicionar submarinos horizontais no tabuleiro
 * Parâmetros: tabuleiro e quantidade de submarinos
 * Cada submarino ocupa 3 posições horizontais consecutivas
 * Verifica se há espaço antes de posicionar */
void incluirSubmarinos(Coordenada **tabuleiro, int n_submarinos) {
    for (int s = 0; s < n_submarinos; s++) {
        int linha, coluna;
        // Busca posição válida para submarino horizontal
        do {
            linha = rand() % TAMANHO;
            coluna = rand() % (TAMANHO - 2);  // Garante espaço horizontal
        } while (tabuleiro[linha][coluna].conteudo != '0' || 
                 tabuleiro[linha][coluna+1].conteudo != '0' || 
                 tabuleiro[linha][coluna+2].conteudo != '0');
        // Posiciona submarino (3 células horizontais)
        tabuleiro[linha][coluna].conteudo = 'S';
        tabuleiro[linha][coluna+1].conteudo = 'S';
        tabuleiro[linha][coluna+2].conteudo = 'S';
    }
}

/* Função para marcar coordenada como visitada
 * Parâmetros: tabuleiro e coordenadas (x,y)
 * Altera o estado da célula para "visitada" */
void acessaCoordenada(Coordenada **tabuleiro, int x, int y) {
    tabuleiro[x][y].visitada = 1;  // Marca como visitada
}

/* Função para liberar memória alocada para o tabuleiro
 * Parâmetros: tabuleiro (matriz dinâmica)
 * Libera cada linha da matriz e depois a matriz principal */
void destruirTabuleiro(Coordenada **tabuleiro) {
    if (tabuleiro == NULL) return;  // Verifica ponteiro nulo
    for (int i = 0; i < TAMANHO; i++) {
        free(tabuleiro[i]);  // Libera cada linha
    }
    free(tabuleiro);  // Libera o array de ponteiros
}

/* Função para imprimir o estado atual do tabuleiro
 * Mostra no terminal e registra no arquivo de log
 * Células não visitadas: 'x'
 * Células visitadas: mostra o conteúdo real */
void imprimirTabuleiro(Coordenada **tabuleiro) {
    // Abre arquivo de log em modo append
    FILE *logFile = fopen("log.txt", "a");
    
    // Imprime cabeçalho das colunas (terminal)
    printf("   ");
    for (int j = 0; j < TAMANHO; j++) {
        printf("%d ", j);  // Números das colunas
    }
    printf("\n");
    
    // Imprime corpo do tabuleiro (terminal)
    for (int i = 0; i < TAMANHO; i++) {
        printf("%2d ", i);  // Número da linha
        for (int j = 0; j < TAMANHO; j++) {
            // Decide o que mostrar: conteúdo ou 'x' se não visitado
            char exibicao = tabuleiro[i][j].visitada ? 
                            tabuleiro[i][j].conteudo : 'x';
            printf("%c ", exibicao);
        }
        printf("\n");
    }
    
    // Repete o processo para o arquivo de log (se aberto)
    if (logFile) {
        fprintf(logFile, "   ");
        for (int j = 0; j < TAMANHO; j++) {
            fprintf(logFile, "%d ", j);
        }
        fprintf(logFile, "\n");
        
        for (int i = 0; i < TAMANHO; i++) {
            fprintf(logFile, "%2d ", i);
            for (int j = 0; j < TAMANHO; j++) {
                char exibicao = tabuleiro[i][j].visitada ? 
                                tabuleiro[i][j].conteudo : 'x';
                fprintf(logFile, "%c ", exibicao);
            }
            fprintf(logFile, "\n");
        }
        fclose(logFile);  // Fecha o arquivo de log
    }
}

/* Função para revelar o gabarito completo do tabuleiro
 * Mostra todas as posições independente de terem sido visitadas
 * Imprime no terminal e no arquivo de log (se fornecido) */
void imprimirGabaritoFinal(Coordenada **tabuleiro, FILE* logFile) {
    printf("Gabarito:\n");
    if(logFile) fprintf(logFile, "Gabarito:\n");
    
    // Cabeçalho das colunas
    printf("   ");
    if (logFile) fprintf(logFile, "   ");
    for (int j = 0; j < TAMANHO; j++) {
        printf("%d ", j);
        if (logFile) fprintf(logFile, "%d ", j);
    }
    printf("\n");
    if (logFile) fprintf(logFile, "\n");

    // Corpo do gabarito completo
    for (int i = 0; i < TAMANHO; i++) {
        printf("%2d ", i);
        if (logFile) fprintf(logFile, "%2d ", i);
        for (int j = 0; j < TAMANHO; j++) {
            // Mostra sempre o conteúdo real
            printf("%c ", tabuleiro[i][j].conteudo);
            if (logFile) fprintf(logFile, "%c ", tabuleiro[i][j].conteudo);
        }
        printf("\n");
        if (logFile) fprintf(logFile, "\n");
    }
}