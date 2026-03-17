#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


// Estrutura do territorio
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;


// Exibe o mapa atual
void exibirMapa(Territorio* mapa, int tamanho) {

    printf("\n--- MAPA ---\n");

    for(int i = 0; i < tamanho; i++) {
        printf("%d - %s | Cor: %s | Tropas: %d\n",
        i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}


// Sorteia uma missão
void atribuirMissao(char* destino, const char* missoes[], int totalMissoes) {

    int sorteio = rand() % totalMissoes;

    strcpy(destino, missoes[sorteio]);
}


// Mostra missão ao jogador
void exibirMissao(char* missao) {

    printf("\nSua missão secreta:\n%s\n", missao);
}


// Verifica se missão foi cumprida
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador) {

    // Verifica conquista de 3 territórios
    if(strstr(missao, "3 territorios")) {

        int contador = 0;

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) == 0) {
                contador++;
            }
        }

        if(contador >= 3)
            return 1;
    }

    // Verifica eliminação da cor vermelha
    if(strstr(missao, "vermelha")) {

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, "vermelha") == 0)
                return 0;
        }

        return 1;
    }

    // Verifica controle de 4 territórios
    if(strstr(missao, "4 territorios")) {

        int contador = 0;

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) == 0) {
                contador++;
            }
        }

        if(contador >= 4)
            return 1;
    }

    // Verifica domínio da metade do mapa
    if(strstr(missao, "metade")) {

        int contador = 0;

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, corJogador) == 0) {
                contador++;
            }
        }

        if(contador >= (tamanho / 2 + 1))
            return 1;
    }

    // Verifica eliminação da cor azul
    if(strstr(missao, "azul")) {

        for(int i = 0; i < tamanho; i++) {

            if(strcmp(mapa[i].cor, "azul") == 0)
                return 0;
        }

        return 1;
    }

    return 0;
}


// Sistema de ataque
void atacar(Territorio* atacante, Territorio* defensor) {

    int dadoAtaque = rand() % 6 + 1;
    int dadoDefesa = rand() % 6 + 1;

    printf("\nDados -> Ataque: %d | Defesa: %d\n", dadoAtaque, dadoDefesa);

    if(dadoAtaque > dadoDefesa) {

        printf("Ataque venceu!\n");

        if(atacante->tropas <= 1){
    printf("Territorio sem tropas suficientes para atacar!\n");
    return;
}

        int tropasTransferidas = 1;
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = tropasTransferidas;

        atacante->tropas -= tropasTransferidas;

    } else {

        printf("Defesa venceu!\n");

        atacante->tropas--;
    }
}


// Libera memória
void liberarMemoria(Territorio* mapa) {

    free(mapa);
}


// Programa principal
int main() {

    srand(time(NULL));

    int tamanhoMapa = 5;

    // alocação dinâmica do mapa
    Territorio* mapa = calloc(tamanhoMapa, sizeof(Territorio));


    // cadastro de territórios
    for(int i = 0; i < tamanhoMapa; i++) {

        printf("\nCadastro do territorio %d\n", i+1);

        printf("Nome: ");
        scanf("%29s", mapa[i].nome);

        printf("Cor do exercito: ");
        scanf("%9s", mapa[i].cor);

        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
    }


    // vetor de missões
   const char* missoes[] = {
    "Conquistar 3 territorios",
    "Eliminar todas as tropas da cor vermelha",
    "Controlar 4 territorios",
    "Dominar metade do mapa",
    "Eliminar todas as tropas da cor azul"
};

    int totalMissoes = 5;


    // alocação das missões dos jogadores (agora com limite de tamanho)
    char missaoJogador1[100];
    char missaoJogador2[100];

    // Armazenar cores dos jogadores
    char corJogador1[10];
    char corJogador2[10];

    strcpy(corJogador1, mapa[0].cor);
    strcpy(corJogador2, mapa[1].cor);

    // sorteio das missões
    atribuirMissao(missaoJogador1, missoes, totalMissoes);
    atribuirMissao(missaoJogador2, missoes, totalMissoes);


    printf("\n=== Jogador 1 ===\n");
    exibirMissao(missaoJogador1);

    printf("\n=== Jogador 2 ===\n");
    exibirMissao(missaoJogador2);


    int atacante, defensor;
    int rodadas = 0;
    int maxRodadas = 100;


    while(rodadas < maxRodadas) {

        exibirMapa(mapa, tamanhoMapa);

        printf("\nEscolha territorio atacante (0-%d): ", tamanhoMapa - 1);
        scanf("%d", &atacante);

        printf("Escolha territorio defensor (0-%d): ", tamanhoMapa - 1);
        scanf("%d", &defensor);

        // validação de índices
        if(atacante < 0 || atacante >= tamanhoMapa || defensor < 0 || defensor >= tamanhoMapa) {
            printf("Indices invalidos! Digite numeros entre 0 e %d\n", tamanhoMapa - 1);
            continue;
        }

        // validação básica
        if(strcmp(mapa[atacante].cor, mapa[defensor].cor) == 0) {
            printf("Nao pode atacar territorio aliado!\n");
            continue;
        }


        atacar(&mapa[atacante], &mapa[defensor]);

        rodadas++;

        // verificação de vitória
        if(verificarMissao(missaoJogador1, mapa, tamanhoMapa, corJogador1)) {
            printf("\nJogador 1 venceu cumprindo a missão!\n");
            break;
        }

        if(verificarMissao(missaoJogador2, mapa, tamanhoMapa, corJogador2)) {
            printf("\nJogador 2 venceu cumprindo a missão!\n");
            break;
        }
    }

    if(rodadas >= maxRodadas) {
        printf("\nMáximo de rodadas atingido! Nenhum jogador venceu.\n");
    }

    liberarMemoria(mapa);

    return 0;
}