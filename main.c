#include "headers/PokeCenter.h"
#include "headers/PokeLista.h"
#include "headers/Pokemon.h"
#include <stdio.h>

int main (){
    static PokeCenter NovoPokeCenter;
    InicializaPokeCenter (&NovoPokeCenter);
    int i = 1;
    while (i){
        int r;
        printf("\n=== MENU DE SELEÇÃO ===\n");
        printf("Digite a opção desejada: \n1: Selection Sort\n2: ShellSort\n3: Sair\n");
        printf("R: ");
        scanf("%d", &r);
        switch (r){
            case 1: 
                OrdenaSelectionSort (&NovoPokeCenter); 
                ImprimePokeLista (&NovoPokeCenter.Pokemons);
                break;
            case 2: 
                OrdenaShellSort (&NovoPokeCenter); 
                ImprimePokeLista (&NovoPokeCenter.Pokemons);
                break;
            case 3:
                i = 0;
                break;
            default:
                i = 0;
        }
    }   
    printf("\nAlgoritmo finalizado.\n");
    return 0;
}

