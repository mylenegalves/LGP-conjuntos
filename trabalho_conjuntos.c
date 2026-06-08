#include <stdio.h>
#include <stdlib.h>

#define M 5
#define N 4

int m[M][N];

int busca(int linha[], int n, int num);

int main (){

    int i, j;
    int ind;
    int contador = 0;

    //Matriz
    for(i = 0; i < M; i++)
        for(j = 0; j < N; j++)
           m[i][j] = 0;

    // Menu
    int opcao;
    do {
        printf("1. Criar um novo conjunto vazio\n");
        printf("2. Inserir dados em um conjunto\n");
        printf("3. Remover um conjunto\n");
        printf("4. Fazer a uniao entre dois conjuntos\n");
        printf("5. Fazer a interseccao entre dois conjuntos\n");
        printf("6. Mostrar um conjunto\n");
        printf("7. Mostrar todos os conjuntos\n");
        printf("8. Busca por um valor\n");
        printf("9. Sair\n");
        scanf("%d", &opcao);
        
        switch(opcao){
            case 1:
                if(contador != M){
                    contador++;
                    printf("Conjunto %d criado!\n", contador-1);
                } else
                    printf("Limite de conjunto atingido!\n");
                break;
            case 2:
                {
                int pos = 0;
                int ind;
                printf("Digite o indice do conjunto: \n");
                scanf("%d", &ind);
                if(ind <0 || ind >= contador)
                    printf("Conjunto invalido!\n");
                else {
                    while(pos < N && m[ind][pos] != 0)
                        pos++;
                    int valor = 1;
                    while (valor != 0 && pos < N){
                        printf("Digite um valor (0 para parar): \n");
                        scanf("%d", &valor);
                        if(valor == 0)
                            break;
                        if(busca(m[ind], N, valor) == -1) {
                            m[ind][pos] = valor;
                            pos++;
                        } else
                            printf("Valor digitado já existe! Inserir outro numero.\n");
                    }
                }
                }
                
                break;
            case 3: 
                printf("Digite o indice do conjunto que quer remover: \n");
                scanf("%d", &ind);
                if(ind < 0 || ind >= contador)
                    printf("Conjunto invalido!\n");
                else{
                   for(i = ind; i < contador - 1; i++)
                        for(j = 0; j < N; j++)
                            m[i][j] = m[i+1][j];
                    for (j = 0; j < N; j++)
                        m[contador - 1][j] = 0;
                    contador--;
                }
                break;
            case 4:
            {
                    int ind1, ind2;
                    int novo = contador;
                    int pos = 0;

                    printf("Digite o indice do primeiro conjunto: \n");
                    scanf("%d", &ind1);
                    printf("Digite o indice do segundo conjunto: \n");
                    scanf("%d", &ind2);
                    if(ind1 < 0 || ind1 >= contador || ind2 < 0 || ind2 >= contador)
                        printf("Conjunto invalido!\n");
                    else {
                        contador++;
                        for(i = 0; i < N; i++)
                            if(m[ind1][i] != 0){
                                m[novo][pos] = m[ind1][i];
                                pos++;
                            }
                        for(i = 0; i < N; i++){
                            if(m[ind2][i] != 0 && busca(m[novo], N, m[ind2][i]) == -1){
                                m[novo][pos] = m[ind2][i];
                                pos++;
                            }
                        }
                    }
                }
                break;
            case 5:
            // intersecao
                break;
            case 6:
                printf("Digite o indice do conjunto que quer mostrar:\n");
                scanf("%d", &ind);
                if(ind < 0 || ind >= contador)
                    printf("Conjunto invalido!\n");
                else{
                    for(j = 0; j < N; j++)
                       if(m[ind][j] != 0)
                        printf("%d ", m[ind][j]); 
                }
                break;
            case 7:
                if(contador == 0)
                    printf("Nenhum conjunto criado!\n");
                else{
                    for(i = 0; i < contador; i++){
                        printf("Conjunto %d: ", i);
                        for(j = 0; j < N; j++)
                            if(m[i][j] != 0)
                                printf("%d ", m[i][j]);
                        printf("\n");
                    }
                }
                break;
            case 8:
            {
                int num;
                printf("Digite o numero que quer encontrar:\n");
                scanf("%d", &num);
                int encontrado = 0;
                for(i = 0; i < contador; i++){
                    if(busca(m[i], N, num) != -1){
                        printf("Encontrado no conjunto %d\n", i);
                        encontrado = 1;
                    }
                }
                    if(encontrado == 0)
                        printf("O numero nao existe em nenhum conjunto!\n");             
            }
            break;
            case 9:
            // sair
                break;
            default:
                printf("Opcao invalida!\n");


        }
    } while (opcao != 9);

}

// Funções
int busca(int linha[], int n, int num){
    int j;
    for(j = 0; j < n; j++){
        if(linha[j] == num){
            return j;
        }
    }
return -1;

}
