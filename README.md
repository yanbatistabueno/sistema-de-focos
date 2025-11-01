# Sistema de Análise e Ordenação de Focos de Incêndio

Sistema desenvolvido em C para análise de performance de algoritmos de ordenação aplicados ao geoprocessamento de dados de focos de incêndio detectados por satélites em estados brasileiros.

## Descrição

Este programa analisa grandes volumes de dados geográficos de focos de incêndio, fornecendo:
- Funcionalidades de busca por município, bioma e período
- Ordenação por múltiplos critérios (Data, Município, Bioma, Precipitação)
- Análise de performance de 8 algoritmos de ordenação diferentes
- Geração de relatórios em CSV
- Estatísticas resumidas dos dados

## Como Compilar

### Pré-requisitos

- Compilador GCC (GNU Compiler Collection)
- Biblioteca matemática (incluída na maioria dos sistemas Linux)

### Compilação

No terminal, navegue até o diretório do projeto e execute:

```bash
gcc -o sistema_focos sistema_focos.c -lm
```

**Importante:** 
- O arquivo de saída será `sistema_focos` (sem extensão)
- A flag `-lm` é necessária para vincular a biblioteca matemática
- O programa requer `_XOPEN_SOURCE 700` (já definido no código) para suporte à função `strptime` em sistemas POSIX

## Formato dos Arquivos CSV

O programa espera arquivos CSV no seguinte formato:

**Nome do arquivo:** `focos_br_[SIGLA]_ref_[ANO].csv`

**Exemplos:**
- `focos_br_am_ref_2023.csv` (Amazonas, 2023)
- `focos_br_pa_ref_2024.csv` (Pará, 2024)
- `focos_br_sp_ref_2023.csv` (São Paulo, 2023)

**Estrutura do CSV:**
```csv
id_bdq,foco_id,lat,lon,data_pas,pais,estado,municipio,bioma,precipitacao
1,ABC123,-5.123456,-60.789012,2023-01-15 10:30:00,BR,AM,MANAUS,Amazonia,25.5
...
```

**Campos:**
- `id_bdq`: ID do banco de dados
- `foco_id`: Identificador único do foco
- `lat`: Latitude (coordenada geográfica)
- `lon`: Longitude (coordenada geográfica)
- `data_pas`: Data e hora do foco (formato: YYYY-MM-DD HH:MM:SS ou YYYY-MM-DD)
- `pais`: Código do país (geralmente "BR")
- `estado`: Sigla do estado (AM, PA, SP, etc.)
- `municipio`: Nome do município
- `bioma`: Nome do bioma (Amazonia, Cerrado, etc.)
- `precipitacao`: Valor de precipitação em mm (pode ser 0.0 se não disponível)

## 🎮 Como Executar

### 1. Executar o Programa

```bash
./sistema_focos
```

### 2. Menu Principal

Ao iniciar, você verá:

```
========================================
  SISTEMA DE ANALISE DE FOCOS DE INCENDIO
  Geoprocessamento e Ordenacao de Dados
========================================

========================================
MENU PRINCIPAL
========================================
1. Carregar arquivo de focos
2. Sair

Escolha uma opcao:
```

### 3. Carregar Arquivo

Selecione a opção **1** e informe:
- **Sigla do estado:** Ex: `am`, `pa`, `sp` (pode ser maiúscula ou minúscula)
- **Ano do arquivo:** `2023` ou `2024`

**Exemplo:**
```
Informe a sigla do estado (ex: PA, SP, RJ): am
Informe o ano do arquivo (2023 ou 2024): 2023
```

O programa tentará carregar o arquivo `focos_br_am_ref_2023.csv` do diretório atual.

## Funcionalidades do Sistema

Após carregar um arquivo, você terá acesso ao menu principal com as seguintes opções:

### Menu Principal

```
========================================
    MENU PRINCIPAL - FOCOS DE INCENDIO
========================================
Total de focos carregados: 19602

1. Buscar por municipio
2. Buscar por bioma
3. Buscar por periodo
4. Testar algoritmo de ordenacao
5. Comparar todos os algoritmos
6. Gerar relatorio ordenado (CSV)
7. Estatisticas resumidas
8. Voltar
```

