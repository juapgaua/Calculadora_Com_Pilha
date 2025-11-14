#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

// Inicializa a pilha deixando o topo como NULL
void inicializarPilha(Pilha* p) {
    p->topo = NULL;
}

// Retorna 1 se a pilha estiver vazia, 0 caso contrário
int pilhaVazia(Pilha* p) {
    return (p->topo == NULL);
}

// Insere uma nova operação no topo da pilha
void push(Pilha* p, double operando1, char operador, double operando2, double resultado) {
    No* novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de alocacao de memoria na insercao (push).\n");
        return;
    }

    novo->operando1 = operando1;
    novo->operador = operador;
    novo->operando2 = operando2;
    novo->resultado = resultado;

    // Novo nó aponta para o antigo topo
    novo->prox = p->topo;

    // Atualiza o topo da pilha
    p->topo = novo;
}

// Remove a operação do topo da pilha
// Retorna 1 se conseguiu remover, 0 se a pilha estiver vazia
int pop(Pilha* p, double* operando1, char* operador, double* operando2, double* resultado) {
    if (pilhaVazia(p)) {
        return 0; // Falha: pilha vazia
    }

    No* removido = p->topo;
    p->topo = removido->prox;

    if (operando1 != NULL) *operando1 = removido->operando1;
    if (operador != NULL) *operador = removido->operador;
    if (operando2 != NULL) *operando2 = removido->operando2;
    if (resultado != NULL) *resultado = removido->resultado;

    free(removido);
    return 1; // Sucesso
}

// Imprime todo o histórico de operações da pilha
void imprimirPilha(Pilha* p) {
    if (pilhaVazia(p)) {
        printf("\nHistorico vazio.\n");
        return;
    }

    printf("\n=== Historico de operacoes (do topo para a base) ===\n");
    No* atual = p->topo;
    int i = 1;
    while (atual != NULL) {
        printf("%d) %.2f %c %.2f = %.2f\n",
               i,
               atual->operando1,
               atual->operador,
               atual->operando2,
               atual->resultado);
        atual = atual->prox;
        i++;
    }
    printf("===================================================\n");
}

// Remove todos os elementos da pilha, liberando a memória
void limparPilha(Pilha* p) {
    double op1, op2, res;
    char op;
    while (pop(p, &op1, &op, &op2, &res)) {
        // Esvaziando a pilha
    }
}

// Função auxiliar para limpar o buffer de entrada quando o usuário digita algo errado
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Função que executa o sistema interativo da calculadora com histórico (pilha)
void executarSistemaCalculadora() {
    Pilha historico;
    inicializarPilha(&historico);

    int opcao;

    do {
        printf("\n=====================================\n");
        printf("   Calculadora Simples com Historico\n");
        printf("=====================================\n");
        printf("Menu:\n");
        printf("1 - Nova operacao\n");
        printf("2 - Desfazer ultima operacao (remover do historico)\n");
        printf("3 - Mostrar historico\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Tente novamente.\n");
            limparBufferEntrada();
            opcao = -1;
            continue;
        }

        limparBufferEntrada(); // limpa o '\n' que sobrou

        if (opcao == 1) {
            double op1, op2, resultado;
            int escolhaOp;
            char operador;

            printf("\nEscolha a operacao:\n");
            printf("1 - Soma (+)\n");
            printf("2 - Subtracao (-)\n");
            printf("3 - Multiplicacao (*)\n");
            printf("4 - Divisao (/)\n");
            printf("Opcao: ");

            if (scanf("%d", &escolhaOp) != 1) {
                printf("Entrada invalida. Operacao cancelada.\n");
                limparBufferEntrada();
                continue;
            }
            limparBufferEntrada();

            switch (escolhaOp) {
                case 1:
                    operador = '+';
                    break;
                case 2:
                    operador = '-';
                    break;
                case 3:
                    operador = '*';
                    break;
                case 4:
                    operador = '/';
                    break;
                default:
                    printf("Operacao invalida.\n");
                    continue;
            }

            printf("Digite o primeiro valor: ");
            if (scanf("%lf", &op1) != 1) {
                printf("Valor invalido. Operacao cancelada.\n");
                limparBufferEntrada();
                continue;
            }
            limparBufferEntrada();

            printf("Digite o segundo valor: ");
            if (scanf("%lf", &op2) != 1) {
                printf("Valor invalido. Operacao cancelada.\n");
                limparBufferEntrada();
                continue;
            }
            limparBufferEntrada();

            if (operador == '/' && op2 == 0) {
                printf("Erro: divisao por zero nao e permitida.\n");
                continue;
            }

            // Calcula o resultado da operacao
            switch (operador) {
                case '+':
                    resultado = op1 + op2;
                    break;
                case '-':
                    resultado = op1 - op2;
                    break;
                case '*':
                    resultado = op1 * op2;
                    break;
                case '/':
                    resultado = op1 / op2;
                    break;
                default:
                    resultado = 0; // nunca deve cair aqui
            }

            // Registra no historico (pilha)
            push(&historico, op1, operador, op2, resultado);

            printf("Operacao realizada: %.2f %c %.2f = %.2f\n",
                   op1, operador, op2, resultado);

        } else if (opcao == 2) {
            double op1, op2, resultado;
            char operador;

            if (pop(&historico, &op1, &operador, &op2, &resultado)) {
                printf("\nRemovendo do historico: %.2f %c %.2f = %.2f\n",
                       op1, operador, op2, resultado);
            } else {
                printf("\nNao ha operacoes para desfazer. Historico vazio.\n");
            }

        } else if (opcao == 3) {
            imprimirPilha(&historico);

        } else if (opcao == 0) {
            printf("\nSaindo do sistema...\n");

        } else {
            printf("\nOpcao invalida. Tente novamente.\n");
        }

    } while (opcao != 0);

    // Antes de sair, esvaziamos a pilha para liberar memoria
    limparPilha(&historico);
}
