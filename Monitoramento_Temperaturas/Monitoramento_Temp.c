#include <stdio.h>
#include <locale.h>

int horarios[4] = {8, 11, 14, 17};
float medialinha[5];
float mediacoluna[4];
float somag = 0;
float mediag;

void calcularMedias(int lin, int col, int temps[lin][col]) {
    float soma = 0;
    for (int i = 0; i < lin; i++) medialinha[i] = 0;
    for (int j = 0; j < col; j++) mediacoluna[j] = 0;

    for (int i = 0; i < lin; i++) {
        for (int j = 0; j < col; j++) {
            medialinha[i] += temps[i][j];
            mediacoluna[j] += temps[i][j];
            soma += temps[i][j];
        }
    }
    for (int i = 0; i < lin; i++) medialinha[i] /= col;
    for (int j = 0; j < col; j++) mediacoluna[j] /= lin;
    mediag = soma / (lin * col);
}

void exibirMatriz(int col,int lin,int temps[lin][col], int horarios[]) {
    printf("\nComputador");
    for (int j=0;j <col;j++) {
        printf("\t%02dh", horarios[j]);
    }
    printf("\n");

    for (int i=0;i<lin;i++) {
        printf("PC %d      ", i + 1);
        for (int j=0;j<col;j++) {
            printf("\t%d°", temps[i][j]);
        }
        printf("\n");
    }
}

void retornarMaiorMenor(int lin, int col, int temps[lin][col]) {
    int maior = temps[0][0], compMaior = 1, hMaior = horarios[0];
    int menor = temps[0][0], compMenor = 1, hMenor = horarios[0];

    for (int i = 0; i < lin; i++) {
        for (int j = 0; j < col; j++) {
            if (temps[i][j] > maior) {
                maior = temps[i][j];
                compMaior = i + 1;
                hMaior = horarios[j];
            }
            if (temps[i][j] < menor) {
                menor = temps[i][j];
                compMenor = i + 1;
                hMenor = horarios[j];
            }
        }
    }
    printf("Maior: %d°C (PC %d às %dh)\n", maior, compMaior, hMaior);
    printf("Menor: %d°C (PC %d às %dh)\n", menor, compMenor, hMenor);
}

void reduzirConsumo(int lin, int col, int temps[lin][col], float tempsred[lin][col]) {
    for (int i = 0; i < lin; i++) {
        for (int j = 0; j < col; j++) {
            tempsred[i][j] = temps[i][j] * 0.9f;
        }
    }
}

void exibirReduzida(int lin,int col, float tempsred[lin][col],int horarios[col]){
    printf("\nComputador");
    for (int j=0;j <col;j++) {
        printf("\t%02dh", horarios[j]);
    }
    printf("\n");

    for (int i=0;i<lin;i++) {
        printf("PC %d      ", i + 1);
        for (int j=0;j<col;j++) {
            printf("\t%.2f°", tempsred[i][j]);
        }
        printf("\n");
    }
}

void variacaoTemp(int lin, int col, int temps[lin][col], float maiort[lin],float menort[lin],float variacao[lin]){
    for (int i=0;i<lin;i++) {
        maiort[i]=temps[i][0];
        menort[i]=temps[i][0]; 

        for (int j=1;j<col;j++) {
            if (temps[i][j] > maiort[i]) {
                maiort[i]= temps[i][j];
            }
            if (temps[i][j] < menort[i]) {
                menort[i]= temps[i][j];
            }
        }
        variacao[i]=maiort[i]-menort[i];
        printf("PC %d: maior %.2f, menor %.2f, variação %.2f\n",i + 1, maiort[i], menort[i], variacao[i]);
    }
}
void Alerta(int lin,int col,int temps[lin][col],int acima[lin]){
    for(int i=0;i<lin;i++){
        acima[i]=0;
        for(int j=0;j<col;j++){
            if(temps[i][j]>70){
                acima[i]++; 
            }          
        }

        if (acima[i]>=2){
            printf("PC %d: %d medições\n",i+1,acima[i]);
        }
        else if(acima[i]<2){
            printf("PC %d: medições de superaquecimento abaixo de 2\n",i+1);
        }
    }
}

void matrizAlerta(int lin,int col,int temps[lin][col]){
    int malerta[lin][col];

    for (int i=0;i<lin;i++){
        for(int j=0;j<col;j++){
            if(temps[i][j]>70){
                malerta[i][j]=1;
            }
            else{
                malerta[i][j]=0;
            }
        }
    }

    printf("\nComputador");
    for (int j=0;j <col;j++) {
        printf("\t%02dh", horarios[j]);
    }
    printf("\n");

    for (int i=0;i<lin;i++) {
        printf("PC %d      ", i + 1);
    for (int j=0;j<col;j++) {
        printf("\t%d°", malerta[i][j]);
    }
    printf("\n");
    }

}