### 1. Buscar por Município

Permite buscar todos os focos de um município específico.

**Exemplo:**
```
Digite o nome do municipio (ou 'sair' para voltar): MANAUS
```

O sistema exibirá todos os focos encontrados e estatísticas da busca (tempo, comparações).

### 2. Buscar por Bioma

Busca todos os focos em um bioma específico.

**Exemplo:**
```
Digite o nome do bioma (ou 'sair' para voltar): Amazonia
```

### 3. Buscar por Período

Busca focos dentro de um intervalo de datas.

**Formato:** `AAAA-MM-DD`

**Exemplo:**
```
Digite a data de inicio (AAAA-MM-DD): 2023-01-01
Digite a data de fim (AAAA-MM-DD): 2023-01-31
```

### 4. Testar Algoritmo de Ordenação

Testa um algoritmo específico com um critério de ordenação.

**Algoritmos disponíveis:**
- `BubbleSort` - O(n²), estável, simples
- `SelectionSort` - O(n²), instável, poucas trocas
- `InsertionSort` - O(n²) pior caso, O(n) melhor caso, estável
- `ShellSort` - O(n log² n), instável, otimizado
- `MergeSort` - O(n log n), estável, eficiente
- `QuickSort` - O(n log n) médio, O(n²) pior caso, instável
- `HeapSort` - O(n log n), instável, eficiente
- `BogoSort` - Extremamente ineficiente (apenas didático)

**Critérios disponíveis:**
- `Data` - Ordena por data/hora do foco
- `Municipio` - Ordena alfabeticamente por município
- `Bioma` - Ordena alfabeticamente por bioma
- `Precipitacao` - Ordena por valor de precipitação (crescente)

**Exemplo:**
```
Algoritmos disponiveis:
  BubbleSort, SelectionSort, InsertionSort, ShellSort,
  MergeSort, QuickSort, HeapSort, BogoSort
Digite o algoritmo (ou 'sair'): QuickSort

Criterios disponiveis:
  Data, Municipio, Bioma, Precipitacao
Digite o criterio: Data
```

O sistema exibirá:
- Tempo de execução (ms)
- Número de comparações
- Número de trocas
- Opção para visualizar os primeiros 20 focos ordenados

### 5. Comparar Todos os Algoritmos

Executa todos os algoritmos de ordenação para um critério específico e exibe uma tabela comparativa.

**Exemplo:**
```
Criterios disponiveis: Data, Municipio, Bioma, Precipitacao
Digite o criterio para comparacao: Data
```

**Saída:**
```
=== COMPARACAO DE ALGORITMOS - Criterio: Data ===

Algoritmo        Tempo (ms)    Comparacoes      Trocas
------------------------------------------------------------
BubbleSort         1234.56       1234567       987654
SelectionSort       987.43       1234567       123456
InsertionSort       654.32       1234567       456789
ShellSort           321.10        987654       234567
MergeSort           234.56        876543       543210
QuickSort           198.76        765432       432109
HeapSort            210.45        789012       345678
```

### 6. Gerar Relatório Ordenado (CSV)

Exporta os dados ordenados para um arquivo CSV.

**Exemplo:**
```
Digite o criterio de ordenacao: Data
Digite o algoritmo: QuickSort
Quantos registros incluir no relatorio? (0 = todos): 1000
```

O arquivo será salvo como: `relatorio_Data_QuickSort.csv`

### 7. Estatísticas Resumidas

Exibe estatísticas gerais dos dados carregados:

- Total de focos
- Estatísticas de precipitação (média, mínima, máxima)
- Contagem de focos por bioma

**Exemplo de saída:**
```
=== ESTATISTICAS RESUMIDAS ===

Total de focos: 19602

Precipitacao:
  Media: 45.32 mm
  Minima: 0.00 mm
  Maxima: 250.50 mm

Focos por bioma:
  Amazonia: 18500 focos
  Cerrado: 1102 focos
```

## Algoritmos de Ordenação Implementados

### Bubble Sort
- **Complexidade:** O(n²)
- **Estabilidade:** Estável
- **Descrição:** Compara elementos adjacentes e troca se estiverem na ordem errada

