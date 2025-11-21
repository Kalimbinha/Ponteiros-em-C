/*
 * PONTEIROS E ARRAYS
 * 
 * Em C, arrays e ponteiros estão intimamente relacionados.
 * O nome de um array é um ponteiro constante para o primeiro elemento.
 */

#include <stdio.h>

void imprimirArray(int *arr, int tamanho);

int main() {
    // ============================================
    // 1. RELAÇÃO ENTRE ARRAYS E PONTEIROS
    // ============================================
    
    printf("=== ARRAYS E PONTEIROS ===\n");
    
    int numeros[5] = {10, 20, 30, 40, 50};
    int *ptr = numeros;  // numeros é convertido para ponteiro
    
    printf("numeros[0] = %d\n", numeros[0]);
    printf("*numeros = %d\n", *numeros);
    printf("*ptr = %d\n\n", *ptr);
    
    printf("Endereços:\n");
    printf("&numeros[0] = %p\n", (void*)&numeros[0]);
    printf("numeros = %p\n", (void*)numeros);
    printf("ptr = %p\n\n", (void*)ptr);
    
    
    // ============================================
    // 2. ACESSANDO ELEMENTOS DO ARRAY
    // ============================================
    
    printf("=== FORMAS DE ACESSAR ELEMENTOS ===\n");
    
    // Notação de array
    printf("numeros[2] = %d\n", numeros[2]);
    
    // Notação de ponteiro
    printf("*(numeros + 2) = %d\n", *(numeros + 2));
    
    // Usando ponteiro separado
    printf("ptr[2] = %d\n", ptr[2]);
    printf("*(ptr + 2) = %d\n\n", *(ptr + 2));
    
    
    // ============================================
    // 3. ARITMÉTICA DE PONTEIROS COM ARRAYS
    // ============================================
    
    printf("=== ARITMÉTICA DE PONTEIROS ===\n");
    
    int *p = numeros;
    
    printf("Percorrendo array com ponteiro:\n");
    for (int i = 0; i < 5; i++) {
        printf("Posição %d: endereço %p, valor %d\n", 
               i, (void*)p, *p);
        p++;  // Avança para o próximo elemento
    }
    printf("\n");
    
    
    // ============================================
    // 4. DIFERENÇA ENTRE PONTEIROS
    // ============================================
    
    printf("=== DIFERENÇA ENTRE PONTEIROS ===\n");
    
    int *inicio = &numeros[0];
    int *fim = &numeros[4];
    
    printf("Diferença (fim - inicio) = %td elementos\n\n", fim - inicio);
    
    
    // ============================================
    // 5. ARRAY DE PONTEIROS
    // ============================================
    
    printf("=== ARRAY DE PONTEIROS ===\n");
    
    int a = 10, b = 20, c = 30;
    int *arrayPonteiros[3];  // Array que armazena ponteiros
    
    arrayPonteiros[0] = &a;
    arrayPonteiros[1] = &b;
    arrayPonteiros[2] = &c;
    
    printf("Valores através do array de ponteiros:\n");
    for (int i = 0; i < 3; i++) {
        printf("arrayPonteiros[%d] aponta para: %d\n", i, *arrayPonteiros[i]);
    }
    printf("\n");
    
    
    // ============================================
    // 6. STRINGS (ARRAY DE CARACTERES)
    // ============================================
    
    printf("=== STRINGS E PONTEIROS ===\n");
    
    char str1[] = "Hello";  // Array de caracteres
    char *str2 = "World";   // Ponteiro para string literal
    
    printf("str1: %s (endereço: %p)\n", str1, (void*)str1);
    printf("str2: %s (endereço: %p)\n\n", str2, (void*)str2);
    
    // Modificando string em array (OK)
    str1[0] = 'h';
    printf("str1 modificado: %s\n", str1);
    
    // CUIDADO: Não modifique string literal!
    // str2[0] = 'w';  // ERRO! String literal é read-only
    
    printf("\nPercorrendo string com ponteiro:\n");
    char *p_char = str1;
    while (*p_char != '\0') {
        printf("%c ", *p_char);
        p_char++;
    }
    printf("\n\n");
    
    
    // ============================================
    // 7. ARRAYS MULTIDIMENSIONAIS
    // ============================================
    
    printf("=== ARRAYS MULTIDIMENSIONAIS ===\n");
    
    int matriz[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };
    
    // Ponteiro para array de 3 inteiros
    int (*ptr_matriz)[3] = matriz;
    
    printf("Acessando matriz[1][2]:\n");
    printf("Notação tradicional: %d\n", matriz[1][2]);
    printf("Com ponteiro: %d\n", *(*(ptr_matriz + 1) + 2));
    printf("Misto: %d\n\n", ptr_matriz[1][2]);
    
    
    // ============================================
    // 8. PASSANDO ARRAYS PARA FUNÇÕES
    // ============================================
    
    printf("=== PASSANDO ARRAYS PARA FUNÇÕES ===\n");
    
    int valores[5] = {5, 10, 15, 20, 25};
    
    printf("Array original:\n");
    imprimirArray(valores, 5);
    
    // Modificando através da função
    valores[2] = 999;
    
    printf("\nApós modificação:\n");
    imprimirArray(valores, 5);
    printf("\n");
    
    
    // ============================================
    // 9. TAMANHO DE ARRAY vs PONTEIRO
    // ============================================
    
    printf("=== SIZEOF COM ARRAYS E PONTEIROS ===\n");
    
    int arr[10];
    int *ptr_arr = arr;
    
    printf("sizeof(arr) = %zu bytes (array completo)\n", sizeof(arr));
    printf("sizeof(ptr_arr) = %zu bytes (apenas o ponteiro)\n", sizeof(ptr_arr));
    printf("Número de elementos: %zu\n\n", sizeof(arr) / sizeof(arr[0]));
    
    
    // ============================================
    // 10. COMPARAÇÕES
    // ============================================
    
    printf("=== COMPARAÇÕES DE PONTEIROS ===\n");
    
    int lista[5] = {1, 2, 3, 4, 5};
    int *p1 = &lista[0];
    int *p2 = &lista[4];
    
    if (p1 < p2) {
        printf("p1 está antes de p2 na memória\n");
    }
    
    if (p1 == lista) {
        printf("p1 aponta para o início do array\n");
    }
    
    return 0;
}

// Função que recebe array (na verdade, recebe ponteiro)
void imprimirArray(int *arr, int tamanho) {
    printf("[ ");
    for (int i = 0; i < tamanho; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}
