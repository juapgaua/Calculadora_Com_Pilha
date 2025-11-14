## Calculadora com Pilha (C)

Implementação de uma calculadora simples em linguagem C utilizando uma Pilha Dinâmica (TAD) para armazenar o histórico de operações. Cada operação realizada é empilhada (push) e pode ser removida (pop), simulando um mecanismo de desfazer (undo).
Este projeto foi desenvolvido como parte da disciplina de Algoritmos e Tipos Abstratos de Dados, com foco no estudo da estrutura de dados Pilha e suas operações básicas.

## Funcionalidades

➕ Soma  
➖ Subtração  
✖️ Multiplicação  
➗ Divisão  

Histórico de operações armazenado em uma pilha dinâmica  
Função "Desfazer": remove a operação mais recente (pop)  
Exibição completa do histórico  
Liberação adequada da memória (free)  

## Estrutura do Projeto

O projeto segue o padrão TAD (Tipo Abstrato de Dados) com arquivos separados:
```bash
projeto
 ├── pilha.h      → Cabeçalhos, structs e protótipos das funções
 ├── pilha.c      → Implementação do TAD Pilha + sistema da calculadora
 ├── main.c       → Apenas 1 linha chamando a função principal do sistema
```

## Como Compilar

No terminal, dentro da pasta do projeto:

```bash
gcc pilha.c main.c -o calculadora
```

Para executar:
```bash
./calculadora
```

## Menu do Sistema

<img width="629" height="231" alt="image" src="https://github.com/user-attachments/assets/25983759-1a86-4414-b975-ac77d38cec6d" />

- Exemplo de operação:  
Digite o primeiro valor: 5  
Digite o segundo valor: 3  
Operacao realizada: 5.00 + 3.00 = 8.00  

- Exemplo de undo:  
Removendo do historico: 5.00 + 3.00 = 8.00

## Estrutura de Dados Utilizada

A pilha foi implementada com lista encadeada dinâmica, garantindo capacidade ilimitada (limitada apenas pela memória disponível). Cada nó contém:

- double operando1;
- char operador;
- double operando2;
- double resultado;

A pilha segue o modelo LIFO (Last In, First Out).

## O que foi praticado

- Implementação de Pilha Dinâmica
- Uso de ponteiros e malloc/free
- Separação de código em TAD (.h, .c, main.c)
- Estruturas encadeadas
- Manipulação de strings e entrada do usuário
- Simulação real de uso da pilha com “undo”

## Licença

Desenvolvido por Juliana Apgaua Sant'Ana Vidigal  
Este projeto é livre para uso acadêmico e estudo.
