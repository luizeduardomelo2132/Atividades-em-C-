#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h> // Incluído para usar a função qsort

typedef struct {
    char nome[100];
    float nota;
} alunos;

alunos lista[10];
int total_id = 0;
int escolha;

// Função de comparação para qsort (ordem alfabética dos nomes)
int compararAlunos(const void *a, const void *b) {
    alunos *alunoA = (alunos *)a;
    alunos *alunoB = (alunos *)b;
    return strcmp(alunoA->nome, alunoB->nome); // Compara strings
}

void carregarDados() {
    FILE *arq = fopen("dados_alunos.txt", "r");
    if (arq == NULL) return;
   
    total_id = 0;
    while (total_id < 10 && fscanf(arq, " %99[^;];%f\n", lista[total_id].nome, &lista[total_id].nota) != EOF) {
        total_id++;
    }
    fclose(arq);
    printf("--- %d alunos carregados do arquivo ---\n", total_id);
}

void salvarNovoUsuario(alunos u) {
    FILE *arq = fopen("dados_alunos.txt", "a");
    if (arq != NULL) {
        fprintf(arq, "%s;%.2f\n", u.nome, u.nota);
        fclose(arq);
    }
}

// Atualiza o arquivo com a ordem atual da lista
void atualizarArquivoOrdenado() {
    FILE *arq = fopen("dados_alunos.txt", "w");
    for (int i = 0; i < total_id; i++) {
        fprintf(arq, "%s;%.2f\n", lista[i].nome, lista[i].nota);
    }
    fclose(arq);
}

int main() {
    carregarDados();
   
    while(true) {
        printf("\n1. Cadastro\n2. Ordenar por nome (A-Z)\n3. Listar\n4. Sair\nEscolha: ");
        scanf("%d", &escolha);
       
        if (escolha == 4) break;
       
        switch(escolha) {
            case 1:
                if (total_id < 10) {
                    printf("Nome completo: ");
                    scanf(" %[^\n]", lista[total_id].nome);
                    printf("Nota: ");
                    scanf("%f", &lista[total_id].nota);
                    salvarNovoUsuario(lista[total_id]);
                    total_id++;
                    printf("Cadastrado com sucesso!\n");
                } else {
                    printf("Limite de alunos atingido!\n");
                }
                break;
               
            case 2:
                if (total_id > 1) {
                    // Ordena a lista na memória
                    qsort(lista, total_id, sizeof(alunos), compararAlunos);
                    // Atualiza o arquivo com a nova ordem
                    atualizarArquivoOrdenado();
                    printf("Alunos ordenados por nome com sucesso!\n");
                } else {
                    printf("Alunos insuficientes para ordenar.\n");
                }
                break;
            case 3:
                printf("\n--- Lista de Alunos ---\n");
                for(int i=0; i<total_id; i++) {
                    printf("Nome: %s | Nota: %.2f\n", lista[i].nome, lista[i].nota);
                }
                break;
        }
    }
    return 0;
}