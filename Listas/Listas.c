#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

typedef struct  Sensores{
    int codigo;
    float temperatura;
    struct Sensores *proximo;
} Sensor;

Sensor *inserirInicio(Sensor *inicio, int valor,float temp) {
    Sensor *novo = malloc(sizeof(Sensor));
    if (novo == NULL){
        printf("Erro de alocacao.\n");
        return inicio;
    }
    novo->codigo= valor;
    novo->temperatura=temp;
    novo->proximo=inicio;
    return novo;
}

Sensor *inserirFinal(Sensor *inicio, int valor,float temp) {
    Sensor *novo = malloc(sizeof(Sensor));
    if (novo == NULL)
    {
        printf("Erro de alocacao.\n");
        return inicio;
    }
    novo->codigo= valor;
    novo->temperatura=temp;
    novo->proximo = NULL;
    if (inicio == NULL)
    {
        return novo;
    }
    Sensor *atual = inicio;
    while (atual->proximo != NULL)
    {
        atual = atual->proximo;
    }
    atual->proximo = novo;
    return inicio;
}

void mostrarLista(Sensor *inicio) {
    Sensor *atual = inicio;
    while (atual != NULL)
    {
        printf("%d -> ", atual->codigo);
        atual = atual->proximo;
    }
    printf("NULL\n");
}

void mostrarTemps(Sensor *inicio){
    Sensor *atual=inicio;
    while(atual!=NULL){
        printf("%.2f -> ",atual->temperatura);
        atual=atual->proximo;
    }
    printf("NULL\n");
}

Sensor *buscar(Sensor *inicio, int valor) {
    Sensor *atual = inicio;
    while (atual != NULL){
        if (atual->codigo == valor)
        {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

Sensor *remover(Sensor *inicio, int valor) {
    Sensor *atual = inicio;
    Sensor *anterior = NULL;
    while (atual != NULL && atual->codigo != valor){
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL){
        return inicio;
    }
    if (anterior == NULL){

        inicio = atual->proximo;
    }
    else{
        anterior->proximo = atual->proximo;
    }
    free(atual);
    return inicio;
}

Sensor *liberarLista(Sensor *inicio) {
    Sensor *atual = inicio;
    while (atual != NULL)
    {
        Sensor *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    return NULL;
}

int main(void) {
    setlocale(LC_ALL, "pt_BR.UTF-8");

    Sensor *inicio = NULL;
    int seni;
    float tempseni;
    int senf;
    float tempsenf;
    int procura;
    int del;
    int opcao;

    do{
       printf("\n ================GERENCIAMENTO DE SISTEMA================ \n");
       printf("Escolha uma opção:\n 1-Inserir sensor no início\n 2-Inserir sensor no final\n 3-Listar sensores cadastrados\n 4-Buscar sensor pelo código\n");
       printf(" 5-Remover pelo código\n 6-Média das temperaturas\n 7-Temperaturas acima\n 0-Sair\n");
       scanf("%d",&opcao);
       switch (opcao){
       case 1:
            printf("Digite o código do sensor para ser inserido no começo da lista: ");
            scanf("%i",&seni);
            while(seni<0){
                printf("Código inválido,digite o código novamente: ");
                scanf("%i",&seni);
            }
            while(seni!=-1){
                printf("Digite a temperatura,em °C do sensor: ");
                scanf("%f",&tempseni);
                inicio = inserirInicio(inicio,seni,tempseni);

                printf("Digite o código do sensor a ser inserido no começo da lista(-1 p sair): ");
                scanf("%i",&seni);
            }
            mostrarLista(inicio);
            break;
        case 2:
            printf("Digite o código do sensor para ser inserido no final da lista: ");
            scanf("%i",&senf);
            while(senf<0){
                printf("Código inválido,digite o código novamente: ");
                scanf("%i",&senf);
            }
            while(senf!=-1){
                printf("Digite a temperatura,em °C do sensor: ");
                scanf("%f",&tempsenf);
                inicio = inserirFinal(inicio,senf,tempsenf);

                printf("Digite o código do sensor a ser inserido no final da lista(-1 p sair): ");
                scanf("%i",&senf);
            }

        break;
        case 3:
            printf("Sensores cadastrados:\n");
            mostrarLista(inicio);
        break;
        case 4:
            printf("Digite o código do sensor a ser buscado: ");
            int pos=1;
            scanf("%i",&procura);
            Sensor *encontrado = buscar(inicio, procura);
            if (encontrado!=NULL){
                Sensor *p=inicio;
                while(p!=encontrado){
                    p=p->proximo;
                    pos++;
                }
                printf("Sensor encontrado na posição: %d\n",pos);
            }else{
                printf("Sensor não encontrado!\n");
            }

        break;
        case 5:
            printf("Digite o código do sensor a ser removido: ");
            scanf("%i",&del);
            inicio = remover(inicio, del);
            printf("Lista apos remoção:\n");
            mostrarLista(inicio);
        break;
        case 6:
            float soma=0;
            int qtd=0;
            mostrarTemps(inicio);

            for(Sensor *p=inicio;p!=NULL;p=p->proximo){
                soma+=p->temperatura;
                qtd++;
            }
            printf("Média das temperaturas: %.2f\n",soma/qtd);
            break;
        case 7:
            float tempacima;
            int acima=0;
            Sensor *p=inicio;
            printf("Informe a temperatura: ");
            scanf("%f",&tempacima);
            for(Sensor *p=inicio;p!=NULL;p=p->proximo){
                if(p->temperatura>tempacima){
                    acima++;
                }
            }
            printf("Quantidade de sensores acima da temperatura informada: %d\n",acima);

        break;
        case 0:
            printf("Saindo...\n");
            inicio=liberarLista(inicio);
        break;
       }
    } while (opcao!=0);
    

    return 0;
}