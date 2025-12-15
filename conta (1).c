
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include "conta.h"


void data_hora_agora(char quando[20]) {  
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);
    strftime(quando, 20, "%Y/%m/%d %H:%M:%S", info);
}

void conta_init(void) {
    conta.saldo_corrente = 0;
    conta.saldo_poupanca = 0;
    conta.nlog = 0;
}

int depositar(long long valor){
    if(valor <= 0) {
        return ERRO_VALOR_INVALIDO;
    } else if (conta.nlog >= MAX_TRANS) {
        return ERRO_CAPACIDADE_LOG;
    } else {

        conta.saldo_corrente += valor;

        int idx = conta.nlog;
        conta.log[idx].tipo = DEP;
        conta.log[idx].valor = valor;
        conta.log[idx].saldo_corrente_apos = conta.saldo_corrente;
        conta.log[idx].saldo_poupanca_apos = conta.saldo_poupanca;

        /* grava timestamp */
        data_hora_agora(conta.log[idx].quando);

        conta.nlog++;
        return OK;
    }
}

int sacar(long long valor){
    if(valor <= 0) {
        return ERRO_VALOR_INVALIDO;
    } else if (conta.nlog >= MAX_TRANS) {
        return ERRO_CAPACIDADE_LOG;
    } else if (valor > conta.saldo_corrente){
        return ERRO_SALDO_INSUFICIENTE;
    } else {

        conta.saldo_corrente -= valor;
        int idx = conta.nlog;

        conta.log[idx].tipo = SAQ;
        conta.log[idx].valor = valor;
        conta.log[idx].saldo_corrente_apos = conta.saldo_corrente;
        conta.log[idx].saldo_poupanca_apos = conta.saldo_poupanca;

        data_hora_agora(conta.log[idx].quando);

        conta.nlog++;
        return OK;
    }
}

int aplicar_poupanca(long long valor){
    if (valor <= 0) {
        return ERRO_VALOR_INVALIDO;
    } else if (conta.nlog >= MAX_TRANS) {
        return ERRO_CAPACIDADE_LOG;
    } else if (valor > conta.saldo_corrente){
        return ERRO_SALDO_INSUFICIENTE;
    } else {

        conta.saldo_corrente -= valor;
        conta.saldo_poupanca += valor;

        int idx = conta.nlog;
        conta.log[idx].tipo = APLI;
        conta.log[idx].valor = valor;
        conta.log[idx].saldo_corrente_apos = conta.saldo_corrente;
        conta.log[idx].saldo_poupanca_apos = conta.saldo_poupanca;

        data_hora_agora(conta.log[idx].quando);

        conta.nlog++;
        return OK;
    }
}

int resgatar_poupanca(long long valor){
    if (valor <= 0) {
        return ERRO_VALOR_INVALIDO;
    } else if (conta.nlog >= MAX_TRANS) {
        return ERRO_CAPACIDADE_LOG;
    } else if (valor > conta.saldo_poupanca){
        return ERRO_SALDO_INSUFICIENTE;
    } else {

        conta.saldo_corrente += valor;
        conta.saldo_poupanca -= valor;

        int idx = conta.nlog;
        conta.log[idx].tipo = RESG;
        conta.log[idx].valor = valor;
        conta.log[idx].saldo_corrente_apos = conta.saldo_corrente;
        conta.log[idx].saldo_poupanca_apos = conta.saldo_poupanca;

        data_hora_agora(conta.log[idx].quando);

        conta.nlog++;
        return OK;
    }
}

void extrato_imprimir(void){
    if (conta.nlog == 0) {
        printf("Extrato vazio.\n");
        return;
    }

    for(int i = 0; i < conta.nlog; i++){

        switch (conta.log[i].tipo) {
            case DEP: printf("tipo de transação: Depósito\n"); break;
            case SAQ: printf("tipo de transação: Saque\n"); break;
            case APLI: printf("tipo de transação: Aplicação na poupança\n"); break;
            case RESG: printf("tipo de transação: Resgate da poupança\n"); break;
            default:  printf("tipo de transação: Desconhecido\n"); break;
        }

        printf("quando: %s\n", conta.log[i].quando);
        printf("valor: %.2f\n", conta.log[i].valor / 100.0);
        printf("saldo corrente após: %.2f\n", conta.log[i].saldo_corrente_apos / 100.0);
        printf("saldo poupança após: %.2f\n", conta.log[i].saldo_poupanca_apos / 100.0);
        printf("-----------------------------\n");
    }
}

long long saldo_corrente(void){
    return conta.saldo_corrente;
}

long long saldo_poupanca(void){
    return conta.saldo_poupanca;
}