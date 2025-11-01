/*
 * SISTEMA DE ANÁLISE E ORDENAÇÃO DE FOCOS DE INCÊNDIO
 * 
 * Este programa analisa dados de focos de incêndio detectados por satélites
 * em estados brasileiros, fornecendo funcionalidades de busca, ordenação
 * e análise de performance de algoritmos de ordenação.
 * 
 * Requisitos atendidos:
 * - Ordenação por: Data, Bioma, Município e Precipitação
 * - Análise de performance (comparações, trocas, tempo)
 * - Suporte a múltiplos algoritmos de ordenação
 * - Relatórios e estatísticas
 */

 #define _XOPEN_SOURCE 700  // Habilita strptime e outras funções POSIX
 #define TENTATIVAS 100000
 #include <stdio.h>
 #include <time.h>
 #include <stdlib.h>
 #include <string.h>
 #include <math.h>
 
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
     double precipitacao;  // Campo de precipitação (mm)
 } IncendioDict;
 
 typedef struct {
     long long comparacoes;
     long long trocas;
     double tempo;
 } EstatisticaDict;
 

 void pegar_foco(IncendioDict f);
 void buscar_municipio(IncendioDict focos[], int total, const char *municipiobuscado);
 void buscar_bioma(IncendioDict focos[], int total, const char *biomabuscado);
 EstatisticaDict buscar_periodo(IncendioDict focos[], int total, const char *dataInicio, const char *dataFinal);
 time_t string_to_data(const char *datastr);
 int focos_por_data(const void *a, const void *b);
 int focos_por_municipio(const void *a, const void *b);
 int focos_por_bioma(const void *a, const void *b);
 int focos_por_preciptacao(const void *a, const void *b);
 EstatisticaDict ord_bubble_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 EstatisticaDict ord_selection_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 EstatisticaDict ord_insertion_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 EstatisticaDict ord_shell_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 EstatisticaDict ord_bogo_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 EstatisticaDict ord_merge_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 EstatisticaDict ord_quick_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 EstatisticaDict ord_heap_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *));
 void ord_focos(IncendioDict focos[], int total, const char *criterio, const char *algoritmo);
 int ler_arquivo(IncendioDict focos[], int maxFocos, const char *estadoSigla, const char *anoArquivo);
 void get_ord_relatorio(IncendioDict focos[], int total, const char *criterio, const char *algoritmo, int quantidade);
 void comparar_algoritmos(IncendioDict focos[], int total, const char *criterio);
 void estatistica_dict(IncendioDict focos[], int total);
 void menu(IncendioDict focos[], int total);
 

 IncendioDict focos[TENTATIVAS];
 
 void pegar_foco(IncendioDict f) {
     printf("IncendioDict: id_bdq=%d, foco_id=%s, lat=%.6f, lon=%.6f, data_pas=%s, "
            "pais=%s, estado=%s, municipio=%s, bioma=%s, precipitacao=%.2f mm, timestamp=%ld\n",
            f.id_bdq, f.foco_id, f.lat, f.lon, f.data_pas, f.pais, f.estado,
            f.municipio, f.bioma, f.precipitacao, (long)f.data);
 }
 
 void buscar_municipio(IncendioDict focos[], int total, const char *municipiobuscado) {
     int encontrado = 0;
     EstatisticaDict stats = {0};
     clock_t inicio = clock();
     
     for (int i = 0; i < total; i++) {
         stats.comparacoes++;
         if (strcmp(focos[i].municipio, municipiobuscado) == 0) {
             pegar_foco(focos[i]);
             encontrado++;
         }
     }
     
     clock_t fim = clock();
     stats.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     
     if (encontrado == 0) {
         printf("Nenhum foco encontrado no município %s.\n", municipiobuscado);
     } else {
         printf("\nTotal encontrado: %d focos. Busca realizada em %.2f ms com %lld comparações.\n",
                encontrado, stats.tempo, stats.comparacoes);
     }
 }
 
 void buscar_bioma(IncendioDict focos[], int total, const char *biomabuscado) {
     int encontrado = 0;
     EstatisticaDict stats = {0};
     clock_t inicio = clock();
     
     for (int i = 0; i < total; i++) {
         stats.comparacoes++;
         if (strcmp(focos[i].bioma, biomabuscado) == 0) {
             pegar_foco(focos[i]);
             encontrado++;
         }
     }
     
     clock_t fim = clock();
     stats.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     
     if (encontrado == 0) {
         printf("Nenhum foco encontrado no bioma %s.\n", biomabuscado);
     } else {
         printf("\nTotal encontrado: %d focos. Busca realizada em %.2f ms com %lld comparações.\n",
                encontrado, stats.tempo, stats.comparacoes);
     }
 }
 
 time_t string_to_data(const char *datastr) {
     struct tm tm_data = {0};
     char *resultado = NULL;
 
 #ifndef _WIN32
     resultado = strptime(datastr, "%Y-%m-%d %H:%M:%S", &tm_data);
     if (resultado == NULL) {
         resultado = strptime(datastr, "%Y-%m-%d", &tm_data);
     }
 #else
     if (sscanf(datastr, "%d-%d-%d %d:%d:%d",
                &tm_data.tm_year, &tm_data.tm_mon, &tm_data.tm_mday,
                &tm_data.tm_hour, &tm_data.tm_min, &tm_data.tm_sec) == 6) {
         tm_data.tm_year -= 1900;
         tm_data.tm_mon -= 1;
         resultado = (char *)1;
     } else if (sscanf(datastr, "%d-%d-%d",
                       &tm_data.tm_year, &tm_data.tm_mon, &tm_data.tm_mday) == 3) {
         tm_data.tm_year -= 1900;
         tm_data.tm_mon -= 1;
         tm_data.tm_hour = 0;
         tm_data.tm_min = 0;
         tm_data.tm_sec = 0;
         resultado = (char *)1;
     }
 #endif
 
     if (resultado != NULL) {
         tm_data.tm_isdst = -1;
         return mktime(&tm_data);
     }
 
     return (time_t)-1;
 }
 
 EstatisticaDict buscar_periodo(IncendioDict focos[], int total, const char *dataInicio, const char *dataFinal) {
     EstatisticaDict metricas = {0};
     clock_t inicioBusca = clock();
     time_t inicio = string_to_data(dataInicio);
     time_t fim = string_to_data(dataFinal);
     
     if (inicio == (time_t)-1 || fim == (time_t)-1) {
         printf("Formato de data inválido. Use AAAA-MM-DD.\n");
         return metricas;
     }
 
     fim += (24 * 60 * 60 - 1); // Ajusta para o final do dia
 
     int encontrado = 0;
     for (int i = 0; i < total; i++) {
         metricas.comparacoes++;
         if (focos[i].data >= inicio && focos[i].data <= fim) {
             pegar_foco(focos[i]);
             encontrado++;
         }
     }
     
     if (encontrado == 0) {
         printf("Nenhum foco encontrado no período de %s a %s.\n", dataInicio, dataFinal);
     }
     
     clock_t fimBusca = clock();
     metricas.tempo = ((double)(fimBusca - inicioBusca) / CLOCKS_PER_SEC) * 1000;
     printf("\nBusca concluída em %.2f ms com %lld comparações. %d focos encontrados.\n",
            metricas.tempo, metricas.comparacoes, encontrado);
     return metricas;
 }
 
 int focos_por_data(const void *a, const void *b) {
     const IncendioDict *focoA = (IncendioDict *)a;
     const IncendioDict *focoB = (IncendioDict *)b;
     if (focoA->data < focoB->data) return -1;
     if (focoA->data > focoB->data) return 1;
     return 0;
 }
 
 int focos_por_municipio(const void *a, const void *b) {
     const IncendioDict *focoA = (IncendioDict *)a;
     const IncendioDict *focoB = (IncendioDict *)b;
     return strcmp(focoA->municipio, focoB->municipio);
 }
 
 int focos_por_bioma(const void *a, const void *b) {
     const IncendioDict *focoA = (IncendioDict *)a;
     const IncendioDict *focoB = (IncendioDict *)b;
     return strcmp(focoA->bioma, focoB->bioma);
 }
 
 int focos_por_preciptacao(const void *a, const void *b) {
     const IncendioDict *focoA = (IncendioDict *)a;
     const IncendioDict *focoB = (IncendioDict *)b;
     if (focoA->precipitacao < focoB->precipitacao) return -1;
     if (focoA->precipitacao > focoB->precipitacao) return 1;
     return 0;
 }
 
 EstatisticaDict ord_bubble_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
     
     for (int i = 0; i < total - 1; i++) {
         for (int j = 0; j < total - i - 1; j++) {
             metricas.comparacoes++;
             if (comparar(&focos[j], &focos[j + 1]) > 0) {
                 IncendioDict temp = focos[j];
                 focos[j] = focos[j + 1];
                 focos[j + 1] = temp;
                 metricas.trocas++;
             }
         }
     }
     
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 EstatisticaDict ord_selection_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
     
     for (int i = 0; i < total - 1; i++) {
         int menorIndice = i;
         for (int j = i + 1; j < total; j++) {
             metricas.comparacoes++;
             if (comparar(&focos[j], &focos[menorIndice]) < 0) {
                 menorIndice = j;
             }
         }
         if (menorIndice != i) {
             IncendioDict temp = focos[i];
             focos[i] = focos[menorIndice];
             focos[menorIndice] = temp;
             metricas.trocas++;
         }
     }
     
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 EstatisticaDict ord_insertion_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
 
     for (int indice = 1; indice < total; indice++) {
         IncendioDict chave = focos[indice];
         int j = indice - 1;
 
         while (j >= 0 && comparar(&focos[j], &chave) > 0) {
             metricas.comparacoes++;
             focos[j + 1] = focos[j];
             j--;
             metricas.trocas++;
         }
         if (j >= 0) metricas.comparacoes++;
         focos[j + 1] = chave;
     }
     
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 EstatisticaDict ord_shell_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
 
     int h = 1;
     while (h < total / 3) {
         h = 3 * h + 1; // Sequência de Knuth
     }
 
     while (h > 0) {
         for (int i = h; i < total; i++) {
             IncendioDict temp = focos[i];
             int j = i;
 
             while (j >= h) {
                 metricas.comparacoes++;
                 if (comparar(&temp, &focos[j - h]) < 0) {
                     focos[j] = focos[j - h];
                     j -= h;
                     metricas.trocas++;
                 } else {
                     break;
                 }
             }
             focos[j] = temp;
         }
         h = h / 3;
     }
 
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 int estaOrdenado(IncendioDict arr[], int n, int (*comparar)(const void *, const void *), EstatisticaDict *metricas) {
     for (int i = 0; i < n - 1; i++) {
         metricas->comparacoes++;
         if (comparar(&arr[i], &arr[i + 1]) > 0) {
             return 0;
         }
     }
     return 1;
 }
 
 void embaralhar(IncendioDict arr[], int n, EstatisticaDict *metricas) {
     for (int i = 0; i < n; i++) {
         int j = rand() % n;
         IncendioDict temp = arr[i];
         arr[i] = arr[j];
         arr[j] = temp;
         metricas->trocas++;
     }
 }
 
 EstatisticaDict ord_bogo_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
 
     int tentativas = 0;
     int maxTentativas = 10000; // Limite de segurança para não travar
     
     while (!estaOrdenado(focos, total, comparar, &metricas) && tentativas < maxTentativas) {
         embaralhar(focos, total, &metricas);
         tentativas++;
     }
     
     if (tentativas >= maxTentativas) {
         printf("AVISO: BogoSort atingiu limite de tentativas (%d). Array pode não estar completamente ordenado.\n", maxTentativas);
     }
 
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 void merge(IncendioDict focos[], int esquerda, int meio, int direita, int (*comparar)(const void *, const void *), EstatisticaDict *metricas) {
     int n1 = meio - esquerda + 1;
     int n2 = direita - meio;
 
     IncendioDict *L = malloc(n1 * sizeof(IncendioDict));
     IncendioDict *R = malloc(n2 * sizeof(IncendioDict));
 
     if (L == NULL || R == NULL) {
         printf("Erro ao alocar memoria para arrays temporarios.\n");
         free(L);
         free(R);
         return;
     }
 
     for (int i = 0; i < n1; i++) {
         L[i] = focos[esquerda + i];
     }
     for (int j = 0; j < n2; j++) {
         R[j] = focos[meio + 1 + j];
     }
 
     int i = 0, j = 0, k = esquerda;
 
     while (i < n1 && j < n2) {
         metricas->comparacoes++;
         if (comparar(&L[i], &R[j]) <= 0) {
             focos[k] = L[i];
             i++;
         } else {
             focos[k] = R[j];
             j++;
         }
         k++;
         metricas->trocas++;
     }
 
     while (i < n1) {
         focos[k] = L[i];
         i++;
         k++;
         metricas->trocas++;
     }
 
     while (j < n2) {
         focos[k] = R[j];
         j++;
         k++;
         metricas->trocas++;
     }
 
     free(L);
     free(R);
 }
 
 void mergeSort(IncendioDict focos[], int esquerda, int direita, int (*comparar)(const void *, const void *), EstatisticaDict *metricas) {
     if (esquerda < direita) {
         int meio = esquerda + (direita - esquerda) / 2;
         mergeSort(focos, esquerda, meio, comparar, metricas);
         mergeSort(focos, meio + 1, direita, comparar, metricas);
         merge(focos, esquerda, meio, direita, comparar, metricas);
     }
 }
 
 EstatisticaDict ord_merge_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
     mergeSort(focos, 0, total - 1, comparar, &metricas);
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 int partition(IncendioDict focos[], int esquerda, int direita, int (*comparar)(const void *, const void *), EstatisticaDict *metricas) {
     IncendioDict pivo = focos[direita];
     int i = esquerda - 1;
 
     for (int j = esquerda; j < direita; j++) {
         metricas->comparacoes++;
         if (comparar(&focos[j], &pivo) <= 0) {
             i++;
             IncendioDict temp = focos[i];
             focos[i] = focos[j];
             focos[j] = temp;
             metricas->trocas++;
         }
     }
     IncendioDict temp = focos[i + 1];
     focos[i + 1] = focos[direita];
     focos[direita] = temp;
     metricas->trocas++;
     return i + 1;
 }
 
 void quickSort(IncendioDict focos[], int esquerda, int direita, int (*comparar)(const void *, const void *), EstatisticaDict *metricas) {
     if (esquerda < direita) {
         int pivoIndex = partition(focos, esquerda, direita, comparar, metricas);
         quickSort(focos, esquerda, pivoIndex - 1, comparar, metricas);
         quickSort(focos, pivoIndex + 1, direita, comparar, metricas);
     }
 }
 
 EstatisticaDict ord_quick_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
     quickSort(focos, 0, total - 1, comparar, &metricas);
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 void heapify(IncendioDict focos[], int n, int i, int (*comparar)(const void *, const void *), EstatisticaDict *metricas) {
     int maior = i;
     int esquerda = 2 * i + 1;
     int direita = 2 * i + 2;
 
     if (esquerda < n) {
         metricas->comparacoes++;
         if (comparar(&focos[esquerda], &focos[maior]) > 0) {
             maior = esquerda;
         }
     }
 
     if (direita < n) {
         metricas->comparacoes++;
         if (comparar(&focos[direita], &focos[maior]) > 0) {
             maior = direita;
         }
     }
 
     if (maior != i) {
         IncendioDict temp = focos[i];
         focos[i] = focos[maior];
         focos[maior] = temp;
         metricas->trocas++;
         heapify(focos, n, maior, comparar, metricas);
     }
 }
 
 EstatisticaDict ord_heap_sort(IncendioDict focos[], int total, int (*comparar)(const void *, const void *)) {
     EstatisticaDict metricas = {0};
     clock_t inicio = clock();
 
     for (int i = total / 2 - 1; i >= 0; i--) {
         heapify(focos, total, i, comparar, &metricas);
     }
 
     for (int i = total - 1; i > 0; i--) {
         IncendioDict temp = focos[0];
         focos[0] = focos[i];
         focos[i] = temp;
         metricas.trocas++;
         heapify(focos, i, 0, comparar, &metricas);
     }
 
     clock_t fim = clock();
     metricas.tempo = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000;
     return metricas;
 }
 
 void ord_focos(IncendioDict focos[], int total, const char *criterio, const char *algoritmo) {
     int (*funcaoDeComparacao)(const void *, const void *);
 
     // Seleciona função de comparação baseada no critério
     if (strcmp(criterio, "Data") == 0) {
         funcaoDeComparacao = focos_por_data;
     } else if (strcmp(criterio, "Municipio") == 0) {
         funcaoDeComparacao = focos_por_municipio;
     } else if (strcmp(criterio, "Bioma") == 0) {
         funcaoDeComparacao = focos_por_bioma;
     } else if (strcmp(criterio, "Precipitacao") == 0) {
         funcaoDeComparacao = focos_por_preciptacao;
     } else {
         printf("Criterio de ordenacao '%s' invalido. Use 'Data', 'Municipio', 'Bioma' ou 'Precipitacao'.\n", criterio);
         return;
     }
 
     // Cria cópia do array para não modificar o original
     IncendioDict *focosCopia = malloc(total * sizeof(IncendioDict));
     if (focosCopia == NULL) {
         printf("Erro ao alocar memória para a cópia dos focos.\n");
         return;
     }
     memcpy(focosCopia, focos, total * sizeof(IncendioDict));
 
     EstatisticaDict stats = {0};
     int algoritmoValido = 1;
 
     printf("\n=== Testando algoritmo: %s com criterio: %s ===\n", algoritmo, criterio);
     printf("Ordenando %d focos...\n\n", total);
 
     // Seleciona e executa algoritmo
     if (strcmp(algoritmo, "BubbleSort") == 0) {
         stats = ord_bubble_sort(focosCopia, total, funcaoDeComparacao);
     } else if (strcmp(algoritmo, "SelectionSort") == 0) {
         stats = ord_selection_sort(focosCopia, total, funcaoDeComparacao);
     } else if (strcmp(algoritmo, "InsertionSort") == 0) {
         stats = ord_insertion_sort(focosCopia, total, funcaoDeComparacao);
     } else if (strcmp(algoritmo, "ShellSort") == 0) {
         stats = ord_shell_sort(focosCopia, total, funcaoDeComparacao);
     } else if (strcmp(algoritmo, "BogoSort") == 0) {
         stats = ord_bogo_sort(focosCopia, total, funcaoDeComparacao);
     } else if (strcmp(algoritmo, "MergeSort") == 0) {
         stats = ord_merge_sort(focosCopia, total, funcaoDeComparacao);
     } else if (strcmp(algoritmo, "QuickSort") == 0) {
         stats = ord_quick_sort(focosCopia, total, funcaoDeComparacao);
     } else if (strcmp(algoritmo, "HeapSort") == 0) {
         stats = ord_heap_sort(focosCopia, total, funcaoDeComparacao);
     } else {
         printf("Algoritmo de ordenacao desconhecido: %s\n", algoritmo);
         algoritmoValido = 0;
     }
 
     if (algoritmoValido) {
         printf("=== Resultados da Ordenacao ===\n");
         printf("  - Tempo gasto: %.2f ms\n", stats.tempo);
         printf("  - Comparacoes: %lld\n", stats.comparacoes);
         printf("  - Trocas:      %lld\n\n", stats.trocas);
         
         // Pergunta se deseja exibir dados ordenados
         printf("Deseja exibir os dados ordenados? (s/n): ");
         char resposta[10];
         if (fgets(resposta, sizeof(resposta), stdin) != NULL) {
             resposta[strcspn(resposta, "\n")] = 0;
             if (resposta[0] == 's' || resposta[0] == 'S') {
                 printf("\n=== Primeiros 20 focos ordenados ===\n");
                 int limite = total < 20 ? total : 20;
                 for (int i = 0; i < limite; i++) {
                     pegar_foco(focosCopia[i]);
                 }
                 if (total > 20) {
                     printf("\n... e mais %d focos (total: %d)\n", total - 20, total);
                 }
             }
         }
     }
 
     free(focosCopia);
 }
 
 /**
  * Gera relatório CSV com dados ordenados
  */
 void get_ord_relatorio(IncendioDict focos[], int total, const char *criterio, const char *algoritmo, int quantidade) {
     // Primeiro ordena os dados
     int (*funcaoDeComparacao)(const void *, const void *);
     
     if (strcmp(criterio, "Data") == 0) {
         funcaoDeComparacao = focos_por_data;
     } else if (strcmp(criterio, "Municipio") == 0) {
         funcaoDeComparacao = focos_por_municipio;
     } else if (strcmp(criterio, "Bioma") == 0) {
         funcaoDeComparacao = focos_por_bioma;
     } else if (strcmp(criterio, "Precipitacao") == 0) {
         funcaoDeComparacao = focos_por_preciptacao;
     } else {
         printf("Criterio invalido para relatorio.\n");
         return;
     }
 
     IncendioDict *focosCopia = malloc(total * sizeof(IncendioDict));
     if (focosCopia == NULL) {
         printf("Erro ao alocar memória.\n");
         return;
     }
     memcpy(focosCopia, focos, total * sizeof(IncendioDict));
 
     // Ordena usando qsort (rápido para relatórios)
     qsort(focosCopia, total, sizeof(IncendioDict), funcaoDeComparacao);
 
     // Cria nome do arquivo
     char nomeArquivo[200];
     snprintf(nomeArquivo, sizeof(nomeArquivo), "relatorio_%s_%s.csv", criterio, algoritmo);
 
     FILE *arquivo = fopen(nomeArquivo, "w");
     if (arquivo == NULL) {
         printf("Erro ao criar arquivo de relatorio.\n");
         free(focosCopia);
         return;
     }
 
     // Escreve cabeçalho
     fprintf(arquivo, "id_bdq,foco_id,lat,lon,data,pais,estado,municipio,bioma,precipitacao\n");
 
     // Escreve dados
     int limite = quantidade > 0 && quantidade < total ? quantidade : total;
     for (int i = 0; i < limite; i++) {
         fprintf(arquivo, "%d,%s,%.6f,%.6f,%s,%s,%s,%s,%s,%.2f\n",
                 focosCopia[i].id_bdq, focosCopia[i].foco_id, focosCopia[i].lat,
                 focosCopia[i].lon, focosCopia[i].data_pas, focosCopia[i].pais,
                 focosCopia[i].estado, focosCopia[i].municipio, focosCopia[i].bioma,
                 focosCopia[i].precipitacao);
     }
 
     fclose(arquivo);
     printf("Relatorio gerado: %s (%d registros)\n", nomeArquivo, limite);
     free(focosCopia);
 }
 
 /**
  * Compara performance de todos os algoritmos para um critério
  */
 void comparar_algoritmos(IncendioDict focos[], int total, const char *criterio) {
     printf("\n=== COMPARACAO DE ALGORITMOS - Criterio: %s ===\n\n", criterio);
     
     int (*funcaoDeComparacao)(const void *, const void *);
     
     if (strcmp(criterio, "Data") == 0) {
         funcaoDeComparacao = focos_por_data;
     } else if (strcmp(criterio, "Municipio") == 0) {
         funcaoDeComparacao = focos_por_municipio;
     } else if (strcmp(criterio, "Bioma") == 0) {
         funcaoDeComparacao = focos_por_bioma;
     } else if (strcmp(criterio, "Precipitacao") == 0) {
         funcaoDeComparacao = focos_por_preciptacao;
     } else {
         printf("Criterio invalido.\n");
         return;
     }
 
     const char *algoritmos[] = {
         "BubbleSort", "SelectionSort", "InsertionSort", "ShellSort",
         "MergeSort", "QuickSort", "HeapSort"
     };
     int numAlgoritmos = 7;
 
     EstatisticaDict resultados[7];
 
     for (int i = 0; i < numAlgoritmos; i++) {
         IncendioDict *focosCopia = malloc(total * sizeof(IncendioDict));
         if (focosCopia == NULL) continue;
         memcpy(focosCopia, focos, total * sizeof(IncendioDict));
 
         if (strcmp(algoritmos[i], "BubbleSort") == 0) {
             resultados[i] = ord_bubble_sort(focosCopia, total, funcaoDeComparacao);
         } else if (strcmp(algoritmos[i], "SelectionSort") == 0) {
             resultados[i] = ord_selection_sort(focosCopia, total, funcaoDeComparacao);
         } else if (strcmp(algoritmos[i], "InsertionSort") == 0) {
             resultados[i] = ord_insertion_sort(focosCopia, total, funcaoDeComparacao);
         } else if (strcmp(algoritmos[i], "ShellSort") == 0) {
             resultados[i] = ord_shell_sort(focosCopia, total, funcaoDeComparacao);
         } else if (strcmp(algoritmos[i], "MergeSort") == 0) {
             resultados[i] = ord_merge_sort(focosCopia, total, funcaoDeComparacao);
         } else if (strcmp(algoritmos[i], "QuickSort") == 0) {
             resultados[i] = ord_quick_sort(focosCopia, total, funcaoDeComparacao);
         } else if (strcmp(algoritmos[i], "HeapSort") == 0) {
             resultados[i] = ord_heap_sort(focosCopia, total, funcaoDeComparacao);
         }
 
         free(focosCopia);
     }
 
     // Exibe resultados em tabela
     printf("%-15s %12s %15s %12s\n", "Algoritmo", "Tempo (ms)", "Comparacoes", "Trocas");
     printf("------------------------------------------------------------\n");
     for (int i = 0; i < numAlgoritmos; i++) {
         printf("%-15s %12.2f %15lld %12lld\n",
                algoritmos[i], resultados[i].tempo,
                resultados[i].comparacoes, resultados[i].trocas);
     }
     printf("\n");
 }
 
 /**
  * Gera estatísticas resumidas dos focos
  */
 void estatistica_dict(IncendioDict focos[], int total) {
     if (total == 0) {
         printf("Nenhum dado carregado.\n");
         return;
     }
 
     printf("\n=== EstatisticaDict RESUMIDAS ===\n\n");
 
     // Total de focos
     printf("Total de focos: %d\n\n", total);
 
     // Estatísticas de precipitação
     double somaPrecip = 0, minPrecip = focos[0].precipitacao, maxPrecip = focos[0].precipitacao;
     for (int i = 0; i < total; i++) {
         somaPrecip += focos[i].precipitacao;
         if (focos[i].precipitacao < minPrecip) minPrecip = focos[i].precipitacao;
         if (focos[i].precipitacao > maxPrecip) maxPrecip = focos[i].precipitacao;
     }
     printf("Precipitacao:\n");
     printf("  Media: %.2f mm\n", somaPrecip / total);
     printf("  Minima: %.2f mm\n", minPrecip);
     printf("  Maxima: %.2f mm\n\n", maxPrecip);
 
     // Contagem por bioma
     printf("Focos por bioma:\n");
     char biomas[50][20];
     int contagemBiomas[50] = {0};
     int numBiomas = 0;
 
     for (int i = 0; i < total; i++) {
         int encontrado = 0;
         for (int j = 0; j < numBiomas; j++) {
             if (strcmp(focos[i].bioma, biomas[j]) == 0) {
                 contagemBiomas[j]++;
                 encontrado = 1;
                 break;
             }
         }
         if (!encontrado && numBiomas < 50) {
             strcpy(biomas[numBiomas], focos[i].bioma);
             contagemBiomas[numBiomas] = 1;
             numBiomas++;
         }
     }
 
     for (int i = 0; i < numBiomas; i++) {
         printf("  %s: %d focos\n", biomas[i], contagemBiomas[i]);
     }
     printf("\n");
 }
 
 /**
  * Lê arquivo CSV de focos de incêndio
  * Formato esperado: id_bdq, foco_id, lat, lon, data_pas, pais, estado, municipio, bioma, precipitacao
  */
 int ler_arquivo(IncendioDict focos[], int maxFocos, const char *estadoSigla, const char *anoArquivo) {
     char nomeArquivo[200];
     
     // Tenta diferentes formatos de nome de arquivo
     snprintf(nomeArquivo, sizeof(nomeArquivo), "focos_br_%s_ref_%s.csv", estadoSigla, anoArquivo);
     FILE *arquivo = fopen(nomeArquivo, "r");
     
     if (arquivo == NULL) {
         // Tenta formato alternativo
         snprintf(nomeArquivo, sizeof(nomeArquivo), "focos_%s_%s.csv", estadoSigla, anoArquivo);
         arquivo = fopen(nomeArquivo, "r");
     }
     
     if (arquivo == NULL) {
         printf("Erro ao abrir o arquivo '%s'\n", nomeArquivo);
         printf("Certifique-se de que o arquivo existe no diretorio atual.\n");
         return 0;
     }
 
     char linha[512];
     fgets(linha, sizeof(linha), arquivo); // Descarta cabeçalho
 
     int count = 0;
 
     while (fgets(linha, sizeof(linha), arquivo) != NULL && count < maxFocos) {
         IncendioDict novoFoco = {0};
         linha[strcspn(linha, "\n")] = '\0';
 
         // Tenta ler com precipitação (10 campos)
         int lidos = sscanf(linha, "%d ,%39[^,],%lf ,%lf ,%19[^,],%9[^,],%9[^,],%29[^,],%19[^,],%lf",
                           &novoFoco.id_bdq, novoFoco.foco_id, &novoFoco.lat, &novoFoco.lon,
                           novoFoco.data_pas, novoFoco.pais, novoFoco.estado,
                           novoFoco.municipio, novoFoco.bioma, &novoFoco.precipitacao);
 
         // Se não leu precipitação, tenta formato antigo (9 campos)
         if (lidos == 9) {
             novoFoco.precipitacao = 0.0; // Valor padrão se não houver precipitação no CSV
             lidos = 10; // Considera válido mesmo sem precipitação
         } else if (lidos != 10) {
             // Tenta formato alternativo sem espaços extras
             lidos = sscanf(linha, "%d,%39[^,],%lf,%lf,%19[^,],%9[^,],%9[^,],%29[^,],%19[^,],%lf",
                           &novoFoco.id_bdq, novoFoco.foco_id, &novoFoco.lat, &novoFoco.lon,
                           novoFoco.data_pas, novoFoco.pais, novoFoco.estado,
                           novoFoco.municipio, novoFoco.bioma, &novoFoco.precipitacao);
             
             if (lidos == 9) {
                 novoFoco.precipitacao = 0.0;
                 lidos = 10;
             }
         }
 
         if (lidos >= 9) {
             // Processa data
             struct tm tm_data = {0};
             int data_valida = 0;
 
 #ifndef _WIN32
             if (strptime(novoFoco.data_pas, "%Y-%m-%d %H:%M:%S", &tm_data) != NULL) {
                 data_valida = 1;
             } else if (strptime(novoFoco.data_pas, "%Y-%m-%d", &tm_data) != NULL) {
                 data_valida = 1;
             }
 #else
             if (sscanf(novoFoco.data_pas, "%d-%d-%d %d:%d:%d",
                        &tm_data.tm_year, &tm_data.tm_mon, &tm_data.tm_mday,
                        &tm_data.tm_hour, &tm_data.tm_min, &tm_data.tm_sec) == 6) {
                 tm_data.tm_year -= 1900;
                 tm_data.tm_mon -= 1;
                 data_valida = 1;
             } else if (sscanf(novoFoco.data_pas, "%d-%d-%d",
                               &tm_data.tm_year, &tm_data.tm_mon, &tm_data.tm_mday) == 3) {
                 tm_data.tm_year -= 1900;
                 tm_data.tm_mon -= 1;
                 tm_data.tm_hour = 0;
                 tm_data.tm_min = 0;
                 tm_data.tm_sec = 0;
                 data_valida = 1;
             }
 #endif
 
             if (data_valida) {
                 tm_data.tm_isdst = -1;
                 novoFoco.data = mktime(&tm_data);
             } else {
                 novoFoco.data = 0;
             }
 
             focos[count] = novoFoco;
             count++;
         } else {
             if (count < 10) { // Mostra apenas os primeiros erros
                 printf("Linha ignorada (campos lidos = %d): %s\n", lidos, linha);
             }
         }
     }
 
     fclose(arquivo);
     return count;
 }
 
 /**
  * Menu principal do sistema
  */
 void menu(IncendioDict focos[], int total) {
     int opcao;
     char buffer[100];
 
     do {
         printf("\n========================================\n");
         printf("    MENU PRINCIPAL - FOCOS DE INCENDIO\n");
         printf("========================================\n");
         printf("Total de focos carregados: %d\n\n", total);
         printf("1. Buscar por municipio\n");
         printf("2. Buscar por bioma\n");
         printf("3. Buscar por periodo\n");
         printf("4. Testar algoritmo de ordenacao\n");
         printf("5. Comparar todos os algoritmos\n");
         printf("6. Gerar relatorio ordenado (CSV)\n");
         printf("7. EstatisticaDict resumidas\n");
         printf("8. Voltar\n");
         printf("\nEscolha uma opcao: ");
 
         if (!fgets(buffer, sizeof(buffer), stdin)) {
             printf("Erro na leitura da entrada.\n");
             continue;
         }
         opcao = atoi(buffer);
 
         switch (opcao) {
             case 1: {
                 char municipio[30];
                 printf("Digite o nome do municipio (ou 'sair' para voltar): ");
                 if (!fgets(municipio, sizeof(municipio), stdin)) break;
                 municipio[strcspn(municipio, "\n")] = 0;
                 if (strcmp(municipio, "sair") != 0) {
                     buscar_municipio(focos, total, municipio);
                 }
                 break;
             }
             case 2: {
                 char bioma[20];
                 printf("Digite o nome do bioma (ou 'sair' para voltar): ");
                 if (!fgets(bioma, sizeof(bioma), stdin)) break;
                 bioma[strcspn(bioma, "\n")] = 0;
                 if (strcmp(bioma, "sair") != 0) {
                     buscar_bioma(focos, total, bioma);
                 }
                 break;
             }
             case 3: {
                 char dataInicio[20], dataFinal[20];
                 printf("Digite a data de inicio (AAAA-MM-DD): ");
                 if (!fgets(dataInicio, sizeof(dataInicio), stdin)) break;
                 dataInicio[strcspn(dataInicio, "\n")] = 0;
                 printf("Digite a data de fim (AAAA-MM-DD): ");
                 if (!fgets(dataFinal, sizeof(dataFinal), stdin)) break;
                 dataFinal[strcspn(dataFinal, "\n")] = 0;
                 buscar_periodo(focos, total, dataInicio, dataFinal);
                 break;
             }
             case 4: {
                 char algoritmo[30], criterio[30];
                 printf("\nAlgoritmos disponiveis:\n");
                 printf("  BubbleSort, SelectionSort, InsertionSort, ShellSort,\n");
                 printf("  MergeSort, QuickSort, HeapSort, BogoSort\n");
                 printf("Digite o algoritmo (ou 'sair'): ");
                 if (!fgets(algoritmo, sizeof(algoritmo), stdin)) break;
                 algoritmo[strcspn(algoritmo, "\n")] = 0;
                 if (strcmp(algoritmo, "sair") == 0) break;
 
                 printf("\nCriterios disponiveis:\n");
                 printf("  Data, Municipio, Bioma, Precipitacao\n");
                 printf("Digite o criterio: ");
                 if (!fgets(criterio, sizeof(criterio), stdin)) break;
                 criterio[strcspn(criterio, "\n")] = 0;
 
                 ord_focos(focos, total, criterio, algoritmo);
                 break;
             }
             case 5: {
                 char criterio[30];
                 printf("\nCriterios disponiveis: Data, Municipio, Bioma, Precipitacao\n");
                 printf("Digite o criterio para comparacao: ");
                 if (!fgets(criterio, sizeof(criterio), stdin)) break;
                 criterio[strcspn(criterio, "\n")] = 0;
                 comparar_algoritmos(focos, total, criterio);
                 break;
             }
             case 6: {
                 char criterio[30], algoritmo[30];
                 int quantidade;
                 printf("\nDigite o criterio de ordenacao: ");
                 if (!fgets(criterio, sizeof(criterio), stdin)) break;
                 criterio[strcspn(criterio, "\n")] = 0;
                 printf("Digite o algoritmo: ");
                 if (!fgets(algoritmo, sizeof(algoritmo), stdin)) break;
                 algoritmo[strcspn(algoritmo, "\n")] = 0;
                 printf("Quantos registros incluir no relatorio? (0 = todos): ");
                 if (!fgets(buffer, sizeof(buffer), stdin)) break;
                 quantidade = atoi(buffer);
                 get_ord_relatorio(focos, total, criterio, algoritmo, quantidade);
                 break;
             }
             case 7:
                 estatistica_dict(focos, total);
                 break;
             case 8:
                 printf("Voltando...\n");
                 break;
             default:
                 printf("Opcao invalida. Tente novamente.\n");
         }
     } while (opcao != 8);
 }
 
 /**
  * Função principal
  */
 int main() {
     srand(time(NULL));
     
     printf("========================================\n");
     printf("  SISTEMA DE ANALISE DE FOCOS DE INCENDIO\n");
     printf("  Geoprocessamento e Ordenacao de Dados\n");
     printf("========================================\n\n");
 
     int totalFocos = 0;
     int opcao;
     char buffer[100];
     char estados[27][3] = {"AC", "AL", "AP", "AM", "BA", "CE", "DF", "ES", "GO",
                             "MA", "MT", "MS", "MG", "PA", "PB", "PR", "PE", "PI",
                             "RJ", "RN", "RS", "RO", "RR", "SC", "SP", "SE", "TO"};
 
     do {
         printf("\n========================================\n");
         printf("MENU PRINCIPAL\n");
         printf("========================================\n");
         printf("1. Carregar arquivo de focos\n");
         printf("2. Sair\n");
         printf("\nEscolha uma opcao: ");
 
         if (!fgets(buffer, sizeof(buffer), stdin)) {
             printf("Erro na leitura da entrada.\n");
             continue;
         }
         opcao = atoi(buffer);
 
         switch (opcao) {
             case 1: {
                 char estadoSigla[5];
                 char ano[10];
                 
                 printf("\nInforme a sigla do estado (ex: PA, SP, RJ): ");
                 if (!fgets(estadoSigla, sizeof(estadoSigla), stdin)) break;
                 estadoSigla[strcspn(estadoSigla, "\n")] = 0;
                 // Converte para minuscula
                 for (int i = 0; estadoSigla[i]; i++) {
                     if (estadoSigla[i] >= 'A' && estadoSigla[i] <= 'Z') {
                         estadoSigla[i] = estadoSigla[i] - 'A' + 'a';
                     }
                 }
                 
                 printf("Informe o ano do arquivo (2023 ou 2024): ");
                 if (!fgets(ano, sizeof(ano), stdin)) break;
                 ano[strcspn(ano, "\n")] = 0;
 
                 printf("\nCarregando arquivo...\n");
                 totalFocos = ler_arquivo(focos, TENTATIVAS, estadoSigla, ano);
 
                 if (totalFocos > 0) {
                     printf("Arquivo carregado com sucesso!\n");
                     printf("Total de focos: %d\n", totalFocos);
                     menu(focos, totalFocos);
                 } else {
                     printf("Nenhum foco carregado. Verifique o nome do arquivo.\n");
                     printf("Formato esperado: focos_br_%s_ref_%s.csv\n", estadoSigla, ano);
                 }
                 break;
             }
             case 2:
                 printf("Saindo do programa...\n");
                 break;
             default:
                 printf("Opcao invalida. Tente novamente.\n");
         }
     } while (opcao != 2);
 
     return 0;
 }
 