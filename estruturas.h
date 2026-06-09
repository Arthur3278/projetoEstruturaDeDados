
/* estruturas
  Representa um visitante do campus ifal            */

typedef struct Visitante {
    int id;
    char nome[60];
    char contato[20];
    char destino[60];
    char horario_entrada[20];
    struct Visitante *anterior;
    struct Visitante *proximo;
} Visitante;

// Fila duplamente encadeada de visitantes ativos no campus
typedef struct {
    Visitante *inicio;
    Visitante *fim;
    int tamanho;
} Fila;

// No da lista encadeada simples usada pela pilha
typedef struct No {
    Visitante dado;
    struct No *prox;
} No;

// Pilha de historico de todos os acessos ao campus
typedef struct {
    No *topo;
    int tamanho;
} Pilha;

//    Auxiliaes

void pegar_horario(char *saida);
void limpar_saida();
void pausar();

//      Fila

void iniciar_fila(Fila *f);
int fila_vazia(Fila *f);
void enfileirar(Fila *f, Visitante *v);
void desenfileirar(Fila *f);
void exibir_fila(Fila *f);
void liberar_fila(Fila *f);

//     Pilha

void iniciar_pilha(Pilha *p);
int pilha_vazia(Pilha *p);
void empilhar(Pilha *p, Visitante *v);
void exibir_historico(Pilha *p);
void liberar_pilha(Pilha *p);

// Operacoes principais do menu

void cadastrar_visitante(Fila *f, Pilha *p);
void exibir_menu();
