
#ifndef LEXER_H
#define LEXER_H

typedef enum {
    TOKEN_IDENTIFICADOR,
    TOKEN_INTEIRO,
    TOKEN_DECIMAL,
    TOKEN_STRING,
    TOKEN_CARACTERE,
    TOKEN_OPERADOR,
    TOKEN_DELIMITADOR,
    TOKEN_PALAVRA_CHAVE,
    TOKEN_FIM,
    TOKEN_LOGICO
} TipoToken;

typedef struct {
    TipoToken tipo;
    char *valor;
    int linha;
    int coluna;
} Token;

#include <stdio.h>

Token* analisar_identificadores(FILE *entrada, int *quantidade);
int eh_palavra_chave(const char *texto);

Token analisar_identificador(FILE *entrada, int primeiro, int linha, int coluna);

Token analisar_numero(FILE *entrada, int primeiro, int linha, int coluna);

Token analisar_string(FILE *entrada, int linha, int coluna);
Token analisar_caractere(FILE *entrada, int linha, int coluna);

Token analisar_operador(FILE *entrada, int primeiro, int linha, int coluna);
Token analisar_delimitador(int caractere, int linha, int coluna);

typedef struct {
    Token *tokens;
    int quantidade;
    int capacidade;
} ListaTokens;

ListaTokens analisar(FILE *entrada);
void liberar_tokens(ListaTokens *lista);
void imprimir_tokens(ListaTokens lista);

#endif
