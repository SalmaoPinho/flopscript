#include "parser.h"
#include <stdio.h>
#include "preprocessor.h"
#include "lexer.h"

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Uso: flopscript.exe <arquivo>\n");
        return 1;
    }

    FILE *arquivo = fopen(argv[1], "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo.\n");
        return 1;
    }

    FILE *processado = fopen("preprocessado.txt", "w+");

    if (processado == NULL) {
        printf("Erro ao criar arquivo temporário.\n");
        fclose(arquivo);
        return 1;
    }

    int resultado = preprocess(arquivo, processado);

    fclose(arquivo);

    if (resultado != 0) {
        fclose(processado);
        return 1;
    }

    rewind(processado);

    // Mostra o codigo depois do pre-processamento
    printf("--- Codigo pre-processado ---\n");

    int c;
    while ((c = fgetc(processado)) != EOF) {
        putchar(c);
    }

    rewind(processado);

    ListaTokens lista = analisar(processado);

    printf("\n--- Tokens reconhecidos ---\n");
    imprimir_tokens(lista);
    fflush(stdout);

    analisar_sintaxe(lista);

    liberar_tokens(&lista);

    fclose(processado);

    return 0;
}
