#ifndef POKECENTER_H
#define POKECENTER_H
#include "../headers/PokeLista.h"

typedef struct pokecenter {
    int TotalPokemons;
    PokeLista Pokemons;
} PokeCenter;   

void InicializaPokeCenter (PokeCenter *NovoPokeCenter);
void OrdenaSelectionSort (PokeCenter *NovoPokeCenter);
void OrdenaShellSort (PokeCenter *NovoPokeCenter);
int ComparaPokemon (Pokemon *A, Pokemon *B, long long int *comp);

#endif