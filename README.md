# Task - Paths in a Grid

Trabalho da disciplina de Análise e projeto de Algoritmos do Mestrado Profissional em Computação Aplicada.

## O problema

Contar quantos caminhos existem num grid 7x7 saindo do canto superior-esquerdo até o inferior-esquerdo, passando por cada casa exatamente uma vez. Cada caminho é uma string de 48 movimentos (D=down, U=up, L=left, R=right). A entrada é um padrão de 48 caracteres com essas letras ou `?` (curinga), e a saída é quantos caminhos casam com o padrão. É o problema [CSES 1625](https://cses.fi/problemset/task/1625/), onde também submeti e passou nos 20 testes.

## Como compilar e executar

O código é em C mas compila com g++ normalmente.
```bash
g++ -O0 -o pathsInAGrid pathsInAGrid.cpp
```
Exemplo de entrada do problema:
```bash
echo "??????R??????U??????????????????????????LD????D?" | ./pathsInAGrid
```
Saída esperada: `201`. 

```bash
echo "????????????????????????????????????????????????" | ./pathsInAGrid
```
Saída esperada: `88418`.

## Como funciona

A matriz `grid[x][y]` marca as casas já visitadas. O algoritmo é por backtracking, a partir da casa atual tenta cada direção permitida, marca a casa, chama a recursão e desmarca ao voltar. Uma direção só é permitida se o padrão deixa (a letra bate ou é `?`), se está dentro do grid e se a casa ainda não foi visitada.

## Otimizações

O slide da disciplina cita 4 otimizações. A primeira (simetria diagonal) não dá pra usar aqui, porque o destino mudou pro canto inferior-esquerdo e isso quebra a simetria, além de que o padrão de entrada também quebraria.

As outras três eu aplicadas foram: parar a busca assim que chega no destino antes de ter visitado tudo (otimização 2), e podar quando a casa atual divide o grid em duas partes desconexas que não dá mais pra visitar inteiras (otimizações 3 e 4, na função `divide_o_grid`). Essa última é a que faz o programa rodar em menos de 1 segundo.
