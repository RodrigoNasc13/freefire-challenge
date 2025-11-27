#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

// ============================================
// ESTRUTURAS
// ============================================
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

typedef struct No {
    Item dados;
    struct No* proximo;
} No;

typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

// ============================================
// CONSTANTES E GLOBAIS
// ============================================
#define MAX_ITENS 10
#define MAX_COMPONENTES 20

Item inventarioVetor[MAX_ITENS];
int totalItensVetor = 0;
No* inicioLista = NULL;
int totalItensLista = 0;
Componente torreComponentes[MAX_COMPONENTES];
int totalComponentes = 0;
int comparacoesSequencial = 0, comparacoesBinaria = 0, comparacoesOrdenacao = 0;

// ============================================
// PROTÓTIPOS
// ============================================
void limparBuffer();
void pausar();
void exibirMenu(const char* titulo, const char* opcoes[], int numOpcoes, int contador, int max);
void exibirResultadoBusca(int encontrado, void* dados, int tipo, int comparacoes, double tempo);
void menuVetor();
void menuLista();
void menuTorreResgate();
void compararDesempenho();

// ============================================
// FUNÇÕES UTILITÁRIAS
// ============================================
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar() {
    printf("\n⏸️  Pressione ENTER para continuar...");
    getchar();
    system("cls");
}

void exibirMenu(const char* titulo, const char* opcoes[], int numOpcoes, int contador, int max) {
    printf("\n╔═════════════════════════════════════════╗\n");
    printf("║ %-39s ║\n", titulo);
    printf("╠═════════════════════════════════════════╣\n");
    for(int i = 0; i < numOpcoes; i++) {
        printf("║ %-39s ║\n", opcoes[i]);
    }
    if(contador >= 0) {
        printf("╠═════════════════════════════════════════╣\n");
        printf("║ Itens: %2d/%-2d%27s ║\n", contador, max, "");
    }
    printf("╚═════════════════════════════════════════╝\n");
}

void exibirResultadoBusca(int encontrado, void* dados, int tipo, int comparacoes, double tempo) {
    if(encontrado >= 0) {
        printf("\n✓ Item ENCONTRADO!\n");
        printf("-------------------------------------------\n");
        if(tipo == 0) { // Item
            Item* item = (Item*)dados;
            printf("Nome: %s\nTipo: %s\nQuantidade: %d\nPosição: %d\n", 
                   item->nome, item->tipo, item->quantidade, encontrado + 1);
        } else { // Componente
            Componente* comp = (Componente*)dados;
            printf("Nome: %s\nTipo: %s\nPrioridade: %d/10\nPosição: %d\n",
                   comp->nome, comp->tipo, comp->prioridade, encontrado + 1);
        }
    } else {
        printf("\n✗ Item NÃO encontrado!\n");
    }
    printf("-------------------------------------------\n");
    printf("Comparações: %d | Tempo: %.4f ms\n", comparacoes, tempo);
    printf("-------------------------------------------\n");
}

// ============================================
// OPERAÇÕES GENÉRICAS
// ============================================
void lerString(char* destino, int tamanho, const char* prompt) {
    printf("%s", prompt);
    fgets(destino, tamanho, stdin);
    destino[strcspn(destino, "\n")] = '\0';
}

int lerInteiro(const char* prompt, int min, int max) {
    int valor;
    printf("%s", prompt);
    scanf("%d", &valor);
    limparBuffer();
    return (valor >= min && valor <= max) ? valor : -1;
}

// ============================================
// MENU VETOR
// ============================================
void inserirItemVetor() {
    if(totalItensVetor >= MAX_ITENS) {
        printf("❌ Mochila cheia!\n");
        return;
    }
    
    Item item;
    lerString(item.nome, 30, "Nome: ");
    lerString(item.tipo, 20, "Tipo: ");
    item.quantidade = lerInteiro("Quantidade: ", 1, 999);
    
    if(item.quantidade < 0) {
        printf("❌ Quantidade inválida!\n");
        return;
    }
    
    inventarioVetor[totalItensVetor++] = item;
    printf("\n✅ Item '%s' inserido!\n", item.nome);
}

