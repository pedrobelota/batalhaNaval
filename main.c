#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <locale.h>
#include "tabuleiro.h"

// Função para verificar se o usuário digitou um comando de desistência
int verificaDesistencia(const char *entrada) {
    return (strcmp(entrada, "sair") == 0 || strcmp(entrada, "desistir") == 0);
}

// Protótipo da função que imprime o gabarito final (definida em tabuleiro.c)
void imprimirGabaritoFinal(Coordenada **tabuleiro, FILE *logFile);

int main(void) {
    // Configura localização para suportar caracteres especiais do português
    setlocale(LC_ALL, "Portuguese");
    
    // Declaração de variáveis do jogo
    Coordenada **tabuleiro;  // Matriz dinâmica que representa o tabuleiro
    int x, y;                // Coordenadas digitadas pelo usuário
    int jogadas = 0;         // Contador de jogadas realizadas
    int acertos = 0;         // Contador de alvos atingidos
    int totalAlvos;          // Total de peças que precisam ser atingidas
    int n_minas = 2;         // Quantidade de minas no jogo
    int n_navios = 2;        // Quantidade de navios no jogo
    int n_submarinos = 2;    // Quantidade de submarinos no jogo

    // Abre arquivo de log para registrar o andamento do jogo
    FILE *logFile = fopen("log.txt", "w");
    if (logFile == NULL) {
        printf("Erro ao criar o arquivo de log. O jogo continuará sem registro.\n");
    }

    // Inicialização do jogo
    printf("----- BATALHA NAVAL v2.0 -----\n");
    if (logFile) fprintf(logFile, "----- BATALHA NAVAL v2.0 -----\n");

    // Cria e configura o tabuleiro com elementos aleatórios
    tabuleiro = criarTabuleiro();                // Aloca memória e inicializa tabuleiro
    incluirMinas(tabuleiro, n_minas);            // Adiciona minas aleatórias
    incluirNavios(tabuleiro, n_navios);          // Adiciona navios verticais
    incluirSubmarinos(tabuleiro, n_submarinos);  // Adiciona submarinos horizontais

    // Calcula o total de alvos (cada parte dos navios e submarinos conta)
    totalAlvos = n_minas + n_navios * 2 + n_submarinos * 3;

    // Exibe o tabuleiro inicial (todas as posições ocultas)
    imprimirTabuleiro(tabuleiro);

    // Loop principal do jogo - continua até todos os alvos serem atingidos
    while (acertos < totalAlvos) {
        printf("Digite uma coordenada (x,y) ou 'sair' para desistir: ");
        fflush(stdout);  // Garante que a mensagem seja exibida imediatamente

        // Lê entrada do usuário
        char entrada[20];
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            break; // Sai do loop se encontrar fim de arquivo (útil para testes automatizados)
        }
        
        // Remove caracteres de nova linha da entrada
        size_t len = strlen(entrada);
        if (len > 0 && (entrada[len-1] == '\n' || entrada[len-1] == '\r')) {
            entrada[len-1] = '\0';
            len--;
        }
        if (len > 0 && entrada[len-1] == '\r') {
            entrada[len-1] = '\0';
        }
        
        // Ignora entradas vazias
        if (strlen(entrada) == 0) continue;
        
        // Registra entrada no log
        if (logFile) fprintf(logFile, "Entrada do usuario: %s\n", entrada);

        // Verifica se o usuário deseja desistir
        if (verificaDesistencia(entrada)) {
            printf("\nVOCE DESISTIU DO JOGO.\n");
            printf("Jogadas realizadas: %d\n", jogadas);
            if (logFile) {
                fprintf(logFile, "Jogador desistiu do jogo.\n");
                fprintf(logFile, "Jogadas realizadas: %d\n", jogadas);
            }
            // Mostra a solução do tabuleiro
            imprimirGabaritoFinal(tabuleiro, logFile);
            break; // Sai do loop principal
        }
        
        // Processa as coordenadas digitadas
        if (sscanf(entrada, "%d,%d", &x, &y) != 2) {
            printf("Coordenada invalida! Use o formato x,y.\n");
            if (logFile) fprintf(logFile, "Coordenada invalida!\n");
            continue;
        }
        
        // Valida se as coordenadas estão dentro do tabuleiro
        if (x < 0 || x >= TAMANHO || y < 0 || y >= TAMANHO) {
            printf("Coordenada fora do tabuleiro!\n");
            if (logFile) fprintf(logFile, "Coordenada fora do tabuleiro!\n");
            continue;
        }

        // Verifica se a coordenada já foi jogada anteriormente
        if (tabuleiro[x][y].visitada) {
            printf("Coordenada ja revelada!\n");
            if (logFile) fprintf(logFile, "Coordenada ja revelada!\n");
            continue;
        }

        // Marca a coordenada como visitada
        acessaCoordenada(tabuleiro, x, y);
        jogadas++;  // Incrementa contador de jogadas

        // Verifica o conteúdo da coordenada e dá feedback ao jogador
        char hit = tabuleiro[x][y].conteudo;
        if (hit != '0') {
            acertos++;  // Incrementa contador de acertos
            // Usa switch-case para tratamento específico de cada tipo de alvo
            switch(hit) {
                case 'M':  // Mina
                    printf("BOOM! Voce acertou uma Mina!\n");
                    if (logFile) fprintf(logFile, "BOOM! Você acertou uma Mina!\n");
                    break;
                case 'N':  // Navio
                    printf("BATTLESHIP! Voce acertou um Navio!\n");
                    if (logFile) fprintf(logFile, "BATTLESHIP! Você acertou um Navio!\n");
                    break;
                case 'S':  // Submarino
                    printf("SPLASH! Voce acertou um Submarino!\n");
                    if (logFile) fprintf(logFile, "SPLASH! Voce acertou um Submarino!\n");
                    break;
            }
        } else {
            // Feedback para quando o jogador acerta água
            printf("Agua! Nenhum alvo atingido.\n");
            if(logFile) fprintf(logFile, "Agua! Nenhum alvo atingido.\n");
        }
        
        // Atualiza exibição do tabuleiro após a jogada
        imprimirTabuleiro(tabuleiro);

        // Verifica condição de vitória (todos os alvos destruídos)
        if (acertos == totalAlvos) {
            printf("\nPARABENS! VOCE AFUNDOU TODA A FROTA INIMIGA!\n");
            printf("Pontuacao final (jogadas): %d\n", jogadas);
            if(logFile) {
                fprintf(logFile, "\nPARABENS! VOCE AFUNDOU TODA A FROTA INIMIGA!\n");
                fprintf(logFile, "Pontuacao final (jogadas): %d\n", jogadas);
            }
            // Mostra a solução completa do tabuleiro
            imprimirGabaritoFinal(tabuleiro, logFile);
        }
    }

    // Libera memória alocada para o tabuleiro
    destruirTabuleiro(tabuleiro);
    
    // Fecha arquivo de log se estiver aberto
    if (logFile) fclose(logFile);

    return 0;
}