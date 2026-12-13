#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "lexer.h"


Token analisar_numero(FILE *entrada, int primeiro, int linha, int coluna) {

    char buffer[256];
    int tamanho = 0;
    int caractere;
    int decimal = 0;

    buffer[tamanho++] = (char)primeiro;

    while ((caractere = fgetc(entrada)) != EOF) {

        if (isdigit((unsigned char)caractere)) {

            if (tamanho >= 255) {
                fprintf(stderr, "sayonara_queen: socorro\n");
                fprintf(stderr, "Erro na linha %d, coluna %d: numero muito longo.\n", linha, coluna);
                exit(1);
            }

            buffer[tamanho++] = (char)caractere;
        }
        else if (caractere == '.' && !decimal) {

            decimal = 1;
            buffer[tamanho++] = (char)caractere;

            caractere = fgetc(entrada);

            if (caractere == EOF || !isdigit((unsigned char)caractere)) {
                fprintf(stderr, "sayonara_queen: socorro\n");
                fprintf(stderr, "Erro na linha %d, coluna %d: numero decimal invalido.\n", linha, coluna + tamanho - 1);
                exit(1);
            }

            buffer[tamanho++] = (char)caractere;
        }  else if (caractere == '.' && decimal) {
            fprintf(stderr, "sayonara_queen: socorro\n");
            fprintf(stderr, "Erro na linha %d, coluna %d: numero decimal invalido.\n",
                linha, coluna + tamanho);
            exit(1);
        }
        else {
            ungetc(caractere, entrada);
            break;
        }
    }

    buffer[tamanho] = '\0';

    Token token;

    token.tipo = decimal ? TOKEN_DECIMAL : TOKEN_INTEIRO;

    token.valor = malloc(tamanho + 1);

    if (token.valor == NULL) {
        fprintf(stderr, "Erro: falta de memoria.\n");
        exit(1);
    }

    strcpy(token.valor, buffer);

    token.linha = linha;
    token.coluna = coluna;

    return token;
}


Token criar_token_literal(TipoToken tipo, char *buffer, int tamanho, int linha, int coluna) {

    Token token;

    buffer[tamanho] = '\0';

    token.tipo = tipo;
    token.valor = malloc(tamanho + 1);

    if (token.valor == NULL) {
        fprintf(stderr, "Erro: falta de memoria.\n");
        exit(1);
    }

    strcpy(token.valor, buffer);

    token.linha = linha;
    token.coluna = coluna;

    return token;
}

Token analisar_string(FILE *entrada, int linha, int coluna) {

    char buffer[256];
    int tamanho = 0;
    int caractere;

    while ((caractere = fgetc(entrada)) != EOF && caractere != '"') {

        if (caractere == '\n') {
            fprintf(stderr, "sayonara_queen: socorro\n");
            fprintf(stderr, "Erro na linha %d, coluna %d: string nao encerrada.\n", linha, coluna);
            exit(1);
        }

        if (caractere == '\\') {

            caractere = fgetc(entrada);

            if (caractere != 'n' && caractere != 't' &&
                caractere != '"' && caractere != '\\') {

                fprintf(stderr, "sayonara_queen: socorro\n");
                fprintf(stderr, "Erro na linha %d, coluna %d: escape inválido.\n", linha, coluna);
                exit(1);
            }

            if (tamanho >= 254) {
                fprintf(stderr, "Erro: string muito longa.\n");
                exit(1);
            }

            buffer[tamanho++] = '\\';
            buffer[tamanho++] = (char)caractere;
            continue;
        }

        if (tamanho >= 255) {
            fprintf(stderr, "Erro: string muito longa.\n");
            exit(1);
        }

        buffer[tamanho++] = (char)caractere;
    }

    if (caractere == EOF) {
        fprintf(stderr, "sayonara_queen: socorro\n");
        fprintf(stderr, "Erro na linha %d, coluna %d: string não encerrada.\n", linha, coluna);
        exit(1);
    }

    return criar_token_literal(TOKEN_STRING, buffer, tamanho, linha, coluna);
}

