#ifndef TABULEIRO_H
#define TABULEIRO_H
#define TAMANHO 10

// Definição do tipo de dado para cada coordenada do tabuleiro
typedef struct coordenada {
    char conteudo; // '0' para água, 'M' para mina, 'N' para navio, 'S' para submarino 
    char visitada; // indica se a coordenada já foi visitada (1) ou não (0) 
} Coordenada;

/* Esta função cria um campo naval utilizando malloc. */
Coordenada** criarTabuleiro();

/* Esta função adiciona um número específico de minas à matriz fornecida. */
void incluirMinas(Coordenada **tabuleiro, int n_minas);

/* Esta função adiciona um número específico de Submarinos à matriz fornecida. */
void incluirSubmarinos(Coordenada **tabuleiro, int n_submarinos);

/* Esta função adiciona um número específico de Navios à matriz fornecida. */
void incluirNavios(Coordenada **tabuleiro, int n_navios);

/* Esta função acessa uma coordenada digitada pelo usuário. */
void acessaCoordenada(Coordenada **tabuleiro, int x, int y);

/* Esta função libera a memória alocada dinamicamente para a matriz, evitando vazamento de memória. */
void destruirTabuleiro(Coordenada **tabuleiro);

/* Esta função imprime o tabuleiro com o estado atual do jogo. */

void imprimirTabuleiro(Coordenada **tabuleiro); 

#endif