### Selection Sort
- **Complexidade:** O(n²)
- **Estabilidade:** Instável
- **Descrição:** Seleciona o menor elemento e coloca na posição correta

### Insertion Sort
- **Complexidade:** O(n²) pior caso, O(n) melhor caso
- **Estabilidade:** Estável
- **Descrição:** Insere cada elemento na posição correta na parte ordenada

### Shell Sort
- **Complexidade:** O(n log² n)
- **Estabilidade:** Instável
- **Descrição:** Variação do Insertion Sort que permite trocar elementos distantes

### Merge Sort
- **Complexidade:** O(n log n)
- **Estabilidade:** Estável
- **Descrição:** Divide o array ao meio, ordena recursivamente e mescla

### Quick Sort
- **Complexidade:** O(n log n) médio, O(n²) pior caso
- **Estabilidade:** Instável
- **Descrição:** Usa um pivô para particionar o array

### Heap Sort
- **Complexidade:** O(n log n)
- **Estabilidade:** Instável
- **Descrição:** Usa uma estrutura de heap para ordenar

### Bogo Sort
- **Complexidade:** O((n-1) * n!) caso médio, O(∞) pior caso
- **Estabilidade:** N/A
- **Descrição:** Embaralha aleatoriamente até que o array esteja ordenado (limitado a 10.000 tentativas por segurança)

## Métricas de Performance

O sistema coleta as seguintes métricas para cada algoritmo:

1. **Tempo de Execução:** Medido em milissegundos (ms)
2. **Comparações:** Número de comparações entre elementos
3. **Trocas:** Número de trocas de elementos realizadas

## 🛠️ Estrutura do Código

### Estruturas de Dados

```c
typedef struct {
    int id_bdq;
    char foco_id[40];
    double lat;
    double lon;
    char data_pas[20];
    time_t data;
    char pais[10];
    char estado[10];
    char municipio[30];
    char bioma[20];
    double precipitacao;
} FocoIncendio;

typedef struct {
    long long comparacoes;
    long long trocas;
    double tempo;
} Estatisticas;
```

### Funções Principais

- `lerArquivo()` - Carrega dados do CSV
- `buscarPorMunicipio()` - Busca focos por município
- `buscarPorBioma()` - Busca focos por bioma
- `buscarPorPeriodo()` - Busca focos por intervalo de datas
- `ordenarFocos()` - Ordena dados usando algoritmo específico
- `compararAlgoritmos()` - Compara performance de todos os algoritmos
- `gerarRelatorioOrdenado()` - Exporta dados para CSV
- `estatisticasResumidas()` - Exibe estatísticas gerais

## Troubleshooting

### Erro: "Erro ao abrir o arquivo"

**Causa:** Arquivo CSV não encontrado no diretório atual.

**Solução:**
1. Verifique se o arquivo existe no mesmo diretório do executável
2. Confirme o nome do arquivo (formato: `focos_br_[sigla]_ref_[ano].csv`)
3. Verifique se a sigla do estado está correta (minúscula)

### Erro: "undefined reference to `main`"

**Causa:** Comando de compilação incorreto.

**Solução:** Use o formato correto:
```bash
gcc -o sistema_focos sistema_focos.c -lm
```

### Warnings sobre `strptime`

**Causa:** Função POSIX requer `_XOPEN_SOURCE`.

**Solução:** O código já inclui `#define _XOPEN_SOURCE 700` no início. Se persistir, compile com:
```bash
gcc -D_XOPEN_SOURCE=700 -o sistema_focos sistema_focos.c -lm
```

### BogoSort muito lento ou travando

**Causa:** BogoSort é extremamente ineficiente.

**Solução:** O código tem limite de 10.000 tentativas. Para arrays grandes, use outros algoritmos.

## Notas

- O programa suporta até 100.000 focos (definido por `MAXIMO_FOCOS`)
- Arquivos CSV sem campo de precipitação terão valor padrão 0.0
- Datas podem ser no formato `YYYY-MM-DD HH:MM:SS` ou `YYYY-MM-DD`
- Os dados originais nunca são modificados (sempre usa cópias para ordenação)


