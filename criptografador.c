#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int menu(){
    char op;

    printf("\n /////////////Menu//////////////\n1. Criptografar Arquivo\n2. Descriptografar Arquivo\n3. Sair\n///////////////////////////////\n\n");
    printf("Digite a opcao desejada: ");
    scanf("%c", &op);
    getchar();

    return op;
}

void criptografar(char nomeArquivo[], char senha[]){
    FILE *in = fopen(nomeArquivo, "rb"); //entrada/inicializacao

    if(in == NULL){
        printf("Erro ao abrir arquivo!");
        return; 
    }

    FILE *temp = fopen("temp.dat", "wb"); //temporario

    if(temp == NULL){
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    int i = 0;
    unsigned char byte;
    /*Unsigned -> Não permite armazenar valor negativo*/

    //assinatura de seguranca
    char assinatura[] = "SAFEFILE";

    for(int j = 0; assinatura[j] != '\0'; j++){
        unsigned char c = assinatura[j];
        c ^= senha[i];

        fwrite(&c, 1, 1, temp);

        i++;
        if(senha[i] == '\0') i = 0;
    }

    //criptografa o resto do arquivo
    while(fread(&byte, 1, 1, in) == 1){ /*Lê o arquivo inteiro e coloca em byte*/

        byte ^= senha[i];
        fwrite(&byte, 1, 1, temp);

        i++;
        if(senha[i] == '\0') i = 0;
    }

    fclose(in);
    fclose(temp);

    remove(nomeArquivo);
    rename("temp.dat", nomeArquivo);

    printf("\nArquivo criptografado com sucesso!\n\n");
    system("pause");
    system("cls");
}

void descriptografar(char nomeArquivo[], char senha[]){

    FILE *in = fopen(nomeArquivo, "rb");
    FILE *temp = fopen("temp.dat", "wb");

    if(in == NULL || temp == NULL){
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    int i = 0;
    unsigned char byte;

    char assinaturaEsperada[] = "SAFEFILE";
    char leitura[20];

    //lê assinatura primeiro
    for(int j = 0; assinaturaEsperada[j] != '\0'; j++){

        fread(&byte, 1, 1, in);
        byte ^= senha[i];

        leitura[j] = byte;

        i++;
        if(senha[i] == '\0') i = 0;
    }

    leitura[strlen(assinaturaEsperada)] = '\0';

    //senha errada
    if(strcmp(leitura, "SAFEFILE") != 0){
        printf("\nSenha incorreta! Arquivo nao pode ser descriptografado.\n\n");
        system("pause");
        system("cls");

        fclose(in);
        fclose(temp);
        remove("temp.dat");

        return;
    }

    //continua descriptografando resto
    while(fread(&byte, 1, 1, in) == 1){

        byte ^= senha[i];
        fwrite(&byte, 1, 1, temp);

        i++;
        if(senha[i] == '\0') i = 0;
    }

    fclose(in);
    fclose(temp);

    remove(nomeArquivo);
    rename("temp.dat", nomeArquivo);

    printf("\nArquivo descriptografado com sucesso!\n\n");
    system("pause");
    system("cls");
}

int main(){
    char op;
    char nomeArquivo[100], senha[50];

    while(1){
        op = menu();
        system("cls");

        switch (op){
        case '1':
            printf("\nNome do arquivo: ");
            fgets(nomeArquivo, 100, stdin);
            nomeArquivo[strcspn(nomeArquivo, "\n")] = 0;

            printf("\nSenha: ");
            fgets(senha, 50, stdin);
            senha[strcspn(senha, "\n")] = 0;
            /*O strcspn está removendo o \n do final*/

            system("cls");
            criptografar(nomeArquivo, senha);

            break;
        case '2':
            printf("\nNome do arquivo: ");
            fgets(nomeArquivo, 100, stdin);
            nomeArquivo[strcspn(nomeArquivo, "\n")] = 0;

            printf("\nSenha: ");
            fgets(senha, 50, stdin);
            senha[strcspn(senha, "\n")] = 0;
            /*O strcspn está removendo o \n do final*/

            system("cls");
            descriptografar(nomeArquivo, senha);

            break;
        case '3': 
            return 0;
            break;
        default: 
            printf("\nEscolha invalida! Por favor, escolha uma opcao valida.\n\n");
            system("pause");
            system("cls");
            break;
        }
    }
}