void removerItemVetor() {
    if(totalItensVetor == 0) {
        printf("⚠️  Inventário vazio!\n");
        return;
    }
    
    char nome[30];
    lerString(nome, 30, "Nome do item: ");
    
    for(int i = 0; i < totalItensVetor; i++) {
        if(strcmp(inventarioVetor[i].nome, nome) == 0) {
            for(int j = i; j < totalItensVetor - 1; j++) {
                inventarioVetor[j] = inventarioVetor[j + 1];
            }
            totalItensVetor--;
            printf("✅ Item removido!\n");
            return;
        }
    }
    printf("❌ Item não encontrado!\n");
}

void listarItensVetor() {
    printf("\n═══════ INVENTÁRIO - VETOR ═══════\n");
    if(totalItensVetor == 0) {
        printf("Vazio!\n");
        return;
    }
    for(int i = 0; i < totalItensVetor; i++) {
        printf("\n[%d] %s | %s | Qtd: %d\n", i+1, inventarioVetor[i].nome, 
               inventarioVetor[i].tipo, inventarioVetor[i].quantidade);
    }
    printf("\n═══════ Total: %d/%d ═══════\n", totalItensVetor, MAX_ITENS);
}

void buscarSequencialVetor() {
    if(totalItensVetor == 0) return;
    
    char nome[30];
    lerString(nome, 30, "Buscar: ");
    
    comparacoesSequencial = 0;
    clock_t inicio = clock();
    int encontrado = -1;
    
    for(int i = 0; i < totalItensVetor; i++) {
        comparacoesSequencial++;
        if(strcmp(inventarioVetor[i].nome, nome) == 0) {
            encontrado = i;
            break;
        }
    }
    
    double tempo = ((double)(clock() - inicio) / CLOCKS_PER_SEC) * 1000;
    exibirResultadoBusca(encontrado, encontrado >= 0 ? &inventarioVetor[encontrado] : NULL, 
                        0, comparacoesSequencial, tempo);
}

void ordenarVetor() {
    if(totalItensVetor == 0) return;
    
    clock_t inicio = clock();
    for(int i = 0; i < totalItensVetor - 1; i++) {
        for(int j = 0; j < totalItensVetor - i - 1; j++) {
            if(strcmp(inventarioVetor[j].nome, inventarioVetor[j + 1].nome) > 0) {
                Item temp = inventarioVetor[j];
                inventarioVetor[j] = inventarioVetor[j + 1];
                inventarioVetor[j + 1] = temp;
            }
        }
    }
    printf("✅ Ordenado! Tempo: %.4f ms\n", ((double)(clock() - inicio) / CLOCKS_PER_SEC) * 1000);
    listarItensVetor();
}

void buscarBinariaVetor() {
    if(totalItensVetor == 0) return;
    
    char nome[30];
    lerString(nome, 30, "Buscar (vetor ordenado): ");
    
    comparacoesBinaria = 0;
    clock_t inicio = clock();
    int esq = 0, dir = totalItensVetor - 1, encontrado = -1;
    
    while(esq <= dir) {
        comparacoesBinaria++;
        int meio = esq + (dir - esq) / 2;
        int cmp = strcmp(inventarioVetor[meio].nome, nome);
        
        if(cmp == 0) {
            encontrado = meio;
            break;
        }
        cmp < 0 ? (esq = meio + 1) : (dir = meio - 1);
    }
    
    double tempo = ((double)(clock() - inicio) / CLOCKS_PER_SEC) * 1000;
    exibirResultadoBusca(encontrado, encontrado >= 0 ? &inventarioVetor[encontrado] : NULL,
                        0, comparacoesBinaria, tempo);
}

