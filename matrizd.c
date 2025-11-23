#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 10

// Função para calcular o determinante recursivamente
float determinant(float matrix[MAX_SIZE][MAX_SIZE], int n) {
    float det = .0;
    float submatrix[MAX_SIZE][MAX_SIZE];

    // Caso base para matriz 1x1
    if (n == 1) {
        return matrix[0][0];
    }

    // Caso base para matriz 2x2
    if (n == 2) {
        return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
    }

    // Caso recursivo para matrizes maiores
    int sign = 1;
    for (int k = 0; k < n; k++) {
        // Criar submatriz
        int subi = 0;
        for (int i = 1; i < n; i++) {
            int subj = 0;
            for (int j = 0; j < n; j++) {
                if (j == k) continue;
                submatrix[subi][subj] = matrix[i][j];
                subj++;
            }
            subi++;
        }

        // Cálculo recursivo
        det += sign * matrix[0][k] * determinant(submatrix, n - 1);
        sign = -sign;
    }

    return det;
}

// Função para imprimir a matriz com formatação
void print_matrix(float matrix[MAX_SIZE][MAX_SIZE], int n) {
    printf("\nMatriz:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%8.2f ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int n, i, j;
    float matrix[MAX_SIZE][MAX_SIZE];
    bool valid_input = false;

    while (!valid_input) {
        // Ler a dimensão da matriz
        printf("Digite o tamanho da matriz quadrada (1-%d): ", MAX_SIZE);
        if (scanf("%d", &n) != 1) {
            printf("Erro. Por favor, digite um numero.\n");
            while (getchar() != '\n'); // Limpar o buffer de entrada
            continue;
        }

        // Validar o tamanho da matriz
        if (n < 1 || n > MAX_SIZE) {
            printf("Tamanho invalido. Por favor, digite um tamanho entre 1 e %d.\n", MAX_SIZE);
            continue;
        }

        valid_input = true;
    }

    // Ler os elementos da matriz
    printf("Digite os elementos da matriz:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("Digite o elemento [%d][%d]: ", i, j);
            while (scanf("%f", &matrix[i][j]) != 1) {
                printf("Erro. Por favor, digite um numero para o elemento [%d][%d]: ", i, j);
                while (getchar() != '\n'); // Limpar o buffer de entrada
            }
        }
    }

    // Imprimir a matriz de entrada
    print_matrix(matrix, n);

    // Calcular e mostrar o determinante
    float det = determinant(matrix, n);
    printf("\nDeterminante: %.2f\n", det);

    return 0;
}
