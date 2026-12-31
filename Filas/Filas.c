#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

typedef struct No {
    int senha;
    char nome[51];
    struct No *prox;
} No;

typedef struct {
    No *inicio;
    No *fim;
    int quantidade;
} Fila;

void inicializar(Fila *f){
    f->inicio=NULL;
    f->fim=NULL;
    f->quantidade=0;
}

int inserirAluno(Fila *f,int senha, const char nome[]){
    No *novo=malloc(sizeof(No));
    if(novo==NULL){
        printf("Falha na alocação de memória");
        return 1;
    }

    novo->senha=senha;

    int i;
    for (i = 0; i < 49 && nome[i] != '\0'; i++) {
    novo->nome[i] = nome[i];
    }
    novo->nome[i]='\0';
    
    novo->prox=NULL;
    if (f->fim == NULL){
        f->inicio=novo;
    }
    else{
        f->fim->prox=novo;
    }

    f->fim=novo;
    f->quantidade++;
    return 0;
}

int atenderAluno(Fila *f){
    if (f->inicio == NULL) {            //fila vazia?
        printf("Fila vazia! Nenhum aluno para atender.\n");
        return 0;
    }

    No *aux = f->inicio;                //guarda o primeiro nó
    printf("Atendendo: Senha %d - %s\n", aux->senha, aux->nome);
    f->inicio = aux->prox;              //o início avança para o próximo

    if (f->inicio == NULL)              //era o último aluno?
        f->fim = NULL;

    free(aux);                          //libera a memória do nó removido

    f->quantidade--;                    //um aluno a menos na fila
    return 1;
}

void exibirFila(const Fila *f){
    if (f->inicio==NULL){
        printf("Fila vazia");
        return ;
    }

    const No *atual=f->inicio;
    printf("Fila de espera:\n");
    while(atual!=NULL){
        printf(" Senha %d - %s\n",atual->senha,atual->nome);
        atual=atual->prox;
    }

}

void consultarProximo(const Fila *f){
    if(f->inicio==NULL){
        printf("Fila vazia! Ninguém aguardando");
        return;
    }
    printf("Próximo: Senha %d- %s\n",f->inicio->senha,f->inicio->nome);
}

void liberarFila(Fila *f){
    No *aux;
    while (f->inicio!=NULL){
        aux=f->inicio;
        f->inicio=aux->prox;
        free(aux);
    }
    f->fim=NULL;
    f->quantidade=0;
    
}

int main(){
    setlocale(LC_ALL, "pt_BR.UTF-8");
    No *novo;
    Fila fila;
    novo->senha=1;
    inicializar(&fila);
    int opcao;

    do{ 
        printf("\n=========== SECRETARIA ACADÊMICA ===========\n");
        printf("\t1-Adicionar aluno à fila\n \t2-Atender próximo aluno\n \t3-Exibir fila de espera\n \t4-Consultar próximo aluno\n");
        printf("\t5-Informar quantidade na fila\n \t0-Encerrar o programa\n");
        printf("Selecione uma das opções: ");
        scanf("%i",&opcao);

       switch (opcao){
       case 1:
            int qtd;
            int i;
            printf("Quantos alunos deseja cadastrar?: ");
            scanf("%i",&qtd);
            if(qtd<0){
                printf("Quantidade inválida, digite novamente: ");
                scanf("%i",&qtd);
            }

            for(i=0;i<qtd;i++){
                printf("Insira o nome do aluno: ");
                scanf("%50s",novo->nome);
                inserirAluno(&fila,novo->senha,novo->nome);
                novo->senha++;
            }
            
        break;
       case 2:
            atenderAluno(&fila);
        break;
        case 3:
            exibirFila(&fila);
        break;
        case 4:
            consultarProximo(&fila);
        break;
        case 5:
            printf("Alunos aguardando: %d\n",fila.quantidade);
        break;
        case 0:
            printf("Encerrando...\n");
        break;
       default:
            printf("Opção inválida.\n");
        break;
       }
    } while (opcao!=0);
    
    liberarFila(&fila);
    return 0;
}
