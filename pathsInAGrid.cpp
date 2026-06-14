#include <stdio.h>
#include <string.h>
#include <time.h>

#define N 7
#define PASSOS  (N * N - 1)     /* 48 movimentos para visitar 49 casas */
#define TAM_PAD 48

int grid[N][N];                 /* grid[x][y] = 1 se visitada */
char padrao[TAM_PAD + 2];
long long paths = 0;
long long calls = 0;

//Otimizacoes 3 e 4: verifica se a casa atual divide o conjunto de casas nao visitadas em duas regioes desconexas.
int divide_o_grid(int x, int y, int ultima_dir) {
    int fx, fy, l1x, l1y, l2x, l2y;

    //frente= continuar na direcao do ultimo movimento OU laterais = perpendiculares a essa direcao.
    //ultima_dir: 0=D, 1=U, 2=L, 3=R. */
    if (ultima_dir == 0)      { fx = x+1; fy = y;   l1x = x;   l1y = y-1; l2x = x;   l2y = y+1; }
    else if (ultima_dir == 1) { fx = x-1; fy = y;   l1x = x;   l1y = y-1; l2x = x;   l2y = y+1; }
    else if (ultima_dir == 2) { fx = x;   fy = y-1; l1x = x-1; l1y = y;   l2x = x+1; l2y = y;   }
    else                      { fx = x;   fy = y+1; l1x = x-1; l1y = y;   l2x = x+1; l2y = y;   }

    // primeiro vejo se cada casa esta dentro do grid
    int frente_dentro = (fx >= 0 && fx < N && fy >= 0 && fy < N);
    int l1_dentro = (l1x >= 0 && l1x < N && l1y >= 0 && l1y < N);
    int l2_dentro = (l2x >= 0 && l2x < N && l2y >= 0 && l2y < N);

    // depois decido se esta bloqueada ou livre
    int frente_bloqueada;
    if (frente_dentro == 0) {
        frente_bloqueada = 1;            /* fora do grid conta como bloqueada */
    } else {
        frente_bloqueada = (grid[fx][fy] == 1);
    }

    int l1_livre = 0;
    if (l1_dentro == 1) {
        l1_livre = (grid[l1x][l1y] == 0);
    }

    int l2_livre = 0;
    if (l2_dentro == 1) {
        l2_livre = (grid[l2x][l2y] == 0);
    }

    return frente_bloqueada && l1_livre && l2_livre;
}

void backtrack(int x, int y, int passo, int ultima_dir) {
    calls++;

    /* Otimizacao 2: parada antecipada no destino.
    Se chegou ao destino, so conta o caminho se todas as casas foram visitadas; senao, retorna sem contar. */
    if (x == N - 1 && y == 0) {
        if (passo == PASSOS) paths++;
        return;
    }

    //Otimizacoes 3 e 4: poda quando o grid se divide.
    if (ultima_dir != -1 && divide_o_grid(x, y, ultima_dir)) return;

    char p = padrao[passo];

    // Tenta DOWN (D) - x + 1
    if ((p == '?' || p == 'D') && x + 1 < N && grid[x + 1][y] == 0) {
        grid[x + 1][y] = 1;
        backtrack(x + 1, y, passo + 1, 0);
        grid[x + 1][y] = 0;
    }

    // Tenta UP (U) - x - 1
    if ((p == '?' || p == 'U') && x - 1 >= 0 && grid[x - 1][y] == 0) {
        grid[x - 1][y] = 1;
        backtrack(x - 1, y, passo + 1, 1);
        grid[x - 1][y] = 0;
    }

    // Tenta LEFT (L) - y - 1
    if ((p == '?' || p == 'L') && y - 1 >= 0 && grid[x][y - 1] == 0) {
        grid[x][y - 1] = 1;
        backtrack(x, y - 1, passo + 1, 2);
        grid[x][y - 1] = 0;
    }

    // Tenta RIGHT (R) - y + 1
    if ((p == '?' || p == 'R') && y + 1 < N && grid[x][y + 1] == 0) {
        grid[x][y + 1] = 1;
        backtrack(x, y + 1, passo + 1, 3);
        grid[x][y + 1] = 0;
    }
}

int main(void) {
    if (scanf("%48s", padrao) != 1) {
        for (int i = 0; i < TAM_PAD; i++){
            padrao[i] = '?';
        }
        padrao[TAM_PAD] = '\0';
    }

    clock_t t0 = clock();
    grid[0][0] = 1;
    backtrack(0, 0, 0, -1);
    clock_t t1 = clock();
    double execucao = (double)(t1 - t0) / CLOCKS_PER_SEC;
    int min = (int)(execucao/ 60);
    double sec = execucao - min * 60;

    printf("%lld\n", paths);

    fprintf(stderr, "---\n");
    fprintf(stderr, "Padrao             : %s\n", padrao);
    fprintf(stderr, "Caminhos encontrados: %lld\n", paths);
    fprintf(stderr, "Chamadas recursivas : %lld\n", calls);
    fprintf(stderr, "Tempo de execucao   : %.6f segundos (%d min %.3f s)\n", execucao, min, sec);

    /*
    //Alterei a saida para permitir passar no CSES, já que o esperado era apenas o número de paths
    printf("Grid: %dx%d\n", N, N);
    printf("Caminhos encontrados : %lld\n", paths);
    printf("Chamadas recursivas  : %lld\n", calls);
    printf("Tempo de execucao    : %.3f segundos (%d min %.3f s)\n", execution, min, sec);
    */

    return 0;
}
