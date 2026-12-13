#include "preprocessor.h"

// Espacos so sao gravados se vier outro texto depois deles na mesma linha.
// Assim os espacos sobrando no fim da linha sao eliminados.
static char espacos[1024];
static int quantidade_espacos = 0;

static void gravar(int caractere, FILE *saida) {

    if (caractere == ' ' || caractere == '\t' || caractere == '\r') {
        if (quantidade_espacos < (int)sizeof(espacos)) {
            espacos[quantidade_espacos++] = (char)caractere;
        }
        return;
    }

    if (caractere != '\n') {
        fwrite(espacos, 1, quantidade_espacos, saida);
    }

    quantidade_espacos = 0;
    fputc(caractere, saida);
}

int preprocess(FILE *entrada, FILE *saida) {

    int caractere;
    int proximo;

    int comentario_linha = 0;
    int comentario_bloco = 0;

    int dentro_string = 0;
    int dentro_caractere = 0;
    int escape = 0;

    quantidade_espacos = 0;

    while ((caractere = fgetc(entrada)) != EOF) {

        // Ignora comentarios de uma linha, mantendo a quebra de linha
        if (comentario_linha) {
            if (caractere == '\n') {
                comentario_linha = 0;
                gravar('\n', saida);
            }
            continue;
        }

        // Comentarios de varias linhas viram espacos e quebras de linha,
        // para as mensagens de erro apontarem a linha e a coluna corretas
        if (comentario_bloco) {

            if (caractere == 'S') {
                proximo = fgetc(entrada);

                if (proximo == '2') {
                    comentario_bloco = 0;
                    gravar(' ', saida);
                    gravar(' ', saida);
                    continue;
                }

                if (proximo != EOF) {
                    ungetc(proximo, entrada);
                }
            }

            gravar(caractere == '\n' ? '\n' : ' ', saida);
            continue;
        }

        // Preserva strings e caracteres
        if (dentro_string || dentro_caractere) {

            fputc(caractere, saida);

            if (escape) {
                escape = 0;
            }
            else if (caractere == '\\') {
                escape = 1;
            }
            else if (dentro_string && caractere == '"') {
                dentro_string = 0;
            }
            else if (dentro_caractere && caractere == '\'') {
                dentro_caractere = 0;
            }

            continue;
        }

        // Inicio de string ou de caractere
        if (caractere == '"' || caractere == '\'') {
            dentro_string = (caractere == '"');
            dentro_caractere = (caractere == '\'');
            gravar(caractere, saida);
            continue;
        }

        // Comentario de uma linha: ;-;
        if (caractere == ';') {

            proximo = fgetc(entrada);

            if (proximo == '-') {
                int terceiro = fgetc(entrada);

                if (terceiro == ';') {
                    comentario_linha = 1;
                    continue;
                }

                gravar(';', saida);
                gravar('-', saida);

                if (terceiro != EOF) {
                    ungetc(terceiro, entrada);
                }

                continue;
            }

            gravar(';', saida);

            if (proximo != EOF) {
                ungetc(proximo, entrada);
            }

            continue;
        }

        // Comentario de varias linhas: S2
        if (caractere == 'S') {

            proximo = fgetc(entrada);

            if (proximo == '2') {
                comentario_bloco = 1;
                gravar(' ', saida);
                gravar(' ', saida);
                continue;
            }

            gravar('S', saida);

            if (proximo != EOF) {
                ungetc(proximo, entrada);
            }

            continue;
        }

        gravar(caractere, saida);
    }

    // Verifica comentario nao encerrado
    if (comentario_bloco) {
        fprintf(stderr, "Erro: comentario S2 nao foi encerrado.\n");
        return 1;
    }

    return 0;
}
