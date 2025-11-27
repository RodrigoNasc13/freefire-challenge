#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

// Definição da estrutura Item para armazenar dados dos itens do inventário
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// Constantes do sistema
#define MAX_ITENS 10
#define TEMPO_ESPERA 1

// Variáveis globais
Item inventario[MAX_ITENS];
int totalItens = 0;

// Protótipos das funções
void inserirItem();
void removerItem();
void listarItens();
void buscarItem();
void exibirMenu();
void limparBuffer();
void pausar();

/*
 * Função principal - Controla o fluxo do programa
 */
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int opcao;
    
    printf("-----------------------------------------\n");
    printf("  Sistema de inventário - free fire\n");
    printf("-----------------------------------------\n\n");
    
    do {
        exibirMenu();
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        limparBuffer();
        
        printf("\n");
        
        switch(opcao) {
            case 1:
                inserirItem();
                break;
            case 2:
                removerItem();
                break;
            case 3:
                listarItens();
                break;
            case 4:
                buscarItem();
                break;
            case 0:
                printf("Encerrando o sistema...\n");
                printf("Obrigado por jogar!\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
        
        if(opcao != 0) {
            pausar();
        }
        
    } while(opcao != 0);
    
    return 0;
}

/*
 * Exibe o menu principal do sistema
 */
void exibirMenu() {
    printf("\n-----------------------------------------\n");
    printf("              Menu Principal\n");
    printf("-----------------------------------------\n");
    printf("1 - Cadastrar item na mochila\n");
    printf("2 - Remover item da mochila\n");
    printf("3 - Listar todos os itens\n");
    printf("4 - Buscar item especifico\n");
    printf("0 - Sair do sistema\n");
    printf("-----------------------------------------\n");
    printf("Itens no inventario: %d/%d\n", totalItens, MAX_ITENS);
    printf("-----------------------------------------\n");
}

/*
 * Insere um novo item no inventário
 * Verifica se há espaço disponível antes de adicionar
 */
void inserirItem() {
    // Verifica se o inventário está cheio
    if(totalItens >= MAX_ITENS) {
        printf("ERRO: Mochila cheia! Remova itens antes de adicionar novos.\n");
        return;
    }
    
    Item novoItem;
    
    printf("-----------------------------------------\n");
    printf("        Cadastrar novo item\n");
    printf("-----------------------------------------\n");
    
    // Leitura do nome do item
    printf("Nome do item: ");
    fgets(novoItem.nome, 30, stdin);
    novoItem.nome[strcspn(novoItem.nome, "\n")] = '\0'; // Remove o \n
    
    // Leitura do tipo do item
    printf("Tipo (arma/municao/cura/ferramenta): ");
    fgets(novoItem.tipo, 20, stdin);
    novoItem.tipo[strcspn(novoItem.tipo, "\n")] = '\0';
    
    // Leitura da quantidade
    printf("Quantidade: ");
    scanf("%d", &novoItem.quantidade);
    limparBuffer();
    
    // Validação da quantidade
    if(novoItem.quantidade <= 0) {
        printf("Erro: quantidade deve ser maior que zero!\n");
        return;
    }
    
    // Adiciona o item ao inventário
    inventario[totalItens] = novoItem;
    totalItens++;
    
    printf("\nSucesso: item '%s' adicionado ao inventário!\n", novoItem.nome);
    
    // Lista os itens após a inserção
    printf("\n");
    listarItens();
}

/*
 * Remove um item do inventário baseado no nome
 * Reorganiza o vetor após a remoção
 */
void removerItem() {
    if(totalItens == 0) {
        printf("Aviso: inventário vazio! Não há itens para remover.\n");
        return;
    }
    
    char nomeBusca[30];
    int encontrado = -1;
    
    printf("-----------------------------------------\n");
    printf("           Remover item\n");
    printf("-----------------------------------------\n");
    printf("Nome do item a remover: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    // Busca o item no inventário
    for(int i = 0; i < totalItens; i++) {
        if(strcmp(inventario[i].nome, nomeBusca) == 0) {
            encontrado = i;
            break;
        }
    }
    
    // Verifica se o item foi encontrado
    if(encontrado == -1) {
        printf("Erro: item '%s' nao encontrado no inventário!\n", nomeBusca);
        return;
    }
    
    // Remove o item reorganizando o vetor
    printf("\nRemovendo item '%s'...\n", inventario[encontrado].nome);
    
    for(int i = encontrado; i < totalItens - 1; i++) {
        inventario[i] = inventario[i + 1];
    }
    
    totalItens--;
    printf("Sucesso: item removido do inventário!\n");
    
    // Lista os itens após a remoção
    printf("\n");
    listarItens();
}

/*
 * Lista todos os itens cadastrados no inventário
 * Exibe informações detalhadas de cada item
 */
void listarItens() {
    printf("-----------------------------------------\n");
    printf("        Itens no inventário\n");
    printf("-----------------------------------------\n");
    
    if(totalItens == 0) {
        printf("Inventário vazio!\n");
        printf("-----------------------------------------\n");
        return;
    }
    
    for(int i = 0; i < totalItens; i++) {
        printf("\nItem %d:\n", i + 1);
        printf("  Nome: %s\n", inventario[i].nome);
        printf("  Tipo: %s\n", inventario[i].tipo);
        printf("  Quantidade: %d\n", inventario[i].quantidade);
        printf("----------------------------------------\n");
    }
    
    printf("Total de itens: %d/%d\n", totalItens, MAX_ITENS);
    printf("-----------------------------------------\n");
}

/*
 * Busca sequencial de um item no inventário pelo nome
 * Exibe os dados do item se encontrado
 */
void buscarItem() {
    if(totalItens == 0) {
        printf("Aviso: inventário vazio! Não há itens para buscar.\n");
        return;
    }
    
    char nomeBusca[30];
    int encontrado = -1;
    
    printf("-----------------------------------------\n");
    printf("           Buscar item\n");
    printf("-----------------------------------------\n");
    printf("Nome do item a buscar: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    // Busca sequencial no vetor
    for(int i = 0; i < totalItens; i++) {
        if(strcmp(inventario[i].nome, nomeBusca) == 0) {
            encontrado = i;
            break;
        }
    }
    
    // Exibe resultado da busca
    if(encontrado != -1) {
        printf("\nSucesso: item encontrado!\n");
        printf("-----------------------------------------\n");
        printf("Nome: %s\n", inventario[encontrado].nome);
        printf("Tipo: %s\n", inventario[encontrado].tipo);
        printf("Quantidade: %d\n", inventario[encontrado].quantidade);
        printf("Posição no inventario: %d\n", encontrado + 1);
        printf("-----------------------------------------\n");
    } else {
        printf("\nErro: item '%s' nao encontrado no inventário!\n", nomeBusca);
    }
}

/*
 * Limpa o buffer do teclado para evitar problemas com scanf
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/*
 * Pausa a execução e aguarda interação do usuário
 */
void pausar() {
    printf("\nPressione enter para continuar...");
    getchar();
    
    // Limpa a tela (específico para Windows)
    system("cls");
}