/*
 * ALOCAÇÃO DINÂMICA DE MEMÓRIA
 * 
 * Permite criar estruturas de dados cujo tamanho é determinado em tempo de execução.
 * Memória alocada no HEAP (não na stack).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nome[50];
    int idade;
    float altura;
} Pessoa;

int main() {
    // ============================================
    // 1. MALLOC - Memory ALLOCation
    // ============================================
    
    printf("=== MALLOC ===\n");
    
    // Aloca memória para um inteiro
    int *num = (int*)malloc(sizeof(int));
    
    if (num == NULL) {
        printf("Erro: Falha na alocação!\n");
        return 1;
    }
    
    *num = 42;
    printf("Valor alocado: %d\n", *num);
    printf("Endereço: %p\n\n", (void*)num);
    
    // IMPORTANTE: Sempre libere a memória!
    free(num);
    num = NULL;  // Boa prática: evita ponteiro pendente
    
    
    // ============================================
    // 2. ALOCANDO ARRAYS DINAMICAMENTE
    // ============================================
    
    printf("=== ARRAY DINÂMICO ===\n");
    
    int tamanho;
    printf("Digite o tamanho do array: ");
    scanf("%d", &tamanho);
    
    int *array = (int*)malloc(tamanho * sizeof(int));
    
    if (array == NULL) {
        printf("Erro na alocação!\n");
        return 1;
    }
    
    // Preenchendo o array
    printf("Preenchendo array com valores...\n");
    for (int i = 0; i < tamanho; i++) {
        array[i] = i * 10;
    }
    
    // Exibindo
    printf("Array: [ ");
    for (int i = 0; i < tamanho; i++) {
        printf("%d ", array[i]);
    }
    printf("]\n\n");
    
    free(array);
    array = NULL;
    
    
    // ============================================
    // 3. CALLOC - Contiguous ALLOCation
    // ============================================
    
    printf("=== CALLOC ===\n");
    
    // calloc inicializa com zeros
    int n = 5;
    int *zeros1 = (int*)malloc(n * sizeof(int));  // Lixo de memória
    int *zeros2 = (int*)calloc(n, sizeof(int));   // Inicializado com 0
    
    printf("malloc (lixo): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", zeros1[i]);
    }
    
    printf("\ncalloc (zeros): ");
    for (int i = 0; i < n; i++) {
        printf("%d ", zeros2[i]);
    }
    printf("\n\n");
    
    free(zeros1);
    free(zeros2);
    
    
    // ============================================
    // 4. REALLOC - REALLOCation
    // ============================================
    
    printf("=== REALLOC ===\n");
    
    int *dinamico = (int*)malloc(3 * sizeof(int));
    dinamico[0] = 10;
    dinamico[1] = 20;
    dinamico[2] = 30;
    
    printf("Array original (3 elementos): ");
    for (int i = 0; i < 3; i++) {
        printf("%d ", dinamico[i]);
    }
    printf("\n");
    
    // Redimensionando para 5 elementos
    int *temp = (int*)realloc(dinamico, 5 * sizeof(int));
    
    if (temp == NULL) {
        printf("Erro no realloc!\n");
        free(dinamico);
        return 1;
    }
    
    dinamico = temp;
    dinamico[3] = 40;
    dinamico[4] = 50;
    
    printf("Após realloc (5 elementos): ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", dinamico[i]);
    }
    printf("\n\n");
    
    free(dinamico);
    
    
    // ============================================
    // 5. ALOCANDO ESTRUTURAS
    // ============================================
    
    printf("=== ALOCANDO ESTRUTURAS ===\n");
    
    Pessoa *p = (Pessoa*)malloc(sizeof(Pessoa));
    
    if (p == NULL) {
        printf("Erro na alocação!\n");
        return 1;
    }
    
    strcpy(p->nome, "João Silva");
    p->idade = 25;
    p->altura = 1.75;
    
    printf("Nome: %s\n", p->nome);
    printf("Idade: %d\n", p->idade);
    printf("Altura: %.2f\n\n", p->altura);
    
    free(p);
    
    
    // ============================================
    // 6. ARRAY DE ESTRUTURAS DINÂMICO
    // ============================================
    
    printf("=== ARRAY DE ESTRUTURAS ===\n");
    
    int numPessoas = 3;
    Pessoa *pessoas = (Pessoa*)malloc(numPessoas * sizeof(Pessoa));
    
    if (pessoas == NULL) {
        printf("Erro na alocação!\n");
        return 1;
    }
    
    // Preenchendo
    strcpy(pessoas[0].nome, "Maria");
    pessoas[0].idade = 30;
    pessoas[0].altura = 1.65;
    
    strcpy(pessoas[1].nome, "Pedro");
    pessoas[1].idade = 28;
    pessoas[1].altura = 1.80;
    
    strcpy(pessoas[2].nome, "Ana");
    pessoas[2].idade = 22;
    pessoas[2].altura = 1.70;
    
    // Exibindo
    for (int i = 0; i < numPessoas; i++) {
        printf("%d. %s - %d anos - %.2fm\n", 
               i+1, pessoas[i].nome, pessoas[i].idade, pessoas[i].altura);
    }
    printf("\n");
    
    free(pessoas);
    
    
    // ============================================
    // 7. MATRIZ DINÂMICA
    // ============================================
    
    printf("=== MATRIZ DINÂMICA ===\n");
    
    int linhas = 3, colunas = 4;
    
    // Aloca array de ponteiros
    int **matriz = (int**)malloc(linhas * sizeof(int*));
    
    // Aloca cada linha
    for (int i = 0; i < linhas; i++) {
        matriz[i] = (int*)malloc(colunas * sizeof(int));
    }
    
    // Preenche
    int valor = 1;
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            matriz[i][j] = valor++;
        }
    }
    
    // Exibe
    printf("Matriz %dx%d:\n", linhas, colunas);
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            printf("%3d ", matriz[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    
    // Libera cada linha
    for (int i = 0; i < linhas; i++) {
        free(matriz[i]);
    }
    // Libera array de ponteiros
    free(matriz);
    
    
    // ============================================
    // 8. STRING DINÂMICA
    // ============================================
    
    printf("=== STRING DINÂMICA ===\n");
    
    char buffer[100];
    printf("Digite uma mensagem: ");
    scanf(" %[^\n]", buffer);  // Lê até newline
    
    // Aloca exatamente o necessário
    char *mensagem = (char*)malloc((strlen(buffer) + 1) * sizeof(char));
    
    if (mensagem == NULL) {
        printf("Erro na alocação!\n");
        return 1;
    }
    
    strcpy(mensagem, buffer);
    printf("Mensagem armazenada: %s\n", mensagem);
    printf("Tamanho alocado: %zu bytes\n\n", strlen(mensagem) + 1);
    
    free(mensagem);
    
    
    // ============================================
    // 9. VERIFICAÇÃO DE VAZAMENTO
    // ============================================
    
    printf("=== BOAS PRÁTICAS ===\n");
    printf("1. Sempre verifique se malloc/calloc retornou NULL\n");
    printf("2. Sempre faça free() da memória alocada\n");
    printf("3. Após free(), atribua NULL ao ponteiro\n");
    printf("4. Use ferramentas como Valgrind para detectar vazamentos\n");
    printf("5. Não use ponteiro após dar free (dangling pointer)\n");
    printf("6. Não dê free() duas vezes no mesmo ponteiro\n\n");
    
    
    // ============================================
    // 10. EXEMPLO COMPLETO - LISTA DINÂMICA
    // ============================================
    
    printf("=== EXEMPLO PRÁTICO ===\n");
    
    int capacidade = 2;
    int quantidade = 0;
    int *lista = (int*)malloc(capacidade * sizeof(int));
    
    // Adicionando elementos (expandindo conforme necessário)
    for (int i = 0; i < 7; i++) {
        if (quantidade >= capacidade) {
            capacidade *= 2;
            int *nova = (int*)realloc(lista, capacidade * sizeof(int));
            if (nova == NULL) {
                free(lista);
                return 1;
            }
            lista = nova;
            printf("Capacidade expandida para: %d\n", capacidade);
        }
        lista[quantidade++] = i * 5;
    }
    
    printf("Lista final: [ ");
    for (int i = 0; i < quantidade; i++) {
        printf("%d ", lista[i]);
    }
    printf("]\n");
    printf("Capacidade: %d, Quantidade: %d\n", capacidade, quantidade);
    
    free(lista);
    
    return 0;
}
