#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "estruturas.h"

//  Auxiliadores

// Captura o horario atual e armazena em saida
void pegar_horario(char *saida) {
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);
    strftime(saida, 20, "%d/%m/%Y %H:%M", t);
}

// Descarta caracteres restantes no buffer de entrada
void limpar_saida() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Pausa o sistema ate o usuario pressionar Enter
void pausar() {
    printf("\nPressione Enter para continuar  :P ...");
    getchar();
}

// Fila

// Aqui inicializa a fila vazia

void iniciar_fila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

// Retorna 1 se a fila estiver vazia, 0 caso contrario
int fila_vazia(Fila *f) {
    return f->tamanho == 0;
}

// Adiciona um visitante no fim da fila
void enfileirar(Fila *f, Visitante *v) {
    Visitante *novo = (Visitante *)malloc(sizeof(Visitante));
    if (!novo) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }

    *novo = *v;
    novo->proximo = NULL;
    novo->anterior = f->fim;

    if (f->fim != NULL)
        f->fim->proximo = novo;
    else
        f->inicio = novo;

    f->fim = novo;
    f->tamanho++;
}

// Remove o visitante mais antigo da fila (ordem de chegada)
void desenfileirar(Fila *f) {
    if (fila_vazia(f)) {
        printf("\nNao ha visitantes ativos no campus no momento.\n");
        return;
    }

    Visitante *aux = f->inicio;
    printf("\nRegistrando SAIDA do visitante: %s | Destino: %s\n",
           aux->nome, aux->destino);

    f->inicio = f->inicio->proximo;
    if (f->inicio != NULL)
        f->inicio->anterior = NULL;
    else
        f->fim = NULL;

    free(aux);
    f->tamanho--;
}

// Exibe todos os visitantes atualmente no campus
void exibir_fila(Fila *f) {
    if (fila_vazia(f)) {
        printf("\nNenhum visitante no campus no momento.\n");
        return;
    }

    printf("\n--- Visitantes no Campus Agora (%d) ---\n", f->tamanho);
    printf("%-4s %-25s %-15s %-25s %-18s\n",
           "Pos", "Nome", "Contato", "Destino", "Entrada");
    printf("-----------------------------------------------------------------------------------\n");

    Visitante *atual = f->inicio;
    int pos = 1;
    while (atual != NULL) {
        printf("%-4d %-25s %-15s %-25s %-18s\n",
               pos, atual->nome, atual->contato,
               atual->destino, atual->horario_entrada);
        atual = atual->proximo;
        pos++;
    }
}

// Libera toda a memoria alocada pela fila
void liberar_fila(Fila *f) {
    Visitante *atual = f->inicio;
    while (atual != NULL) {
        Visitante *aux = atual->proximo;
        free(atual);
        atual = aux;
    }
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

//   Pilha

// Inicializa a pilha vazia
void iniciar_pilha(Pilha *p) {
    p->topo = NULL;
    p->tamanho = 0;
}

// Retorna 1 se a pilha estiver vazia, 0 caso contrario
int pilha_vazia(Pilha *p) {
    return p->tamanho == 0;
}

// Empilha um novo visitante no topo do historico
void empilhar(Pilha *p, Visitante *v) {
    No *novo = (No *)malloc(sizeof(No));
    if (!novo) {
        printf("Erro: memoria insuficiente.\n");
        return;
    }
    novo->dado = *v;
    novo->prox = p->topo;
    p->topo = novo;
    p->tamanho++;
}

// Exibe o historico do acesso mais recente para o mais antigo
void exibir_historico(Pilha *p) {
    if (pilha_vazia(p)) {
        printf("Nenhum registro no historico.\n");
        return;
    }

    printf("\n%-4s %-25s %-15s %-25s %-18s\n",
           "Ord", "Nome", "Contato", "Destino", "Entrada");
    printf("-----------------------------------------------------------------------------------\n");

    No *atual = p->topo;
    int ord = 1;
    while (atual != NULL) {
        printf("%-4d %-25s %-15s %-25s %-18s\n",
               ord, atual->dado.nome, atual->dado.contato,
               atual->dado.destino, atual->dado.horario_entrada);
        atual = atual->prox;
        ord++;
    }
    printf("\n(do mais recente para o mais antigo)\n");
}

// Libera toda a memoria alocada pela pilha
void liberar_pilha(Pilha *p) {
    No *atual = p->topo;
    while (atual != NULL) {
        No *aux = atual->prox;
        free(atual);
        atual = aux;
    }
    p->topo = NULL;
    p->tamanho = 0;
}

// Operacoes principais

static int contador_id = 1;

// Le os dados do visitante, enfileira e empilha no historico
void cadastrar_visitante(Fila *f, Pilha *p) {
    Visitante v;
    v.id = contador_id++;
    v.anterior = NULL;
    v.proximo = NULL;

    printf("\n--- Cadastro de Visitante ---\n");

    printf("Nome: ");
    fgets(v.nome, sizeof(v.nome), stdin);
    v.nome[strcspn(v.nome, "\n")] = '\0';

    printf("Contato: ");
    fgets(v.contato, sizeof(v.contato), stdin);
    v.contato[strcspn(v.contato, "\n")] = '\0';

    printf("Destino (setor ou quem vai visitar): ");
    fgets(v.destino, sizeof(v.destino), stdin);
    v.destino[strcspn(v.destino, "\n")] = '\0';

    pegar_horario(v.horario_entrada);

    // Adiciona na fila de ativos e registra no historico
    enfileirar(f, &v);
    empilhar(p, &v);

    printf("\nVisitante registrado! Horario de entrada: %s\n", v.horario_entrada);
}

// Exibe as opcoes do menu principalg
void exibir_menu() {
    printf("\n========================================\n");
    printf("     SISTEMA DE PORTARIA - IFAL\n");
    printf("========================================\n");
    printf("  1. Cadastrar novo visitante\n");
    printf("  2. Visitantes no campus agora\n");
    printf("  3. Registrar saida de visitante\n");
    printf("  4. Ver historico de acessos\n");
    printf("  0. Sair\n");
    printf("========================================\n");
    printf("Opcao: ");
}
