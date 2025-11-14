#ifndef PILHA_H
#define PILHA_H

// Estrutura de um nó da pilha (uma operacao da calculadora)
typedef struct No {
    double operando1;   // primeiro valor
    char operador;      // '+', '-', '*', '/'
    double operando2;   // segundo valor
    double resultado;   // resultado da operacao
    struct No* prox;    // proximo no (abaixo na pilha)
} No;

// Estrutura da pilha
typedef struct {
    No* topo;           // ponteiro para o topo da pilha
} Pilha;

// Protótipos das funções do TAD Pilha
void inicializarPilha(Pilha* p);
int pilhaVazia(Pilha* p);
void push(Pilha* p, double operando1, char operador, double operando2, double resultado);
int pop(Pilha* p, double* operando1, char* operador, double* operando2, double* resultado);
void imprimirPilha(Pilha* p);
void limparPilha(Pilha* p);

// Função que executa o sistema interativo da calculadora com histórico
void executarSistemaCalculadora();

#endif
