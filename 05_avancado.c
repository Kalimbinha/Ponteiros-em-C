/*
 * CONCEITOS AVANÇADOS DE PONTEIROS
 * 
 * Ponteiros para ponteiros, ponteiros para funções, void*, e outros conceitos avançados.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Protótipos
void modificarPonteiro(int **pp);
int somar(int a, int b);
int subtrair(int a, int b);
int multiplicar(int a, int b);
int calcular(int a, int b, int (*operacao)(int, int));
int compararInt(const void *a, const void *b);
void imprimirGenerico(void *ptr, char tipo);

int main() {
    // ============================================
    // 1. PONTEIRO PARA PONTEIRO
    // ============================================
    
    printf("=== PONTEIRO PARA PONTEIRO ===\n");
    
    int valor = 100;
    int *ptr = &valor;      // Ponteiro para int
    int **pptr = &ptr;      // Ponteiro para ponteiro de int
    
    printf("valor = %d\n", valor);
    printf("*ptr = %d\n", *ptr);
    printf("**pptr = %d\n\n", **pptr);
    
    printf("Endereços:\n");
    printf("&valor = %p\n", (void*)&valor);
    printf("ptr = %p (aponta para valor)\n", (void*)ptr);
    printf("&ptr = %p\n", (void*)&ptr);
    printf("pptr = %p (aponta para ptr)\n\n", (void*)pptr);
    
    // Modificando através de ponteiro duplo
    **pptr = 200;
    printf("Após **pptr = 200:\n");
    printf("valor = %d\n\n", valor);
    
    
    // ============================================
    // 2. MODIFICANDO PONTEIRO EM FUNÇÃO
    // ============================================
    
    printf("=== MODIFICANDO PONTEIRO EM FUNÇÃO ===\n");
    
    int num = 50;
    int *p = &num;
    
    printf("Antes: p aponta para num (%d)\n", *p);
    
    modificarPonteiro(&p);  // Passa ponteiro para ponteiro
    
    printf("Depois: p aponta para novo valor (%d)\n\n", *p);
    
    
    // ============================================
    // 3. ARRAY DE PONTEIROS (MATRIZ DE STRINGS)
    // ============================================
    
    printf("=== ARRAY DE STRINGS ===\n");
    
    char *nomes[] = {
        "Alice",
        "Bruno",
        "Carla",
        "Diego"
    };
    
    int numNomes = sizeof(nomes) / sizeof(nomes[0]);
    
    printf("Lista de nomes:\n");
    for (int i = 0; i < numNomes; i++) {
        printf("%d. %s (endereço: %p)\n", i+1, nomes[i], (void*)nomes[i]);
    }
    printf("\n");
    
    
    // ============================================
    // 4. PONTEIROS PARA FUNÇÕES
    // ============================================
    
    printf("=== PONTEIROS PARA FUNÇÕES ===\n");
    
    // Declarando ponteiro para função
    int (*operacao)(int, int);
    
    int a = 10, b = 5;
    
    // Apontando para diferentes funções
    operacao = somar;
    printf("%d + %d = %d\n", a, b, operacao(a, b));
    
    operacao = subtrair;
    printf("%d - %d = %d\n", a, b, operacao(a, b));
    
    operacao = multiplicar;
    printf("%d * %d = %d\n\n", a, b, operacao(a, b));
    
    
    // ============================================
    // 5. PASSANDO FUNÇÕES COMO PARÂMETROS
    // ============================================
    
    printf("=== FUNÇÕES COMO PARÂMETROS ===\n");
    
    printf("Calcular(10, 5, somar) = %d\n", calcular(10, 5, somar));
    printf("Calcular(10, 5, subtrair) = %d\n", calcular(10, 5, subtrair));
    printf("Calcular(10, 5, multiplicar) = %d\n\n", calcular(10, 5, multiplicar));
    
    
    // ============================================
    // 6. ARRAY DE PONTEIROS PARA FUNÇÕES
    // ============================================
    
    printf("=== ARRAY DE FUNÇÕES ===\n");
    
    // Array de ponteiros para funções
    int (*operacoes[])(int, int) = {somar, subtrair, multiplicar};
    char *simbolos[] = {"+", "-", "*"};
    
    for (int i = 0; i < 3; i++) {
        printf("10 %s 5 = %d\n", simbolos[i], operacoes[i](10, 5));
    }
    printf("\n");
    
    
    // ============================================
    // 7. QSORT - USANDO PONTEIROS PARA FUNÇÕES
    // ============================================
    
    printf("=== QSORT COM PONTEIRO PARA FUNÇÃO ===\n");
    
    int numeros[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(numeros) / sizeof(numeros[0]);
    
    printf("Antes: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", numeros[i]);
    }
    printf("\n");
    
    // qsort recebe ponteiro para função de comparação
    qsort(numeros, n, sizeof(int), compararInt);
    
    printf("Depois: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", numeros[i]);
    }
    printf("\n\n");
    
    
    // ============================================
    // 8. PONTEIRO VOID (GENÉRICO)
    // ============================================
    
    printf("=== PONTEIRO VOID ===\n");
    
    int inteiro = 42;
    float decimal = 3.14f;
    char caractere = 'Z';
    
    void *ptr_generico;
    
    ptr_generico = &inteiro;
    printf("Inteiro: %d\n", *(int*)ptr_generico);
    
    ptr_generico = &decimal;
    printf("Float: %.2f\n", *(float*)ptr_generico);
    
    ptr_generico = &caractere;
    printf("Char: %c\n\n", *(char*)ptr_generico);
    
    
    // ============================================
    // 9. FUNÇÃO GENÉRICA COM VOID*
    // ============================================
    
    printf("=== FUNÇÃO GENÉRICA ===\n");
    
    int x = 100;
    float y = 2.5f;
    char z = 'A';
    
    imprimirGenerico(&x, 'i');
    imprimirGenerico(&y, 'f');
    imprimirGenerico(&z, 'c');
    printf("\n");
    
    
    // ============================================
    // 10. PONTEIROS PARA MEMBROS DE STRUCT
    // ============================================
    
    printf("=== PONTEIROS E STRUCTS ===\n");
    
    struct Ponto {
        int x;
        int y;
    };
    
    struct Ponto p1 = {10, 20};
    struct Ponto *ptr_ponto = &p1;
    
    // Duas formas de acessar membros
    printf("Forma 1 - (*ptr).x: x=%d, y=%d\n", (*ptr_ponto).x, (*ptr_ponto).y);
    printf("Forma 2 - ptr->x: x=%d, y=%d\n", ptr_ponto->x, ptr_ponto->y);
    
    // Ponteiro para membro específico
    int *ptr_x = &(ptr_ponto->x);
    *ptr_x = 50;
    printf("Após modificar: x=%d\n\n", ptr_ponto->x);
    
    
    // ============================================
    // 11. CONST COM PONTEIROS (REVISÃO)
    // ============================================
    
    printf("=== CONST E PONTEIROS ===\n");
    
    int var1 = 10, var2 = 20;
    
    // 1. Ponteiro para constante
    const int *pc1 = &var1;
    printf("const int *pc1 - dados constantes\n");
    // *pc1 = 30;  // ERRO!
    pc1 = &var2;   // OK
    
    // 2. Ponteiro constante
    int *const pc2 = &var1;
    printf("int *const pc2 - ponteiro constante\n");
    *pc2 = 30;     // OK
    // pc2 = &var2; // ERRO!
    
    // 3. Ponteiro constante para constante
    const int *const pc3 = &var1;
    printf("const int *const pc3 - ambos constantes\n");
    // *pc3 = 40;   // ERRO!
    // pc3 = &var2; // ERRO!
    printf("\n");
    
    
    // ============================================
    // 12. PONTEIROS E TYPEDEF
    // ============================================
    
    printf("=== TYPEDEF COM PONTEIROS ===\n");
    
    typedef int* IntPtr;
    typedef int (*FuncPtr)(int, int);
    
    IntPtr ip1, ip2;  // Dois ponteiros para int
    FuncPtr fp = somar;  // Ponteiro para função
    
    int m = 5, n = 3;
    ip1 = &m;
    ip2 = &n;
    
    printf("*ip1 = %d, *ip2 = %d\n", *ip1, *ip2);
    printf("fp(5, 3) = %d\n\n", fp(5, 3));
    
    
    // ============================================
    // 13. DICAS E ARMADILHAS
    // ============================================
    
    printf("=== DICAS AVANÇADAS ===\n");
    printf("1. Ponteiro para ponteiro útil para:\n");
    printf("   - Modificar ponteiro em função\n");
    printf("   - Arrays dinâmicos multidimensionais\n");
    printf("   - Listas encadeadas\n\n");
    
    printf("2. Ponteiros para funções úteis para:\n");
    printf("   - Callbacks\n");
    printf("   - Tabelas de dispatch\n");
    printf("   - Algoritmos genéricos (qsort, bsearch)\n\n");
    
    printf("3. void* útil para:\n");
    printf("   - Funções genéricas\n");
    printf("   - malloc/calloc retornam void*\n");
    printf("   - Sempre faça cast ao usar!\n\n");
    
    return 0;
}


// ============================================
// IMPLEMENTAÇÕES DAS FUNÇÕES
// ============================================

// Modifica para onde o ponteiro aponta
void modificarPonteiro(int **pp) {
    static int novoValor = 999;  // Variável estática
    *pp = &novoValor;  // Muda para onde o ponteiro original aponta
}

// Operações matemáticas
int somar(int a, int b) {
    return a + b;
}

int subtrair(int a, int b) {
    return a - b;
}

int multiplicar(int a, int b) {
    return a * b;
}

// Função que recebe ponteiro para função
int calcular(int a, int b, int (*operacao)(int, int)) {
    return operacao(a, b);
}

// Função de comparação para qsort
int compararInt(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

// Função genérica usando void*
void imprimirGenerico(void *ptr, char tipo) {
    switch(tipo) {
        case 'i':
            printf("Inteiro: %d\n", *(int*)ptr);
            break;
        case 'f':
            printf("Float: %.2f\n", *(float*)ptr);
            break;
        case 'c':
            printf("Char: %c\n", *(char*)ptr);
            break;
        default:
            printf("Tipo desconhecido\n");
    }
}
