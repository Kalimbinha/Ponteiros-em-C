/*
 * PONTEIROS EM C - Conceitos Básicos
 * 
 * Um ponteiro é uma variável que armazena o endereço de memória de outra variável.
 */

#include <stdio.h>

int main() {
    // ============================================
    // 1. DECLARAÇÃO E INICIALIZAÇÃO
    // ============================================
    
    int numero = 42;        // Variável normal
    int *ptr;               // Declaração de ponteiro (não inicializado)
    ptr = &numero;          // ptr recebe o ENDEREÇO de numero
    
    printf("=== CONCEITOS BÁSICOS ===\n");
    printf("Valor de numero: %d\n", numero);
    printf("Endereço de numero: %p\n", (void*)&numero);
    printf("Valor de ptr (endereço): %p\n", (void*)ptr);
    printf("Valor apontado por ptr: %d\n\n", *ptr);
    
    
    // ============================================
    // 2. OPERADORES DE PONTEIROS
    // ============================================
    
    // & (operador de endereço) - obtém o endereço de uma variável
    // * (operador de indireção) - acessa o valor no endereço
    
    printf("=== OPERADORES ===\n");
    printf("&numero retorna: %p (endereço de numero)\n", (void*)&numero);
    printf("*ptr retorna: %d (valor no endereço apontado)\n\n", *ptr);
    
    
    // ============================================
    // 3. MODIFICANDO VALORES VIA PONTEIRO
    // ============================================
    
    printf("=== MODIFICAÇÃO VIA PONTEIRO ===\n");
    printf("Valor original de numero: %d\n", numero);
    
    *ptr = 100;  // Modifica o valor de numero através do ponteiro
    
    printf("Após *ptr = 100:\n");
    printf("Valor de numero: %d\n", numero);
    printf("Valor de *ptr: %d\n\n", *ptr);
    
    
    // ============================================
    // 4. PONTEIROS COM DIFERENTES TIPOS
    // ============================================
    
    printf("=== DIFERENTES TIPOS ===\n");
    
    int inteiro = 10;
    float decimal = 3.14f;
    char letra = 'A';
    
    int *ptr_int = &inteiro;
    float *ptr_float = &decimal;
    char *ptr_char = &letra;
    
    printf("int: %d (endereço: %p)\n", *ptr_int, (void*)ptr_int);
    printf("float: %.2f (endereço: %p)\n", *ptr_float, (void*)ptr_float);
    printf("char: %c (endereço: %p)\n\n", *ptr_char, (void*)ptr_char);
    
    
    // ============================================
    // 5. PONTEIRO NULO
    // ============================================
    
    printf("=== PONTEIRO NULO ===\n");
    
    int *ptr_nulo = NULL;  // Ponteiro que não aponta para nada
    
    printf("ptr_nulo: %p\n", (void*)ptr_nulo);
    
    // IMPORTANTE: Sempre verifique antes de usar!
    if (ptr_nulo != NULL) {
        printf("Valor: %d\n", *ptr_nulo);
    } else {
        printf("Ponteiro nulo - não pode ser desreferenciado!\n\n");
    }
    
    
    // ============================================
    // 6. TAMANHO DOS PONTEIROS
    // ============================================
    
    printf("=== TAMANHO DOS PONTEIROS ===\n");
    printf("Tamanho de int: %zu bytes\n", sizeof(int));
    printf("Tamanho de int*: %zu bytes\n", sizeof(int*));
    printf("Tamanho de float*: %zu bytes\n", sizeof(float*));
    printf("Tamanho de char*: %zu bytes\n", sizeof(char*));
    printf("\nNota: Todos os ponteiros têm o mesmo tamanho!\n");
    printf("(depende da arquitetura: 4 bytes em 32-bit, 8 bytes em 64-bit)\n\n");
    
    
    // ============================================
    // 7. ARITMÉTICA BÁSICA DE PONTEIROS
    // ============================================
    
    printf("=== ARITMÉTICA DE PONTEIROS ===\n");
    
    int arr[5] = {10, 20, 30, 40, 50};
    int *p = arr;  // p aponta para o primeiro elemento
    
    printf("Endereço de p: %p, Valor: %d\n", (void*)p, *p);
    
    p++;  // Incrementa o ponteiro (avança para o próximo int)
    printf("Após p++: %p, Valor: %d\n", (void*)p, *p);
    
    p += 2;  // Avança mais 2 posições
    printf("Após p += 2: %p, Valor: %d\n\n", (void*)p, *p);
    
    
    // ============================================
    // 8. ERROS COMUNS
    // ============================================
    
    printf("=== ERROS COMUNS A EVITAR ===\n");
    printf("1. Usar ponteiro não inicializado\n");
    printf("2. Desreferenciar ponteiro NULL\n");
    printf("3. Confundir & e *\n");
    printf("4. Perder referência para memória alocada\n");
    
    return 0;
}
