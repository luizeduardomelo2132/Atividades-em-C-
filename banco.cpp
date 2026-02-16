#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#define max 100

typedef struct
{
    char nome[50];
    char cpf[12];
    int conta;
    double saldo;
} banco;

int main()
{

    banco lista[10];
    int indice = 0;
    int busca;
    int busca2;

    double valor_saque;
    double valor_deposito;
    double valor_transferencia;
    double conta_transferida;

    bool sair = true;

    double historico_transacao[max];
    int indice_vetor = 0;
    int i;

    double historico_deposito[max];
    int indice_vetor2 = 0;

    while (sair)
    {
        int opcao;
        printf("digite a opçao 1 para cadastro, 2 para saque, 3 para deposito, 4 tranferencia, 5 histórico, 6 sair\n ");
        scanf("%d", &opcao);

        switch (opcao)
        {

           
        case 1: //----------------------- Cadastro ------------------------

           

                printf("digite seu nome completo: \n");
                scanf(" %[^\n]", lista[indice].nome);
                printf("digite seu cpf: \n");
                scanf("%s", lista[indice].cpf);
                printf("escolha o numero da sua conta: \n");
                scanf("%d", &lista[indice].conta);

                printf("escolha a quantidade de dinheiro na sua conta: \n");
                scanf("%lf", &lista[indice].saldo);

                printf("%s\n", lista[indice].nome);
                printf("%.3s.%.3s.%.3s-%.2s\n",
                       lista[indice].cpf,
                       lista[indice].cpf + 3,
                       lista[indice].cpf + 6,
                       lista[indice].cpf + 9);
                printf("%d\n", lista[indice].conta);
                printf("%.2lf\n", lista[indice].saldo);
                indice++;
            break;


           
       
        case 2://--------------------- SACAR ----------------------------

            printf("digite quanto quer sacar: \n");
            scanf("%lf", &valor_saque);

            if (valor_saque > lista[indice].saldo)
            {
                printf("saldo insuficiente\n");
            }
            else
            {
                lista[indice].saldo = lista[indice].saldo - valor_saque;
                printf("seu saldo atual e: %.2lf", lista[indice].saldo);
            }
            break;

           

        case 3://--------------------------- DEPOSITO ----------------------

            printf("quanto voce que depositar: \n");
            scanf("%lf", &valor_deposito);

            lista[indice].saldo = valor_deposito + lista[indice].saldo;

            printf("seu saldo foi atualizado: %.2lf valor depositado: %.2lf", lista[indice].saldo, valor_deposito);
            historico_deposito[indice_vetor2] = valor_deposito;
            indice_vetor2 = indice_vetor2 + 1;

            break;


           

        case 4: // ---------------------- TRANSFERIR ----------------------

           
           
            printf("digite o numeor da sua conta: ");
            scanf("%d", &busca2);
            printf("para quem você quer trasnferir:");
            scanf("%d", &busca);
            printf("quer transferir quando: ");
            scanf("%lf", &valor_transferencia);

            if(lista[busca2].conta != '\0'){

            if (valor_transferencia > lista[busca2].saldo)
            {
                printf("saldo insuficiente");
            }
            else
            {
               
               
                lista[busca].saldo += valor_transferencia;
                lista[busca2].saldo -= valor_transferencia;
                printf("%.2lf\n", valor_transferencia);
                printf("%.2lf\n", lista[busca2].saldo);

                historico_transacao[indice_vetor] = valor_transferencia;
                indice_vetor = indice_vetor + 1;

               
            }
            }else{
                printf("conta não encontrada");
            }

            break;


           

        case 5://------------------------ HITORICO ----------------------------


            printf("seu histórico de transacao\n");
            for (i = 0; i <= indice_vetor; i++)
            {
                printf("%.2lf\n", historico_transacao[i]);
            }
            printf("seu histórico de deposito\n");
            for (i = 0; i <= indice_vetor2; i++)
            {
                printf("%.2lf\n", historico_deposito[i]);
            }
            break;


           
        default:// -------------------------- SAIR ------------------------------

            break;
        }
    }

    return 0;
}