void menuVetor() {
    const char* opcoes[] = {
        "1 - Inserir", "2 - Remover", "3 - Listar", 
        "4 - Buscar Sequencial", "5 - Ordenar", "6 - Buscar Binária", "0 - Voltar"
    };
    int op;
    do {
        exibirMenu("Mochila VETOR", opcoes, 7, totalItensVetor, MAX_ITENS);
        op = lerInteiro("Escolha: ", 0, 6);
        
        switch(op) {
            case 1: inserirItemVetor(); break;
            case 2: removerItemVetor(); break;
            case 3: listarItensVetor(); break;
            case 4: buscarSequencialVetor(); break;
            case 5: ordenarVetor(); break;
            case 6: buscarBinariaVetor(); break;
        }
        if(op != 0) { printf("\nENTER..."); getchar(); }
    } while(op != 0);
}

// ============================================
// MENU LISTA ENCADEADA
// ============================================
void inserirItemLista() {
    No* novo = (No*)malloc(sizeof(No));
    if(!novo) return;
    
    lerString(novo->dados.nome, 30, "Nome: ");
    lerString(novo->dados.tipo, 20, "Tipo: ");
    novo->dados.quantidade = lerInteiro("Quantidade: ", 1, 999);
    
    if(novo->dados.quantidade < 0) {
        free(novo);
        return;
    }
    
    novo->proximo = inicioLista;
    inicioLista = novo;
    totalItensLista++;
    printf("✅ Item inserido!\n");
}

