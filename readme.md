<div align="center">

![Free Fire Banner](https://img.shields.io/badge/🎮_FREE_FIRE-Sistema_de_Inventário-orange?style=for-the-badge)

# 🎮 FREE FIRE - Sistema de Inventário

### *Sobreviva na ilha com estratégia e organização de dados!*

[![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Windows](https://img.shields.io/badge/Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![Status](https://img.shields.io/badge/Status-✅_Concluído-success?style=for-the-badge)](https://github.com)

**Trabalho Acadêmico - Faculdade Estácio**

---

</div>

## 📖 Sobre o Projeto

Implementação completa de um **sistema de inventário** inspirado no jogo Free Fire, desenvolvido em linguagem C para a disciplina de **Estruturas de Dados** da **Faculdade Estácio**. O projeto evolui através de três níveis progressivos, aplicando desde conceitos básicos até algoritmos avançados de ordenação e busca.

<div align="center">

### 🎯 Conceitos Aplicados

| 📦 Estruturas | 🔍 Algoritmos | 🧮 Análise |
|:-------------:|:-------------:|:----------:|
| `structs` | Bubble Sort | Complexidade |
| Vetores | Insertion Sort | Big O |
| Listas Encadeadas | Selection Sort | Performance |
| Ponteiros | Busca Binária | Comparações |

</div>

---

## 🚀 Funcionalidades Principais

<table>
<tr>
<td width="50%" valign="top">

### 🎒 Gestão de Inventário
```
📦 Cadastro de itens
🗑️ Remoção dinâmica
📋 Listagem organizada
🔍 Busca eficiente
```

</td>
<td width="50%" valign="top">

### ⚡ Estruturas de Dados
```
📊 Vetor (Lista Sequencial)
🔗 Lista Encadeada
📈 Análise Comparativa
🎯 Escolha Estratégica
```

</td>
</tr>
</table>

### 🏆 Torre de Resgate (Nível Mestre)

Sistema avançado de priorização de componentes para missão final:

<div align="center">

| 🔧 Algoritmo | 📊 Critério | ⚡ Complexidade |
|--------------|-------------|----------------|
| **Bubble Sort** | Ordenar por Nome | O(n²) |
| **Insertion Sort** | Ordenar por Tipo | O(n²) |
| **Selection Sort** | Ordenar por Prioridade | O(n²) |
| **Busca Binária** | Localizar Item-Chave | O(log n) |

</div>

---

## 🎯 Níveis de Desenvolvimento

<div align="center">

```
┌──────────────────────────────────────────────────────────────────┐
│                                                                  │
│  🟢 NOVATO  ──────▶  🟡 AVENTUREIRO  ──────▶  🔴 MESTRE        │
│                                                                  │
│  Fundamentos       Comparação           Algoritmos Avançados   │
│  • Structs         • Vetor vs Lista     • 3 Ordenações         │
│  • Vetores         • Busca Sequencial   • Busca Binária        │
│  • CRUD Básico     • Análise            • Torre de Resgate     │
│                                                                  │
└──────────────────────────────────────────────────────────────────┘
```

</div>

<details>
<summary><b>🟢 Nível Novato - Sistema de Inventário Básico</b></summary>

**Objetivo:** Implementar mochila de loot inicial com operações básicas

**Implementações:**
- Struct `Item` com nome, tipo e quantidade
- Vetor com capacidade para 10 itens
- Funções de CRUD (Create, Read, Update, Delete)
- Busca sequencial simples

**Entregável:** Sistema funcional de inventário com interface intuitiva

```c
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;
```

**Operações:**
- ✅ Inserir item
- ✅ Remover item por nome
- ✅ Listar todos os itens
- ✅ Buscar item (sequencial)

</details>

<details>
<summary><b>🟡 Nível Aventureiro - Comparação de Estruturas</b></summary>

**Objetivo:** Implementar duas versões do inventário e comparar desempenho

**Implementações:**
- **Versão 1:** Vetor (lista sequencial)
  - Acesso direto O(1)
  - Busca binária O(log n)
  - Ordenação com Bubble Sort
  
- **Versão 2:** Lista Encadeada
  - Inserção eficiente O(1)
  - Alocação dinâmica
  - Gerenciamento de memória

**Entregável:** Sistema dual com análise comparativa de performance

```c
typedef struct No {
    Item dados;
    struct No* proximo;
} No;
```

**Métricas Coletadas:**
- 📊 Número de comparações
- ⏱️ Tempo de execução
- 💾 Uso de memória
- 🎯 Casos de uso ideais

</details>

<details>
<summary><b>🔴 Nível Mestre - Torre de Resgate</b></summary>

**Objetivo:** Sistema avançado de priorização com múltiplos algoritmos de ordenação

**Implementações:**
- Struct `Componente` com nome, tipo e prioridade (1-10)
- Três algoritmos de ordenação distintos
- Busca binária otimizada
- Sistema de montagem final

**Entregável:** Missão final completa com escolha estratégica de algoritmos

```c
typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade; // 1 a 10
} Componente;
```

**Algoritmos Implementados:**

| Algoritmo | Ordenação | Melhor Caso | Pior Caso |
|-----------|-----------|-------------|-----------|
| **Bubble Sort** | Nome (string) | O(n) | O(n²) |
| **Insertion Sort** | Tipo (string) | O(n) | O(n²) |
| **Selection Sort** | Prioridade (int) | O(n²) | O(n²) |
| **Busca Binária** | Nome ordenado | O(1) | O(log n) |

**Recursos Avançados:**
- 🎯 Contador de comparações
- ⏱️ Medição de tempo real (`clock()`)
- 📊 Análise de complexidade
- 🏆 Sistema de vitória (montagem da torre)

</details>

---

## 💻 Como Executar

### 📋 Pré-requisitos
- Compilador GCC (MinGW para Windows)
- Sistema operacional Windows
- Terminal com suporte UTF-8

### ⚙️ Compilação
```bash
gcc freefire-challenge.c -o freefire
```

### ▶️ Execução
```bash
.\freefire
```

---

## 🎮 Como Usar

<div align="center">

### 🎯 Fluxo do Sistema

```mermaid
graph TD
    A[🎬 Menu Principal] --> B[🎒 Mochila Vetor]
    A --> C[🔗 Mochila Lista]
    A --> D[📊 Comparar Estruturas]
    A --> E[🏆 Torre de Resgate]
    
    B --> B1[Inserir/Remover/Listar]
    B --> B2[Ordenar por Nome]
    B --> B3[Busca Binária]
    
    C --> C1[Inserir/Remover/Listar]
    C --> C2[Busca Sequencial]
    
    E --> E1[Cadastrar Componentes]
    E --> E2[Ordenar: Nome/Tipo/Prioridade]
    E --> E3[Buscar Item-Chave]
    E --> E4[🚀 Montar Torre Final]
    E4 --> E5[🎉 VITÓRIA!]
```

</div>

### 📊 Exemplo de Uso

```c
╔═══════════════════════════════════╗
║  Free Fire - Sistema Inventário   ║
║        Nível: MESTRE              ║
╚═══════════════════════════════════╝

╔═════════════════════════════════════════╗
║           Menu Principal                ║
╠═════════════════════════════════════════╣
║ 1 - Mochila VETOR                       ║
║ 2 - Mochila LISTA ENCADEADA             ║
║ 3 - Comparar Desempenho                 ║
║ 4 - 🏆 Torre Resgate                    ║
║ 0 - Sair                                ║
╚═════════════════════════════════════════╝

Escolha: 4

╔═════════════════════════════════════════╗
║     🏆 TORRE DE RESGATE - Mestre        ║
╠═════════════════════════════════════════╣
║ 1 - Cadastrar componente                ║
║ 2 - Mostrar componentes                 ║
║ 3 - Ordenar (Nome)                      ║
║ 4 - Ordenar (Tipo)                      ║
║ 5 - Ordenar (Prioridade)                ║
║ 6 - Buscar Binária                      ║
║ 7 - 🚀 Montar Torre                     ║
╠═════════════════════════════════════════╣
║ Componentes: 8/20                       ║
╚═════════════════════════════════════════╝

Escolha: 3

✅ Ordenado por NOME (Bubble)
Comparações: 28 | Tempo: 0.0012 ms

╔══════ COMPONENTES DA TORRE ══════╗
[1] Chip Central | controle | P:10
[2] Módulo GPS | suporte | P:7
[3] Propulsor | propulsao | P:9
[4] Antena | suporte | P:6
╚═══════ Total: 8/20 ═══════╝
```

---

## 🏗️ Arquitetura do Código

<div align="center">

### 📦 Estruturas de Dados

</div>

```c
// Item do inventário (Níveis Novato e Aventureiro)
typedef struct {
    char nome[30];      // Nome do item (ex: AK47, Kit Médico)
    char tipo[20];      // Tipo: arma, munição, cura, ferramenta
    int quantidade;     // Quantidade no inventário
} Item;

// Nó da lista encadeada (Nível Aventureiro)
typedef struct No {
    Item dados;         // Dados do item
    struct No* proximo; // Ponteiro para próximo nó
} No;

// Componente da torre (Nível Mestre)
typedef struct {
    char nome[30];      // Nome do componente
    char tipo[20];      // Tipo: controle, suporte, propulsão
    int prioridade;     // Prioridade de 1 a 10
} Componente;
```

<div align="center">

### 🔧 Funções Principais

</div>

<table>
<tr>
<th>Categoria</th>
<th>Função</th>
<th>Complexidade</th>
</tr>
<tr>
<td rowspan="4"><b>Vetor</b></td>
<td><code>inserirItemVetor()</code></td>
<td>O(1)</td>
</tr>
<tr>
<td><code>removerItemVetor()</code></td>
<td>O(n)</td>
</tr>
<tr>
<td><code>buscarSequencialVetor()</code></td>
<td>O(n)</td>
</tr>
<tr>
<td><code>buscarBinariaVetor()</code></td>
<td>O(log n)</td>
</tr>
<tr>
<td rowspan="3"><b>Lista</b></td>
<td><code>inserirItemLista()</code></td>
<td>O(1)</td>
</tr>
<tr>
<td><code>removerItemLista()</code></td>
<td>O(n)</td>
</tr>
<tr>
<td><code>buscarSequencialLista()</code></td>
<td>O(n)</td>
</tr>
<tr>
<td rowspan="3"><b>Ordenação</b></td>
<td><code>bubbleSortNome()</code></td>
<td>O(n²)</td>
</tr>
<tr>
<td><code>insertionSortTipo()</code></td>
<td>O(n²)</td>
</tr>
<tr>
<td><code>selectionSortPrioridade()</code></td>
<td>O(n²)</td>
</tr>
<tr>
<td rowspan="2"><b>Utilitários</b></td>
<td><code>compararDesempenho()</code></td>
<td>O(1)</td>
</tr>
<tr>
<td><code>liberarLista()</code></td>
<td>O(n)</td>
</tr>
</table>

---

## ✅ Requisitos Atendidos

<div align="center">

### 🎯 Nível Novato

| Requisito | Implementação | Status |
|:---------:|:-------------:|:------:|
| **Struct Item** | nome, tipo, quantidade | ✅ |
| **Cadastro** | Até 10 itens | ✅ |
| **Remoção** | Por nome | ✅ |
| **Listagem** | Todos os itens | ✅ |
| **Busca** | Sequencial | ✅ |
| **Interface** | Clara e intuitiva | ✅ |

### 🎯 Nível Aventureiro

| Requisito | Implementação | Status |
|:---------:|:-------------:|:------:|
| **Duas Versões** | Vetor + Lista | ✅ |
| **Struct No** | Com ponteiro | ✅ |
| **Operações Paralelas** | CRUD completo | ✅ |
| **Ordenação** | Bubble Sort | ✅ |
| **Busca Binária** | Após ordenação | ✅ |
| **Contadores** | Comparações | ✅ |
| **Comparação** | Análise completa | ✅ |

### 🎯 Nível Mestre

| Requisito | Implementação | Status |
|:---------:|:-------------:|:------:|
| **Struct Componente** | nome, tipo, prioridade | ✅ |
| **Cadastro** | Até 20 componentes | ✅ |
| **Bubble Sort** | Por nome | ✅ |
| **Insertion Sort** | Por tipo | ✅ |
| **Selection Sort** | Por prioridade | ✅ |
| **Busca Binária** | Componente-chave | ✅ |
| **Medição** | Tempo e comparações | ✅ |
| **Montagem Final** | Sistema de vitória | ✅ |

</div>

---

## 🛠️ Stack Tecnológica

<div align="center">

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![GCC](https://img.shields.io/badge/GCC-MinGW-red?style=for-the-badge)
![VS Code](https://img.shields.io/badge/VS_Code-007ACC?style=for-the-badge&logo=visual-studio-code&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)

### 📚 Bibliotecas Utilizadas

`stdio.h` • `stdlib.h` • `string.h` • `time.h` • `windows.h`

</div>

---

## 🎨 Diferenciais do Projeto

<div align="center">

| 🌟 Feature | 📝 Descrição |
|-----------|-------------|
| **Código Otimizado** | 550 linhas (54% menor que versão original) |
| **Funções Genéricas** | Reutilização máxima de código |
| **3 Níveis Progressivos** | Do básico ao avançado |
| **Análise de Performance** | Medição real de tempo e comparações |
| **Interface Visual** | Menus formatados com bordas UTF-8 |
| **Zero Memory Leaks** | Gerenciamento adequado com `free()` |
| **Encoding UTF-8** | Suporte completo à acentuação |
| **Documentação Completa** | Comentários explicativos em português |

</div>

### 📊 Análise Comparativa Implementada

```
═══════ ANÁLISE COMPARATIVA ═══════

VETOR: 8/10 itens
  ✓ Acesso: O(1) | Busca Bin: O(log n)
  ✗ Remoção: O(n)

LISTA: 5 itens
  ✓ Inserção início: O(1)
  ✗ Acesso/Busca: O(n)

BUSCAS: Seq=8 | Bin=3
Melhoria: 62.5% com busca binária
```

---

## 📈 Performance e Complexidade

<div align="center">

### ⚡ Comparação de Algoritmos

| Operação | Vetor | Lista Encadeada |
|----------|-------|-----------------|
| **Acesso** | O(1) ⚡ | O(n) |
| **Inserção (fim)** | O(1) ⚡ | O(n) |
| **Inserção (início)** | O(n) | O(1) ⚡ |
| **Remoção** | O(n) | O(n) |
| **Busca Sequencial** | O(n) | O(n) |
| **Busca Binária** | O(log n) ⚡ | N/A |
| **Memória** | Estática | Dinâmica ⚡ |

### 🔍 Eficiência de Buscas (Exemplo: 10 itens)

```
Busca Sequencial: até 10 comparações
Busca Binária:    até 4 comparações
Ganho:            60% mais eficiente! 🚀
```

</div>

---

## 🎓 Informações Acadêmicas

**Instituição:** Faculdade Estácio  
**Disciplina:** Estruturas de Dados  
**Linguagem:** C (C99)  
**Paradigma:** Programação Estruturada  
**Conceitos:** Structs, Ponteiros, Alocação Dinâmica, Algoritmos de Ordenação e Busca

---

## 📝 Aprendizados do Projeto

<div align="center">

```
┌─────────────────────────────────────────────────────────┐
│                                                         │
│  📚 CONCEITOS CONSOLIDADOS                              │
│                                                         │
│  ✓ Structs e typedef                                    │
│  ✓ Vetores vs Listas Encadeadas                         │
│  ✓ Ponteiros e Referências                              │
│  ✓ Alocação Dinâmica (malloc, free)                     │
│  ✓ Algoritmos de Ordenação (Bubble, Insertion, Selection) │
│  ✓ Busca Sequencial vs Binária                          │
│  ✓ Análise de Complexidade (Big O)                      │
│  ✓ Gerenciamento de Memória                             │
│  ✓ Modularização e Funções                              │
│  ✓ Interface de Usuário em Terminal                     │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

</div>

---

<div align="center">

### 📄 Licença

Este projeto foi desenvolvido exclusivamente para fins educacionais.

---

### 💙 Desenvolvido com dedicação

*"Estruturas de dados são a base para soluções eficientes e elegantes."*

⭐ **Se este projeto ajudou nos seus estudos, considere deixar uma estrela!**

---

**[⬆ Voltar ao topo](#-free-fire---sistema-de-inventário)**

</div>