#include "PokeCenter.h"
#include "Pokemon.h"
#include "PokeLista.h"
#include <stdio.h>
#include <time.h>

void InicializaPokeCenter (PokeCenter *NovoPokeCenter){
    FILE *arq;
    arq = fopen ("teste.txt", "r");
    if (arq == NULL) {
        printf("\nErro ao abrir o arquivo de entrada.\n");
    } else {
        // Insere os pokémons no vetor caso o número total de pokémons não exceda 10000.
        InicializaPokeLista (&NovoPokeCenter -> Pokemons);
        Pokemon Lucario;
        int poder, pokedex;
        char nome[50];
        char tipo[50];
        fscanf(arq, "%d", &NovoPokeCenter -> TotalPokemons);
        if (NovoPokeCenter -> TotalPokemons > 100000){
            printf("O número de pokémons no arquivo de entrada excede a capacidade máxima do algoritmo (10.000).\n");
        } else {
            while (fscanf(arq, "%d %s %s %d", &pokedex, nome, tipo, &poder) == 4){
                InicializaPokemon (&Lucario, pokedex, nome, tipo, poder);
                InserePokemon (&NovoPokeCenter -> Pokemons, &Lucario);
            }
        }
        fclose (arq);
    }
}

void OrdenaSelectionSort (PokeCenter *NovoPokeCenter){
    // Ordenação simples feita com Selection Sort
    if (PokeListaEVazia(&NovoPokeCenter -> Pokemons))
        return;
    else {
        printf("\n=== ORDENANDO A LISTA COM SELECTION SORT ===\n");
        int comp = 0; 
        int trocas = 0;
        clock_t inicio, fim;
        double tempo_total;
        inicio = clock();
        for (int i = 0; i < NovoPokeCenter -> Pokemons.Ultimo - 1       ; i++){
            int menor = i;
            for (int j = i+1; j<NovoPokeCenter -> Pokemons.Ultimo; j++){
                comp++;
                if (NovoPokeCenter -> Pokemons.MochilaPokemon[j].poder < NovoPokeCenter -> Pokemons.MochilaPokemon[menor].poder || (NovoPokeCenter -> Pokemons.MochilaPokemon[j].poder == NovoPokeCenter -> Pokemons.MochilaPokemon[menor].poder && NovoPokeCenter -> Pokemons.MochilaPokemon[j].pokedex < NovoPokeCenter -> Pokemons.MochilaPokemon[menor].pokedex)){
                    menor = j;
                }  
            }
            trocas++;
            Pokemon aux = NovoPokeCenter -> Pokemons.MochilaPokemon[menor];
            NovoPokeCenter -> Pokemons.MochilaPokemon[menor] = NovoPokeCenter -> Pokemons.MochilaPokemon[i];
            NovoPokeCenter -> Pokemons.MochilaPokemon[i] = aux;  
        }
        fim = clock();
        tempo_total = (double)(fim-inicio)/CLOCKS_PER_SEC;
        printf("\nTempo de execução %.5f segundos\nTotal de comparações: %d\nTotal de trocas: %d\n", tempo_total, comp, trocas);
    }
}

void OrdenaShellSort (PokeCenter *NovoPokeCenter){
    if (PokeListaEVazia(&NovoPokeCenter -> Pokemons))
        return;
    else {
        printf("\n=== ORDENANDO A LISTA COM SHELLSORT ===\n");
        int comp = 0;
        int trocas = 0;
        clock_t inicio, fim;
        double tempo_total;
        inicio = clock();
        int i, j;
        int h = 1;
        Pokemon aux;
        while  (h < NovoPokeCenter -> TotalPokemons){
            h = h*3+1;
        }
        while (h!=1){            
            h = h/3;
            for (i = h; i < NovoPokeCenter -> TotalPokemons; i++){
                aux = NovoPokeCenter->Pokemons.MochilaPokemon[i];
                j = i;
                while (ComparaPokemon(&NovoPokeCenter -> Pokemons.MochilaPokemon[j-h], &aux, &comp)){
                    trocas++;
                    NovoPokeCenter -> Pokemons.MochilaPokemon[j] = NovoPokeCenter -> Pokemons.MochilaPokemon[j-h];
                    j-=h;
                    if (j<h) 
                        break;
                }
                trocas++;
                NovoPokeCenter -> Pokemons.MochilaPokemon[j] = aux;
            }
        }
        fim = clock();
        tempo_total = (double)(fim-inicio)/CLOCKS_PER_SEC;
        printf("\nTempo de execução %.5f segundos\nTotal de comparações: %d\nTotal de trocas: %d\n", tempo_total, comp, trocas);
    }
}

int ComparaPokemon (Pokemon *A, Pokemon *B, int *comp){
    if (A -> poder > B -> poder){ 
        (*comp)++;
        return 1;
    }
    if (A -> poder == B -> poder){
        (*comp)+=3;
        return A -> pokedex > B -> pokedex;
    }
    (*comp)+=2;
    return 0;
}