int main(){
    setlocale(LC_ALL, "pt_BR.UTF-8");
    int lin=5;
    int col=4;
    int temps[lin][col];
    
    int acima[lin];

    for (int i = 0; i < lin; i++) {
        acima[i] = 0;
    }

    int procurar=0;
    int maior;
    int menor;
    int opcao;
    int alterartemp;
    int alterarPC;
    int alterarHora;
    int maiormedia;
    int comp;
    int h; 

    float tempsred[lin][col];

    int maiort[lin];
    int menort[lin];
    int variacao[lin];
    int matrizalerta[lin][col]={};

    for (int i = 0; i < lin; i++){
        for (int j = 0; j < col; j++){
            printf("Digite a temperatura do PC %d às %dh: ", i + 1, horarios[j]);
            scanf("%i", &temps[i][j]);
            while (temps[i][j] < 0 || temps[i][j] > 100){
                printf("Temperatura inválida, digite novamente: ");
                scanf("%i", &temps[i][j]);
            }
            if (temps[i][j] > 70){
                acima[i]++;
            }
            somag += temps[i][j];
        }
    }

    mediag = somag / 20.0;

    for (int i = 0; i < lin; i++){
        for (int j = 0; j < col; j++){
            medialinha[i] += (temps[i][j] / 4.0);
        }
    }

    for (int j = 0; j < col; j++){
        for (int i = 0; i < lin; i++){
            mediacoluna[j] += (temps[i][j] / 5.0);
        }
    }

    maior = temps[0][0];
    menor = temps[0][0];
    maiormedia=medialinha[0];

    for (int i=0;i<lin;i++){
        if (medialinha[i]>maiormedia){
            maiormedia=medialinha[i];
        }
    }

    do{
        printf("=== MONITORAMENTO DE TEMPERATURAS ===\n ");
        printf("1-Exibir matriz\n 2-Buscar temperatura\n 3-Calcular médias\n 4-Localizar Extremos\n 5-Atualizar temperatura\n 6-Reduzir Consumo\n 7-Mostrar Variação de Temperatura\n");
        printf(" 8-Detecção de Superaquecimento\n 9- Matriz Alerta\n 0-Encerrar\n");
        scanf("%i", &opcao);

        switch (opcao){
    case 1: 
        exibirMatriz(col,lin,temps,horarios);
        break;

    case 2: 
            int achou=0;
            printf("Digite um valor a ser buscado na matriz: ");
            scanf("%i", &procurar);
            for (int i = 0; i < lin; i++) {
                for (int j = 0; j < col; j++) {
                    if (temps[i][j] == procurar) {
                        printf("Computador %d - Horário: %dh\n", i + 1, horarios[j]);
                        achou++;
                    }
                }
            }
            if (achou == 0) {
                printf("Valor não encontrado\n");
            }
            break;
    case 3: 
            calcularMedias(lin, col, temps);
            printf("\n================MÉDIAS==================\n");
            for (int i = 0; i < lin; i++){
                printf("Média PC %d: %.2f\n", i + 1, medialinha[i]);
                for (int j=0;j<col;j++){
                    printf("Média das %dh: %.2f\n", horarios[j], mediacoluna[j]);
                }
            }
            printf("Média geral dos PCs: %.2f\n", mediag);
            break;
    case 4: {
            retornarMaiorMenor(lin, col, temps);

            int totalAcima = 0;
            for (int i = 0; i < lin; i++) {
                for (int j = 0; j < col; j++) {
                    if (temps[i][j] > 70) {
                        totalAcima++;
                    }
                }
            }
            printf("%d leituras estiveram acima de 70°C\n", totalAcima);

            int pcMaiorMedia = 0;
            for (int i = 1; i < lin; i++) {
                if (medialinha[i] > medialinha[pcMaiorMedia]) {
                    pcMaiorMedia = i;
                }
            }
            printf("Maior média: %.2f°C (PC %d)\n", medialinha[pcMaiorMedia], pcMaiorMedia + 1);
            break;
        }
    case 5: 
            printf("Digite o PC a ser alterado a temperatura: ");
            scanf("%i", &alterarPC);
            printf("Digite o horário(1-8h 2-11h ...): ");
            scanf("%i", &alterarHora);
            printf("Digite a nova temperatura: ");
            scanf("%i", &alterartemp); 

            if (alterarPC < 1 || alterarPC > lin || alterarHora < 1 || alterarHora > col
                || alterartemp < 0 || alterartemp > 100) {
                printf("Valores inválidos!\n");
            } else {
                temps[alterarPC-1][alterarHora-1] = alterartemp;
                exibirMatriz(col, lin, temps, horarios);
            }

            temps[alterarPC-1][alterarHora-1]=alterartemp;

            exibirMatriz(col,lin,temps,horarios);
            break;
    case 6: reduzirConsumo(lin, col, temps, tempsred);
            exibirReduzida(lin, col, tempsred, horarios);
            break;
    case 7:
            variacaoTemp(lin,col,temps,maiort,menort,variacao);
            break;
    case 8:
            Alerta(lin,col,temps,acima);
            break;
    case 9: matrizAlerta(lin,col,temps);
            break;
    case 0:
        printf("Encerrando...\n");             
            break;
    default:
        printf("Opção inválida!\n");
        break;
    }
    } while (opcao!=0);
    

    
return 0;

}