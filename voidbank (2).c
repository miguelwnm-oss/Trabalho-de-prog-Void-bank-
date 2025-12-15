int main(){
    conta_init();

    double Valor = 0;
    long long d_centavos = 0;
    int verificar;
    int numero_escolhido;

    do{
        printf("\n---------------------------\n");
        printf("Digite o número de uma das operações disponíveis:\n");
        printf("1. Depositar (conta corrente)\n");
        printf("2. Sacar\n");
        printf("3. Aplicar na poupança\n");
        printf("4. Resgatar da poupança\n");
        printf("5. Consultar saldos\n");
        printf("6. Extrato\n");
        printf("7. Sair\n");

        if (scanf("%d", &numero_escolhido) != 1) {
            printf("Entrada inválida. Finalizando.\n");
            return 0;
        }

        switch(numero_escolhido){

            case 1: {
                printf("Digite um valor para depositar: \n");
                if (scanf("%lf", &Valor) != 1) { printf("Valor inválido\n"); break; }
                d_centavos = llround(Valor * 100.0);

                verificar = depositar(d_centavos);

                if(verificar == OK){
                    printf("Depósito de %.2f reais\n", d_centavos / 100.0);
                } else if(verificar == ERRO_VALOR_INVALIDO){
                    printf("Valor inválido!\n");
                } else if(verificar == ERRO_CAPACIDADE_LOG){
                    printf("Capacidade de transações atingida!\n");
                }
                break;
            }

            case 2: {
                printf("Digite um valor para saque: \n");
                if (scanf("%lf", &Valor) != 1) { printf("Valor inválido\n"); break; }
                d_centavos = llround(Valor * 100.0);

                verificar = sacar(d_centavos);

                if(verificar == OK){
                    printf("Saque de %.2f reais\n", d_centavos / 100.0);
                } else if(verificar == ERRO_SALDO_INSUFICIENTE){
                    printf("Saldo insuficiente!\n");
                } else {
                    printf("Erro no saque\n");
                }
                break;
            }

            case 3: {
                printf("Digite um valor para aplicar na poupança: \n");
                if (scanf("%lf", &Valor) != 1) { printf("Valor inválido\n"); break; }
                d_centavos = llround(Valor * 100.0);

                verificar = aplicar_poupanca(d_centavos);

                if(verificar == OK){
                    printf("Aplicação de %.2f reais\n", d_centavos / 100.0);
                } else {
                    printf("Erro na aplicação\n");
                }
                break;
            }

            case 4: {
                printf("Digite um valor para resgatar: \n");
                if (scanf("%lf", &Valor) != 1) { printf("Valor inválido\n"); break; }
                d_centavos = llround(Valor * 100.0);

                verificar = resgatar_poupanca(d_centavos);

                if(verificar == OK){
                    printf("Resgate de %.2f reais\n", d_centavos / 100.0);
                } else {
                    printf("Erro no resgate\n");
                }
                break;
            }

            case 5: {
                double corr = saldo_corrente() / 100.0;
                double poup = saldo_poupanca() / 100.0;
                printf("Saldos: corrente = %.2f | poupança = %.2f\n", corr, poup);
                break;
            }

            case 6:
                extrato_imprimir();
                break;

            case 7:
                return 0;

            default:
                printf("Escolha inválida\n");
                break;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

    } while(numero_escolhido != 7);

    return 0;
}