Token analisar_caractere(FILE *entrada, int linha, int coluna) {

    char buffer[2];
    int caractere = fgetc(entrada);

    if (caractere == EOF || caractere == '\n') {
        fprintf(stderr, "sayonara_queen: socorro\n");
        fprintf(stderr, "Erro na linha %d, coluna %d: caractere invalido.\n", linha, coluna);
        exit(1);
    }

    if (caractere == '\'') {
        fprintf(stderr, "sayonara_queen: socorro\n");
        fprintf(stderr, "Erro na linha %d, coluna %d: esperado exatamente um caractere entre aspas simples.\n", linha, coluna);
        exit(1);
    }

    if (caractere == '\\') {
        fprintf(stderr, "sayonara_queen: socorro\n");
        fprintf(stderr, "Erro na linha %d, coluna %d: escapes em caracteres ainda nao sao permitidos.\n", linha, coluna);
        exit(1);
    }

    buffer[0] = (char)caractere;

    int fechamento = fgetc(entrada);

    if (fechamento != '\'') {
        fprintf(stderr, "sayonara_queen: socorro\n");
        fprintf(stderr, "Erro na linha %d, coluna %d: esperado exatamente um caractere entre aspas simples.\n", linha, coluna);
        exit(1);
    }

    return criar_token_literal(TOKEN_CARACTERE, buffer, 1, linha, coluna);
}

Token analisar_operador(FILE *entrada, int primeiro, int linha, int coluna) {

    char buffer[3];
    int tamanho = 1;
    int proximo;

    buffer[0] = (char)primeiro;

    if (primeiro == '=' || primeiro == '!' ||
        primeiro == '>' || primeiro == '<' ||
        primeiro == '&' || primeiro == '|') {

        proximo = fgetc(entrada);

        if (proximo == '=' &&
            (primeiro == '=' || primeiro == '!' ||
             primeiro == '>' || primeiro == '<')) {

            buffer[tamanho++] = (char)proximo;
        }
        else if (proximo == primeiro &&
                 (primeiro == '&' || primeiro == '|')) {

            buffer[tamanho++] = (char)proximo;
        }
        else {
            if (proximo != EOF) {
                ungetc(proximo, entrada);
            }

            if (primeiro == '&' || primeiro == '|') {
                fprintf(stderr, "sayonara_queen: socorro\n");
                fprintf(stderr, "Erro na linha %d, coluna %d: operador invalido.\n",
                    linha, coluna);
                exit(1);
            }

            if (primeiro == '!' ) {
                fprintf(stderr, "sayonara_queen: socorro\n");
                fprintf(stderr, "Erro na linha %d, coluna %d: operador '!' invalido.\n",
                    linha, coluna);
                exit(1);
            }
        }
    }

    buffer[tamanho] = '\0';

    Token token;

    token.tipo = TOKEN_OPERADOR;
    token.valor = malloc(tamanho + 1);

    if (token.valor == NULL) {
        fprintf(stderr, "Erro: falta de memoria.\n");
        exit(1);
    }

    strcpy(token.valor, buffer);

    token.linha = linha;
    token.coluna = coluna;

    return token;
}



static void adicionar_token(ListaTokens *lista, Token token) {

    if (lista->quantidade == lista->capacidade) {

        int nova_capacidade = lista->capacidade == 0
            ? 10
            : lista->capacidade * 2;

        Token *novos = realloc(
            lista->tokens,
            nova_capacidade * sizeof(Token)
        );

        if (novos == NULL) {
            fprintf(stderr, "Erro: falta de memoria.\n");
            exit(1);
        }

        lista->tokens = novos;
        lista->capacidade = nova_capacidade;
    }

    lista->tokens[lista->quantidade++] = token;
}

ListaTokens analisar(FILE *entrada) {

    ListaTokens lista = {NULL, 0, 0};

    int caractere;
    int linha = 1;
    int coluna = 1;

    while ((caractere = fgetc(entrada)) != EOF) {

        int linha_token = linha;
        int coluna_token = coluna;
        Token token;

        // Ignora espaços, tabulações e quebras de linha
        if (isspace((unsigned char)caractere)) {

            if (caractere == '\n') {
                linha++;
                coluna = 1;
            }
            else {
                coluna++;
            }

            continue;
        }

        // Identificadores e palavras-chave
        if (isalpha((unsigned char)caractere) || caractere == '_') {

            token = analisar_identificador(
                entrada, caractere, linha_token, coluna_token
            );

            coluna += (int)strlen(token.valor);
        }

        // Números inteiros e decimais
        else if (isdigit((unsigned char)caractere)) {

            token = analisar_numero(
                entrada, caractere, linha_token, coluna_token
            );

            coluna += (int)strlen(token.valor);
        }

        // Strings
        else if (caractere == '"') {

            token = analisar_string(
                entrada, linha_token, coluna_token
            );

            coluna += (int)strlen(token.valor) + 2;
        }

        // Caracteres
        else if (caractere == '\'') {

            token = analisar_caractere(
                entrada, linha_token, coluna_token
            );

            coluna += (int)strlen(token.valor) + 2;
        }

        // Operadores
        else if (strchr("+-*/%=!><&|", caractere) != NULL) {

            token = analisar_operador(
                entrada, caractere, linha_token, coluna_token
            );

            if (strcmp(token.valor, "!") == 0) {
                fprintf(stderr, "sayonara_queen: socorro\n");
                fprintf(stderr, "Erro na linha %d, coluna %d: operador '!' inválido.\n",
                    linha_token, coluna_token);
                free(token.valor);
                liberar_tokens(&lista);
                exit(1);
            }

            coluna += (int)strlen(token.valor);
        }

        // Delimitadores
        else if (strchr(";(){}", caractere) != NULL) {

            token = analisar_delimitador(
                caractere, linha_token, coluna_token
            );

            coluna++;
        }

        // Caractere não reconhecido
        else {

            fprintf(stderr, "sayonara_queen: socorro\n");
            fprintf(stderr,
                "Erro na linha %d, coluna %d: caractere inválido '%c'.\n",
                linha_token, coluna_token, caractere);

            liberar_tokens(&lista);
            exit(1);
        }

        adicionar_token(&lista, token);
    }

    Token fim;

    fim.tipo = TOKEN_FIM;
    fim.valor = malloc(1);

    if (fim.valor == NULL) {
        fprintf(stderr, "Erro: falta de memoria.\n");
        liberar_tokens(&lista);
        exit(1);
    }

    fim.valor[0] = '\0';
    fim.linha = linha;
    fim.coluna = coluna;

    adicionar_token(&lista, fim);

    return lista;
}

