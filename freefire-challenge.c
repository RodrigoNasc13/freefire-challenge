#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>
// DEFINIÇÃO DAS ESTRUTURAS
// Estrutura Item para armazenar dados dos itens do inventário
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// Estrutura No para lista encadeada
typedef struct No {
    Item dados;
    struct No* proximo;
} No;

// CONSTANTES DO SISTEMA
#define MAX_ITENS 10

// VARIÁVEIS GLOBAIS - VETOR
Item inventarioVetor[MAX_ITENS];
int totalItensVetor = 0;

// VARIÁVEIS GLOBAIS - LISTA ENCADEADA
No* inicioLista = NULL;
int totalItensLista = 0;

// VARIÁVEIS DE CONTROLE DE COMPARAÇÕES
int comparacoesSequencial = 0;
int comparacoesBinaria = 0;

// PROTÓTIPOS - FUNÇÕES GERAIS
void exibirMenuPrincipal();
void limparBuffer();
void pausar();

// PROTÓTIPOS - VETOR
void menuVetor();
void inserirItemVetor();
void removerItemVetor();
void listarItensVetor();
void buscarSequencialVetor();
void ordenarVetor();
void buscarBinariaVetor();

// PROTÓTIPOS - LISTA ENCADEADA
void menuLista();
void inserirItemLista();
void removerItemLista();
void listarItensLista();
void buscarSequencialLista();
void liberarLista();

// PROTÓTIPOS - COMPARAÇÃO
void compararDesempenho();

