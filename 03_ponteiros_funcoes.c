/*
 * PONTEIROS E FUNÇÕES
 * 
 * Ponteiros permitem que funções modifiquem variáveis do chamador
 * e retornem múltiplos valores.
 */

#include <stdio.h>
#include <string.h>

// Declarações das funções
void passagemPorValor(int x);
void passagemPorReferencia(int *x);
void trocar(int *a, int *b);
void dividir(int dividendo, int divisor, int *quociente, int *resto);
int* encontrarMaior(int *arr, int tamanho);
void modificarString(char *str);
void preencherArray(int *arr, int tamanho, int valor);

int main() {
    // ============================================
    // 1. PASSAGEM POR VALOR vs POR REFERÊNCIA
    // ============================================
    
    printf("=== PASSAGEM POR VALOR vs REFERÊNCIA ===\n");
    
    int numero = 10;
    
    printf("Valor original: %d\n", numero);
    
    passagemPorValor(numero);
    printf("Após passagem por valor: %d (não mudou)\n", numero);
    
    passagemPorReferencia(&numero);
    printf("Após passagem por referência: %d (mudou!)\n\n", numero);
    
    
    // ============================================
    // 2. TROCANDO VALORES DE VARIÁVEIS
    // ============================================
    
    printf("=== TROCANDO VALORES ===\n");
    
    int a = 5, b = 10;
    printf("Antes: a = %d, b = %d\n", a, b);
    
    trocar(&a, &b);
    printf("Depois: a = %d, b = %d\n\n", a, b);
    
    
    // ============================================
    // 3. RETORNANDO MÚLTIPLOS VALORES
    // ============================================
    
    printf("=== RETORNANDO MÚLTIPLOS VALORES ===\n");
    
    int quociente, resto;
    dividir(17, 5, &quociente, &resto);
    
    printf("17 / 5 = %d com resto %d\n\n", quociente, resto);
    
    
    // ============================================
    // 4. RETORNANDO PONTEIROS
    // ============================================
    
    printf("=== RETORNANDO PONTEIROS ===\n");
    
    int numeros[5] = {23, 67, 12, 89, 45};
    int *maior = encontrarMaior(numeros, 5);
    
    printf("Array: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", numeros[i]);
    }
    printf("\nMaior elemento: %d (endereço: %p)\n\n", *maior, (void*)maior);
    
    
    // ============================================
    // 5. MODIFICANDO STRINGS VIA PONTEIRO
    // ============================================
    
    printf("=== MODIFICANDO STRINGS ===\n");
    
    char mensagem[50] = "hello world";
    printf("Antes: %s\n", mensagem);
    
    modificarString(mensagem);
    printf("Depois: %s\n\n", mensagem);
    
    
    // ============================================
    // 6. PREENCHENDO ARRAYS
    // ============================================
    
    printf("=== PREENCHENDO ARRAYS ===\n");
    
    int valores[10];
    preencherArray(valores, 10, 7);
    
    printf("Array preenchido com 7: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", valores[i]);
    }
    printf("\n\n");
    
    
    // ============================================
    // 7. PONTEIROS CONST
    // ============================================
    
    printf("=== PONTEIROS CONST ===\n");
    
    int valor = 100;
    
    // Ponteiro para constante (não pode alterar *p)
    const int *p1 = &valor;
    printf("const int *p1 - não pode modificar o valor apontado\n");
    // *p1 = 200;  // ERRO!
    p1 = &a;  // OK - pode mudar para onde aponta
    
    // Ponteiro constante (não pode alterar p2)
    int *const p2 = &valor;
    printf("int *const p2 - não pode modificar o ponteiro\n");
    *p2 = 200;  // OK - pode modificar o valor
    // p2 = &a;  // ERRO!
    
    // Ponteiro constante para constante
    const int *const p3 = &valor;
    printf("const int *const p3 - não pode modificar nada\n");
    // *p3 = 300;  // ERRO!
    // p3 = &a;  // ERRO!
    
    printf("\n");
    
    
    // ============================================
    // 8. ARRAY DE PONTEIROS PARA FUNÇÕES
    // ============================================
    
    printf("=== PASSANDO ARRAYS PARA FUNÇÕES ===\n");
    
    int lista[5] = {0, 0, 0, 0, 0};
    
    // Estas três declarações são equivalentes:
    void exemplo1(int arr[5]);
    void exemplo2(int arr[]);
    void exemplo3(int *arr);
    
    printf("Todas as formas acima são equivalentes!\n");
    printf("A função sempre recebe um ponteiro.\n\n");
    
    
    // ============================================
    // 9. CUIDADOS COM PONTEIROS EM FUNÇÕES
    // ============================================
    
    printf("=== CUIDADOS IMPORTANTES ===\n");
    printf("1. NÃO retorne ponteiro para variável local!\n");
    printf("2. Sempre verifique se ponteiro não é NULL\n");
    printf("3. Use const quando não for modificar o valor\n");
    printf("4. Tenha cuidado com memória alocada dinamicamente\n");
    
    return 0;
}


// ============================================
// IMPLEMENTAÇÕES DAS FUNÇÕES
// ============================================

// Passagem por valor - cria uma cópia
void passagemPorValor(int x) {
    x = 99;  // Modifica apenas a cópia local
}

// Passagem por referência - trabalha com o original
void passagemPorReferencia(int *x) {
    *x = 99;  // Modifica o valor original
}

// Troca valores de duas variáveis
void trocar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Retorna múltiplos valores através de ponteiros
void dividir(int dividendo, int divisor, int *quociente, int *resto) {
    if (divisor != 0) {
        *quociente = dividendo / divisor;
        *resto = dividendo % divisor;
    }
}

// Retorna ponteiro para o maior elemento
int* encontrarMaior(int *arr, int tamanho) {
    if (tamanho <= 0) return NULL;
    
    int *maior = &arr[0];
    
    for (int i = 1; i < tamanho; i++) {
        if (arr[i] > *maior) {
            maior = &arr[i];
        }
    }
    
    return maior;
}

// Modifica string (primeira letra maiúscula)
void modificarString(char *str) {
    if (str != NULL && str[0] != '\0') {
        // Converte primeira letra para maiúscula
        if (str[0] >= 'a' && str[0] <= 'z') {
            str[0] = str[0] - 32;
        }
    }
}

// Preenche array com valor
void preencherArray(int *arr, int tamanho, int valor) {
    for (int i = 0; i < tamanho; i++) {
        arr[i] = valor;
    }
}

/* EXEMPLO DE ERRO COMUM - NÃO FAÇA ISTO!
int* funcaoErrada() {
    int x = 10;  // Variável local
    return &x;   // ERRO! x será destruída ao sair da função
}
*/