void removerItemLista() {
    if(!inicioLista) return;
    
    char nome[30];
    lerString(nome, 30, "Nome: ");
    
    No *atual = inicioLista, *anterior = NULL;
    while(atual) {
        if(strcmp(atual->dados.nome, nome) == 0) {
            if(anterior) anterior->proximo = atual->proximo;
            else inicioLista = atual->proximo;
            free(atual);
            totalItensLista--;
            printf("✅ Removido!\n");
            return;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    printf("❌ Não encontrado!\n");
}

void listarItensLista() {
    printf("\n═══════ INVENTÁRIO - LISTA ═══════\n");
    if(!inicioLista) {
        printf("Vazio!\n");
        return;
    }
    No* atual = inicioLista;
    int i = 1;
    while(atual) {
        printf("[%d] %s | %s | Qtd: %d\n", i++, atual->dados.nome, 
               atual->dados.tipo, atual->dados.quantidade);
        atual = atual->proximo;
    }
    printf("═══════ Total: %d ═══════\n", totalItensLista);
}

void buscarSequencialLista() {
    if(!inicioLista) return;
    
    char nome[30];
    lerString(nome, 30, "Buscar: ");
    
    int comp = 0, pos = 0;
    clock_t inicio = clock();
    No* atual = inicioLista;
    
    while(atual) {
        comp++;
        pos++;
        if(strcmp(atual->dados.nome, nome) == 0) {
            double tempo = ((double)(clock() - inicio) / CLOCKS_PER_SEC) * 1000;
            exibirResultadoBusca(pos - 1, &atual->dados, 0, comp, tempo);
            return;
        }
        atual = atual->proximo;
    }
    
    double tempo = ((double)(clock() - inicio) / CLOCKS_PER_SEC) * 1000;
    exibirResultadoBusca(-1, NULL, 0, comp, tempo);
}

void liberarLista() {
    No *atual = inicioLista, *proximo;
    while(atual) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    inicioLista = NULL;
    totalItensLista = 0;
}

void menuLista() {
    const char* opcoes[] = {
        "1 - Inserir", "2 - Remover", "3 - Listar", "4 - Buscar", "0 - Voltar"
    };
    int op;
    do {
        exibirMenu("Mochila LISTA ENCADEADA", opcoes, 5, totalItensLista, -1);
        op = lerInteiro("Escolha: ", 0, 4);
        
        switch(op) {
            case 1: inserirItemLista(); break;
            case 2: removerItemLista(); break;
            case 3: listarItensLista(); break;
            case 4: buscarSequencialLista(); break;
        }
        if(op != 0) { printf("\nENTER..."); getchar(); }
    } while(op != 0);
}

// ============================================
// TORRE DE RESGATE (NÍVEL MESTRE)
// ============================================
void cadastrarComponente() {
    if(totalComponentes >= MAX_COMPONENTES) {
        printf("❌ Capacidade máxima!\n");
        return;
    }
    
    Componente comp;
    lerString(comp.nome, 30, "Nome: ");
    lerString(comp.tipo, 20, "Tipo: ");
    comp.prioridade = lerInteiro("Prioridade (1-10): ", 1, 10);
    
    if(comp.prioridade < 0) {
        printf("❌ Prioridade inválida!\n");
        return;
    }
    
    torreComponentes[totalComponentes++] = comp;
    printf("✅ Componente '%s' cadastrado! (%d/%d)\n", comp.nome, totalComponentes, MAX_COMPONENTES);
}

void mostrarComponentes() {
    printf("\n╔══════ COMPONENTES DA TORRE ══════╗\n");
    if(totalComponentes == 0) {
        printf("⚠️  Nenhum componente!\n");
        return;
    }
    for(int i = 0; i < totalComponentes; i++) {
        printf("[%d] %s | %s | P:%d\n", i+1, torreComponentes[i].nome,
               torreComponentes[i].tipo, torreComponentes[i].prioridade);
    }
    printf("╚═══════ Total: %d/%d ═══════╝\n", totalComponentes, MAX_COMPONENTES);
}

void ordenarComponentes(int tipo) {
    comparacoesOrdenacao = 0;
    clock_t inicio = clock();
    
    if(tipo == 0) { // Bubble Sort - Nome
        for(int i = 0; i < totalComponentes - 1; i++) {
            for(int j = 0; j < totalComponentes - i - 1; j++) {
                comparacoesOrdenacao++;
                if(strcmp(torreComponentes[j].nome, torreComponentes[j+1].nome) > 0) {
                    Componente temp = torreComponentes[j];
                    torreComponentes[j] = torreComponentes[j+1];
                    torreComponentes[j+1] = temp;
                }
            }
        }
    } else if(tipo == 1) { // Insertion Sort - Tipo
        for(int i = 1; i < totalComponentes; i++) {
            Componente chave = torreComponentes[i];
            int j = i - 1;
            while(j >= 0) {
                comparacoesOrdenacao++;
                if(strcmp(torreComponentes[j].tipo, chave.tipo) > 0) {
                    torreComponentes[j+1] = torreComponentes[j];
                    j--;
                } else {
                    break;
                }
            }
            torreComponentes[j+1] = chave;
        }
    } else { // Selection Sort - Prioridade
        for(int i = 0; i < totalComponentes - 1; i++) {
            int max = i;
            for(int j = i + 1; j < totalComponentes; j++) {
                comparacoesOrdenacao++;
                if(torreComponentes[j].prioridade > torreComponentes[max].prioridade) max = j;
            }
            if(max != i) {
                Componente temp = torreComponentes[i];
                torreComponentes[i] = torreComponentes[max];
                torreComponentes[max] = temp;
            }
        }
    }
    
    double tempo = ((double)(clock() - inicio) / CLOCKS_PER_SEC) * 1000;
    const char* nomes[] = {"NOME (Bubble)", "TIPO (Insertion)", "PRIORIDADE (Selection)"};
    printf("✅ Ordenado por %s\n", nomes[tipo]);
    printf("Comparações: %d | Tempo: %.4f ms\n", comparacoesOrdenacao, tempo);
    mostrarComponentes();
}

void buscaBinariaPorNome() {
    if(totalComponentes == 0) return;
    
    char nome[30];
    lerString(nome, 30, "Buscar componente: ");
    
    comparacoesBinaria = 0;
    clock_t inicio = clock();
    int esq = 0, dir = totalComponentes - 1, encontrado = -1;
    
    while(esq <= dir) {
        comparacoesBinaria++;
        int meio = esq + (dir - esq) / 2;
        int cmp = strcmp(torreComponentes[meio].nome, nome);
        
        if(cmp == 0) {
            encontrado = meio;
            break;
        }
        cmp < 0 ? (esq = meio + 1) : (dir = meio - 1);
    }
    
    double tempo = ((double)(clock() - inicio) / CLOCKS_PER_SEC) * 1000;
    exibirResultadoBusca(encontrado, encontrado >= 0 ? &torreComponentes[encontrado] : NULL,
                        1, comparacoesBinaria, tempo);
}

void montarTorreFinal() {
    if(totalComponentes < 5) {
        printf("❌ Mínimo 5 componentes! (%d/5)\n", totalComponentes);
        return;
    }
    
    printf("\n🚀 Montando torre");
    for(int i = 0; i < 5; i++) { printf("."); fflush(stdout); Sleep(300); }
    printf("\n\n🏆 TORRE MONTADA! Você escapou! 🎉\n");
    printf("Componentes: %d | Status: OPERACIONAL ✅\n", totalComponentes);
}

void menuTorreResgate() {
    const char* opcoes[] = {
        "1 - Cadastrar", "2 - Mostrar", "3 - Ordenar (Nome)", 
        "4 - Ordenar (Tipo)", "5 - Ordenar (Prioridade)",
        "6 - Buscar Binária", "7 - 🚀 Montar Torre", "0 - Voltar"
    };
    int op;
    do {
        exibirMenu("🏆 TORRE DE RESGATE - Mestre", opcoes, 8, totalComponentes, MAX_COMPONENTES);
        op = lerInteiro("Escolha: ", 0, 7);
        
        switch(op) {
            case 1: cadastrarComponente(); break;
            case 2: mostrarComponentes(); break;
            case 3: ordenarComponentes(0); break;
            case 4: ordenarComponentes(1); break;
            case 5: ordenarComponentes(2); break;
            case 6: buscaBinariaPorNome(); break;
            case 7: montarTorreFinal(); break;
        }
        if(op != 0) { printf("\nENTER..."); getchar(); }
    } while(op != 0);
}

// ============================================
// COMPARAÇÃO DE DESEMPENHO
// ============================================
void compararDesempenho() {
    printf("\n═══════ ANÁLISE COMPARATIVA ═══════\n\n");
    printf("VETOR: %d/%d itens\n", totalItensVetor, MAX_ITENS);
    printf("  ✓ Acesso: O(1) | Busca Bin: O(log n)\n");
    printf("  ✗ Remoção: O(n)\n\n");
    
    printf("LISTA: %d itens\n", totalItensLista);
    printf("  ✓ Inserção início: O(1)\n");
    printf("  ✗ Acesso/Busca: O(n)\n\n");
    
    if(comparacoesSequencial > 0 && comparacoesBinaria > 0) {
        printf("BUSCAS: Seq=%d | Bin=%d\n", comparacoesSequencial, comparacoesBinaria);
        printf("Melhoria: %.1f%% com busca binária\n",
               ((comparacoesSequencial - comparacoesBinaria) * 100.0) / comparacoesSequencial);
    }
}

// ============================================
// MAIN
// ============================================
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    const char* opcoes[] = {
        "1 - Mochila VETOR", "2 - Mochila LISTA", 
        "3 - Comparar", "4 - 🏆 Torre Resgate", "0 - Sair"
    };
    
    printf("╔═══════════════════════════════════╗\n");
    printf("║  Free Fire - Sistema Inventário   ║\n");
    printf("║        Nível: MESTRE              ║\n");
    printf("╚═══════════════════════════════════╝\n");
    
    int op;
    do {
        exibirMenu("Menu Principal", opcoes, 5, -1, 0);
        op = lerInteiro("Escolha: ", 0, 4);
        
        switch(op) {
            case 1: menuVetor(); break;
            case 2: menuLista(); break;
            case 3: compararDesempenho(); break;
            case 4: menuTorreResgate(); break;
            case 0: 
                liberarLista();
                printf("\n🎮 Obrigado por jogar! Você sobreviveu! 🎉\n");
                break;
        }
        if(op != 0) pausar();
    } while(op != 0);
    
    return 0;
}