// FUNÇÃO PRINCIPAL
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int opcao;
    
    printf("-----------------------------------------\n");
    printf("  Sistema de inventário - Free Fire\n");
    printf("     Nível: Aventureiro\n");
    printf("-----------------------------------------\n\n");
    
    do {
        exibirMenuPrincipal();
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        
        printf("\n");
        
        switch(opcao) {
            case 1:
                menuVetor();
                break;
            case 2:
                menuLista();
                break;
            case 3:
                compararDesempenho();
                break;
            case 0:
                liberarLista(); // Libera memória da lista antes de sair
                printf("Encerrando o sistema...\n");
                printf("Obrigado por jogar!\n");
                break;
            default:
                printf("Opção inválida! Tente novamente.\n");
        }
        
        if(opcao != 0) {
            pausar();
        }
        
    } while(opcao != 0);
    
    return 0;
}
// IMPLEMENTAÇÃO - FUNÇÕES GERAIS
void exibirMenuPrincipal() {
    printf("\n-----------------------------------------\n");
    printf("           Menu Principal\n");
    printf("-----------------------------------------\n");
    printf("1 - Mochila com VETOR (Lista Sequencial)\n");
    printf("2 - Mochila com LISTA ENCADEADA\n");
    printf("3 - Comparar Desempenho\n");
    printf("0 - Sair do sistema\n");
    printf("-----------------------------------------\n");
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar() {
    printf("\nPressione ENTER para continuar...");
    getchar();
    system("cls");
}
// IMPLEMENTAÇÃO - MENU VETOR
void menuVetor() {
    int opcao;
    
    do {
        printf("\n-----------------------------------------\n");
        printf("      Menu - Mochila com VETOR\n");
        printf("-----------------------------------------\n");
        printf("1 - Inserir item\n");
        printf("2 - Remover item\n");
        printf("3 - Listar todos os itens\n");
        printf("4 - Buscar item (Busca Sequencial)\n");
        printf("5 - Ordenar itens por nome\n");
        printf("6 - Buscar item (Busca Binária)\n");
        printf("0 - Voltar ao menu principal\n");
        printf("-----------------------------------------\n");
        printf("Itens no vetor: %d/%d\n", totalItensVetor, MAX_ITENS);
        printf("-----------------------------------------\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limparBuffer();
        printf("\n");
        
        switch(opcao) {
            case 1: inserirItemVetor(); break;
            case 2: removerItemVetor(); break;
            case 3: listarItensVetor(); break;
            case 4: buscarSequencialVetor(); break;
            case 5: ordenarVetor(); break;
            case 6: buscarBinariaVetor(); break;
            case 0: break;
            default: printf("Opção inválida!\n");
        }
        
        if(opcao != 0) {
            printf("\nPressione ENTER...");
            getchar();
        }
        
    } while(opcao != 0);
}
// IMPLEMENTAÇÃO - OPERAÇÕES COM VETOR
/*
 * Insere um item no vetor (lista sequencial)
 * Complexidade: O(1)
 */
void inserirItemVetor() {
    if(totalItensVetor >= MAX_ITENS) {
        printf("ERRO: Mochila cheia!\n");
        return;
    }
    
    Item novoItem;
    
    printf("-------------------------------------------\n");
    printf("        Inserir Item - VETOR\n");
    printf("-------------------------------------------\n");
    
    printf("Nome do item: ");
    fgets(novoItem.nome, 30, stdin);
    novoItem.nome[strcspn(novoItem.nome, "\n")] = '\0';
    
    printf("Tipo (arma/munição/cura/ferramenta): ");
    fgets(novoItem.tipo, 20, stdin);
    novoItem.tipo[strcspn(novoItem.tipo, "\n")] = '\0';
    
    printf("Quantidade: ");
    scanf("%d", &novoItem.quantidade);
    limparBuffer();
    
    if(novoItem.quantidade <= 0) {
        printf("ERRO: Quantidade inválida!\n");
        return;
    }
    
    inventarioVetor[totalItensVetor] = novoItem;
    totalItensVetor++;
    
    printf("\n✓ Item '%s' inserido com sucesso!\n", novoItem.nome);
}

/*
 * Remove um item do vetor por nome
 * Complexidade: O(n) - necessário reorganizar o vetor
 */
void removerItemVetor() {
    if(totalItensVetor == 0) {
        printf("AVISO: Inventário vazio!\n");
        return;
    }
    
    char nomeBusca[30];
    int encontrado = -1;
    
    printf("-------------------------------------------\n");
    printf("        Remover Item - VETOR\n");
    printf("-------------------------------------------\n");
    printf("Nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    // Busca o item
    for(int i = 0; i < totalItensVetor; i++) {
        if(strcmp(inventarioVetor[i].nome, nomeBusca) == 0) {
            encontrado = i;
            break;
        }
    }
    
    if(encontrado == -1) {
        printf("ERRO: Item não encontrado!\n");
        return;
    }
    
    // Reorganiza o vetor
    for(int i = encontrado; i < totalItensVetor - 1; i++) {
        inventarioVetor[i] = inventarioVetor[i + 1];
    }
    
    totalItensVetor--;
    printf("✓ Item '%s' removido com sucesso!\n", nomeBusca);
}

/*
 * Lista todos os itens do vetor
 * Complexidade: O(n)
 */
void listarItensVetor() {
    printf("-----------------------------------------\n");
    printf("      Itens no Inventário - VETOR\n");
    printf("-----------------------------------------\n");
    
    if(totalItensVetor == 0) {
        printf("Inventário vazio!\n");
        return;
    }
    
    for(int i = 0; i < totalItensVetor; i++) {
        printf("\n[%d] %s\n", i + 1, inventarioVetor[i].nome);
        printf("    Tipo: %s\n", inventarioVetor[i].tipo);
        printf("    Quantidade: %d\n", inventarioVetor[i].quantidade);
    }
    
    printf("\n-----------------------------------------\n");
    printf("Total: %d/%d itens\n", totalItensVetor, MAX_ITENS);
    printf("-----------------------------------------\n");
}

/*
 * Busca sequencial no vetor
 * Complexidade: O(n) - pior caso percorre todo o vetor
 */
void buscarSequencialVetor() {
    if(totalItensVetor == 0) {
        printf("AVISO: Inventário vazio!\n");
        return;
    }
    
    char nomeBusca[30];
    comparacoesSequencial = 0;
    
    printf("-------------------------------------------\n");
    printf("    Busca Sequencial - VETOR\n");
    printf("-------------------------------------------\n");
    printf("Nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    clock_t inicio = clock();
    
    int encontrado = -1;
    for(int i = 0; i < totalItensVetor; i++) {
        comparacoesSequencial++;
        if(strcmp(inventarioVetor[i].nome, nomeBusca) == 0) {
            encontrado = i;
            break;
        }
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000;
    
    if(encontrado != -1) {
        printf("\n✓ Item ENCONTRADO!\n");
        printf("-------------------------------------------\n");
        printf("Nome: %s\n", inventarioVetor[encontrado].nome);
        printf("Tipo: %s\n", inventarioVetor[encontrado].tipo);
        printf("Quantidade: %d\n", inventarioVetor[encontrado].quantidade);
        printf("Posição: %d\n", encontrado + 1);
    } else {
        printf("\n✗ Item NÃO encontrado!\n");
    }
    
    printf("-------------------------------------------\n");
    printf("Comparações realizadas: %d\n", comparacoesSequencial);
    printf("Tempo de busca: %.4f ms\n", tempo);
    printf("-------------------------------------------\n");
}

/*
 * Ordena o vetor usando Bubble Sort
 * Complexidade: O(n²)
 */
void ordenarVetor() {
    if(totalItensVetor == 0) {
        printf("AVISO: Inventário vazio!\n");
        return;
    }
    
    printf("-------------------------------------------\n");
    printf("    Ordenando Vetor (Bubble Sort)\n");
    printf("-------------------------------------------\n");
    
    clock_t inicio = clock();
    
    // Bubble Sort por nome
    for(int i = 0; i < totalItensVetor - 1; i++) {
        for(int j = 0; j < totalItensVetor - i - 1; j++) {
            if(strcmp(inventarioVetor[j].nome, inventarioVetor[j + 1].nome) > 0) {
                Item temp = inventarioVetor[j];
                inventarioVetor[j] = inventarioVetor[j + 1];
                inventarioVetor[j + 1] = temp;
            }
        }
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000;
    
    printf("✓ Vetor ordenado com sucesso!\n");
    printf("Tempo de ordenação: %.4f ms\n", tempo);
    printf("-------------------------------------------\n");
    
    listarItensVetor();
}

/*
 * Busca binária no vetor (requer vetor ordenado)
 * Complexidade: O(log n) - muito mais eficiente que busca sequencial
 */
void buscarBinariaVetor() {
    if(totalItensVetor == 0) {
        printf("AVISO: Inventário vazio!\n");
        return;
    }
    
    char nomeBusca[30];
    comparacoesBinaria = 0;
    
    printf("-------------------------------------------\n");
    printf("    Busca Binária - VETOR\n");
    printf("-------------------------------------------\n");
    printf("ATENÇÃO: O vetor deve estar ordenado!\n");
    printf("-------------------------------------------\n");
    printf("Nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    clock_t inicio = clock();
    
    int esquerda = 0;
    int direita = totalItensVetor - 1;
    int encontrado = -1;
    
    while(esquerda <= direita) {
        comparacoesBinaria++;
        int meio = esquerda + (direita - esquerda) / 2;
        int comparacao = strcmp(inventarioVetor[meio].nome, nomeBusca);
        
        if(comparacao == 0) {
            encontrado = meio;
            break;
        }
        
        if(comparacao < 0) {
            esquerda = meio + 1;
        } else {
            direita = meio - 1;
        }
    }
    
    clock_t fim = clock();
    double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000;
    
    if(encontrado != -1) {
        printf("\n✓ Item ENCONTRADO!\n");
        printf("-------------------------------------------\n");
        printf("Nome: %s\n", inventarioVetor[encontrado].nome);
        printf("Tipo: %s\n", inventarioVetor[encontrado].tipo);
        printf("Quantidade: %d\n", inventarioVetor[encontrado].quantidade);
        printf("Posição: %d\n", encontrado + 1);
    } else {
        printf("\n✗ Item NÃO encontrado!\n");
    }
    
    printf("-------------------------------------------\n");
    printf("Comparações realizadas: %d\n", comparacoesBinaria);
    printf("Tempo de busca: %.4f ms\n", tempo);
    printf("-------------------------------------------\n");
}
// IMPLEMENTAÇÃO - MENU LISTA ENCADEADA
void menuLista() {
    int opcao;
    
    do {
        printf("\n-----------------------------------------\n");
        printf("   Menu - Mochila com LISTA ENCADEADA\n");
        printf("-----------------------------------------\n");
        printf("1 - Inserir item\n");
        printf("2 - Remover item\n");
        printf("3 - Listar todos os itens\n");
        printf("4 - Buscar item (Busca Sequencial)\n");
        printf("0 - Voltar ao menu principal\n");
        printf("-----------------------------------------\n");
        printf("Itens na lista: %d\n", totalItensLista);
        printf("-----------------------------------------\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        limparBuffer();
        printf("\n");
        
        switch(opcao) {
            case 1: inserirItemLista(); break;
            case 2: removerItemLista(); break;
            case 3: listarItensLista(); break;
            case 4: buscarSequencialLista(); break;
            case 0: break;
            default: printf("Opção inválida!\n");
        }
        
        if(opcao != 0) {
            printf("\nPressione ENTER...");
            getchar();
        }
        
    } while(opcao != 0);
}
// IMPLEMENTAÇÃO - OPERAÇÕES COM LISTA ENCADEADA
/*
 * Insere um item no início da lista encadeada
 * Complexidade: O(1) - inserção sempre no início
 */
void inserirItemLista() {
    printf("-------------------------------------------\n");
    printf("    Inserir Item - LISTA ENCADEADA\n");
    printf("-------------------------------------------\n");
    
    // Aloca memória para o novo nó
    No* novoNo = (No*)malloc(sizeof(No));
    if(novoNo == NULL) {
        printf("ERRO: Falha ao alocar memória!\n");
        return;
    }
    
    printf("Nome do item: ");
    fgets(novoNo->dados.nome, 30, stdin);
    novoNo->dados.nome[strcspn(novoNo->dados.nome, "\n")] = '\0';
    
    printf("Tipo (arma/munição/cura/ferramenta): ");
    fgets(novoNo->dados.tipo, 20, stdin);
    novoNo->dados.tipo[strcspn(novoNo->dados.tipo, "\n")] = '\0';
    
    printf("Quantidade: ");
    scanf("%d", &novoNo->dados.quantidade);
    limparBuffer();
    
    if(novoNo->dados.quantidade <= 0) {
        printf("ERRO: Quantidade inválida!\n");
        free(novoNo);
        return;
    }
    
    // Insere no início da lista
    novoNo->proximo = inicioLista;
    inicioLista = novoNo;
    totalItensLista++;
    
    printf("\n✓ Item '%s' inserido com sucesso!\n", novoNo->dados.nome);
}

/*
 * Remove um item da lista encadeada por nome
 * Complexidade: O(n) - necessário percorrer a lista
 */
void removerItemLista() {
    if(inicioLista == NULL) {
        printf("AVISO: Inventário vazio!\n");
        return;
    }
    
    char nomeBusca[30];
    
    printf("-------------------------------------------\n");
    printf("    Remover Item - LISTA ENCADEADA\n");
    printf("-------------------------------------------\n");
    printf("Nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    No* atual = inicioLista;
    No* anterior = NULL;
    
    // Busca o item na lista
    while(atual != NULL) {
        if(strcmp(atual->dados.nome, nomeBusca) == 0) {
            // Remove o nó
            if(anterior == NULL) {
                // Remove o primeiro nó
                inicioLista = atual->proximo;
            } else {
                // Remove nó do meio ou fim
                anterior->proximo = atual->proximo;
            }
            
            free(atual);
            totalItensLista--;
            printf("✓ Item '%s' removido com sucesso!\n", nomeBusca);
            return;
        }
        
        anterior = atual;
        atual = atual->proximo;
    }
    
    printf("ERRO: Item não encontrado!\n");
}

/*
 * Lista todos os itens da lista encadeada
 * Complexidade: O(n)
 */
void listarItensLista() {
    printf("-----------------------------------------\n");
    printf("  Itens no Inventário - LISTA ENCADEADA\n");
    printf("-----------------------------------------\n");
    
    if(inicioLista == NULL) {
        printf("Inventário vazio!\n");
        return;
    }
    
    No* atual = inicioLista;
    int contador = 1;
    
    while(atual != NULL) {
        printf("\n[%d] %s\n", contador, atual->dados.nome);
        printf("    Tipo: %s\n", atual->dados.tipo);
        printf("    Quantidade: %d\n", atual->dados.quantidade);
        
        atual = atual->proximo;
        contador++;
    }
    
    printf("\n-----------------------------------------\n");
    printf("Total: %d itens\n", totalItensLista);
    printf("-----------------------------------------\n");
}

/*
 * Busca sequencial na lista encadeada
 * Complexidade: O(n)
 */
void buscarSequencialLista() {
    if(inicioLista == NULL) {
        printf("AVISO: Inventário vazio!\n");
        return;
    }
    
    char nomeBusca[30];
    int comparacoes = 0;
    
    printf("-------------------------------------------\n");
    printf("  Busca Sequencial - LISTA ENCADEADA\n");
    printf("-------------------------------------------\n");
    printf("Nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    clock_t inicio = clock();
    
    No* atual = inicioLista;
    int posicao = 0;
    int encontrado = 0;
    
    while(atual != NULL) {
        comparacoes++;
        posicao++;
        
        if(strcmp(atual->dados.nome, nomeBusca) == 0) {
            clock_t fim = clock();
            double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000;
            
            printf("\n✓ Item ENCONTRADO!\n");
            printf("-------------------------------------------\n");
            printf("Nome: %s\n", atual->dados.nome);
            printf("Tipo: %s\n", atual->dados.tipo);
            printf("Quantidade: %d\n", atual->dados.quantidade);
            printf("Posição: %d\n", posicao);
            printf("-------------------------------------------\n");
            printf("Comparações realizadas: %d\n", comparacoes);
            printf("Tempo de busca: %.4f ms\n", tempo);
            printf("-------------------------------------------\n");
            encontrado = 1;
            break;
        }
        
        atual = atual->proximo;
    }
    
    if(!encontrado) {
        clock_t fim = clock();
        double tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000;
        
        printf("\n✗ Item NÃO encontrado!\n");
        printf("-------------------------------------------\n");
        printf("Comparações realizadas: %d\n", comparacoes);
        printf("Tempo de busca: %.4f ms\n", tempo);
        printf("-------------------------------------------\n");
    }
}

/*
 * Libera toda a memória alocada para a lista encadeada
 * Importante: evita memory leaks
 */
void liberarLista() {
    No* atual = inicioLista;
    No* proximo;
    
    while(atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    
    inicioLista = NULL;
    totalItensLista = 0;
}
// IMPLEMENTAÇÃO - COMPARAÇÃO DE DESEMPENHO
/*
 * Compara o desempenho entre as estruturas de dados
 * Mostra estatísticas e análise comparativa
 */
void compararDesempenho() {
    printf("-----------------------------------------\n");
    printf("      Comparação de Desempenho\n");
    printf("-----------------------------------------\n\n");
    
    printf("┌─────────────────────────────────────────┐\n");
    printf("│         VETOR (Lista Sequencial)        │\n");
    printf("├─────────────────────────────────────────┤\n");
    printf("│ Itens armazenados: %-20d │\n", totalItensVetor);
    printf("│ Capacidade máxima: %-20d │\n", MAX_ITENS);
    printf("│ Espaço ocupado: %d/%d (%.1f%%)%11s │\n", 
           totalItensVetor, MAX_ITENS, 
           (totalItensVetor * 100.0) / MAX_ITENS, "");
    printf("└─────────────────────────────────────────┘\n\n");
    
    printf("Características:\n");
    printf("  ✓ Acesso direto por índice: O(1)\n");
    printf("  ✓ Inserção no final: O(1)\n");
    printf("  ✗ Remoção: O(n) - requer reorganização\n");
    printf("  ✓ Busca sequencial: O(n)\n");
    printf("  ✓ Busca binária (ordenado): O(log n)\n");
    printf("  ✓ Memória: Alocação estática e contígua\n\n");
    
    printf("┌─────────────────────────────────────────┐\n");
    printf("│          LISTA ENCADEADA                │\n");
    printf("├─────────────────────────────────────────┤\n");
    printf("│ Itens armazenados: %-20d │\n", totalItensLista);
    printf("│ Capacidade: Dinâmica (limitada pela RAM)│\n");
    printf("└─────────────────────────────────────────┘\n\n");
    
    printf("Características:\n");
    printf("  ✗ Acesso por índice: O(n)\n");
    printf("  ✓ Inserção no início: O(1)\n");
    printf("  ✓ Remoção: O(n) - sem reorganização\n");
    printf("  ✗ Busca sequencial: O(n)\n");
    printf("  ✗ Busca binária: Não aplicável\n");
    printf("  ✓ Memória: Alocação dinâmica e distribuída\n\n");
    
    printf("-----------------------------------------\n");
    printf("           ANÁLISE COMPARATIVA\n");
    printf("-----------------------------------------\n\n");
    
    printf("QUANDO USAR VETOR:\n");
    printf("  • Número de itens conhecido ou limitado\n");
    printf("  • Acesso frequente por índice\n");
    printf("  • Necessidade de busca rápida (com ordenação)\n");
    printf("  • Operações de listagem frequentes\n\n");
    
    printf("QUANDO USAR LISTA ENCADEADA:\n");
    printf("  • Número de itens variável e imprevisível\n");
    printf("  • Inserções/remoções frequentes\n");
    printf("  • Memória limitada ou fragmentada\n");
    printf("  • Não há necessidade de acesso por índice\n\n");
    
    if(comparacoesSequencial > 0 || comparacoesBinaria > 0) {
        printf("-----------------------------------------\n");
        printf("      ESTATÍSTICAS DE BUSCA (VETOR)\n");
        printf("-----------------------------------------\n");
        if(comparacoesSequencial > 0) {
            printf("Busca Sequencial: %d comparações\n", comparacoesSequencial);
        }
        if(comparacoesBinaria > 0) {
            printf("Busca Binária: %d comparações\n", comparacoesBinaria);
        }
        if(comparacoesSequencial > 0 && comparacoesBinaria > 0) {
            printf("\nMelhoria: %.1f%% menos comparações com busca binária\n",
                   ((comparacoesSequencial - comparacoesBinaria) * 100.0) / comparacoesSequencial);
        }
        printf("-----------------------------------------\n");
    }
}