void liberar_tokens(ListaTokens *lista) {

    for (int i = 0; i < lista->quantidade; i++) {
        free(lista->tokens[i].valor);
    }

    free(lista->tokens);

    lista->tokens = NULL;
    lista->quantidade = 0;
    lista->capacidade = 0;
}

Token analisar_delimitador(int caractere, int linha, int coluna) {

    Token token;

    token.tipo = TOKEN_DELIMITADOR;
    token.valor = malloc(2);

    if (token.valor == NULL) {
        fprintf(stderr, "Erro: falta de memoria.\n");
        exit(1);
    }

    token.valor[0] = (char)caractere;
    token.valor[1] = '\0';

    token.linha = linha;
    token.coluna = coluna;

    return token;
}


Token analisar_identificador(FILE *entrada, int primeiro, int linha, int coluna) {

    char buffer[256];
    int tamanho = 0;
    int caractere;

    buffer[tamanho++] = (char)primeiro;

    while ((caractere = fgetc(entrada)) != EOF) {

        if (isalnum(caractere) || caractere == '_') {

            if (tamanho >= 255) {
                fprintf(stderr, "sayonara_queen: socorro\n");
                fprintf(stderr, "Erro na linha %d, coluna %d: identificador muito longo.\n", linha, coluna);
                exit(1);
            }

            buffer[tamanho++] = (char)caractere;
        }
        else {
            ungetc(caractere, entrada);
            break;
        }
    }

    buffer[tamanho] = '\0';

    Token token;

    token.tipo = eh_palavra_chave(buffer)
        ? TOKEN_PALAVRA_CHAVE
        : TOKEN_IDENTIFICADOR;

    token.valor = malloc(tamanho + 1);

    if (token.valor == NULL) {
        fprintf(stderr, "Erro: falta de memoria.\n");
        exit(1);
    }

    strcpy(token.valor, buffer);

    token.linha = linha;
    token.coluna = coluna;

    return token;
}

int eh_palavra_chave(const char *texto) {

    const char *palavras[] = {
        "Gentiy_e_simpliys",
        "Baguncei_a_divisao",
        "Solzinho_tumblr",
        "Friozinho_tumblr",
        "Serviu",
        "Serviu_no_Flop",
        "Flopou",
        "Quero_sair_daqui",
        "Mana_Motivo_Um",
        "Passada",
        "Hello_Dubai",
        "Acho_Auge"
    };

    int quantidade = sizeof(palavras) / sizeof(palavras[0]);

    for (int i = 0; i < quantidade; i++) {
        if (strcasecmp(texto, palavras[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

void imprimir_tokens(ListaTokens lista) {

    const char *nomes[] = {
        "IDENTIFICADOR",
        "INTEIRO",
        "DECIMAL",
        "STRING",
        "CARACTERE",
        "OPERADOR",
        "DELIMITADOR",
        "PALAVRA_CHAVE",
        "FIM"
    };

    for (int i = 0; i < lista.quantidade; i++) {

        Token token = lista.tokens[i];

        printf(
            "Linha: %d | Coluna: %d | Tipo: %s | Valor: %s\n",
            token.linha,
            token.coluna,
            nomes[token.tipo],
            token.valor
        );
    }
}