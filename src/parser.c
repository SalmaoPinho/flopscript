
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <ctype.h>
    #include "parser.h"

    static ListaTokens *lista;
    static int posicao = 0;

    typedef struct {
        char *nome;
        TipoToken tipo;
        int escopo;
    } Variavel;

    static int nivel_escopo = 0;
    static Variavel *variaveis = NULL;
    static int quantidade_variaveis = 0;

    static Token *token_atual() {
        if (posicao >= lista->quantidade) {
            return &lista->tokens[lista->quantidade - 1];
        }

        return &lista->tokens[posicao];
    }

    static void avancar() {
        if (posicao < lista->quantidade) {
            posicao++;
        }
    }

    static int igual_ignorando_maiusculas(const char *a, const char *b) {
        while (*a && *b) {
            if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
                return 0;
            }

            a++;
            b++;
        }

        return *a == '\0' && *b == '\0';
    }

    static void erro_semantico(const char *mensagem) {
        Token *token = token_atual();

        fprintf(stderr, "Erro semantico na linha %d, coluna %d: %s\n",
            token->linha, token->coluna, mensagem);

        exit(1);
    }

    static int variavel_declarada(const char *nome) {
    for (int i = 0; i < quantidade_variaveis; i++) {
        if (igual_ignorando_maiusculas(variaveis[i].nome, nome)) {
            return 1;
        }
    }

    return 0;
}

    static TipoToken obter_tipo_variavel(const char *nome) {
    for (int i = quantidade_variaveis - 1; i >= 0; i--) {
        if (igual_ignorando_maiusculas(variaveis[i].nome, nome)) {
            return variaveis[i].tipo;
        }
    }

    erro_semantico("variavel nao declarada.");
    return TOKEN_FIM;
}

    static int eh_numerico(TipoToken tipo) {
        return tipo == TOKEN_INTEIRO || tipo == TOKEN_DECIMAL;
    }

    static int tipos_compativeis(TipoToken destino, TipoToken origem) {
        if (destino == origem) {
            return 1;
        }

        if (destino == TOKEN_DECIMAL && origem == TOKEN_INTEIRO) {
            return 1;
        }

        // Um resultado logico (0 ou 1) pode ser guardado em um inteiro
        if (destino == TOKEN_INTEIRO && origem == TOKEN_LOGICO) {
            return 1;
        }

        return 0;
    }

    static void registrar_variavel(const char *nome, TipoToken tipo) {
        if (variavel_declarada(nome)) {
            erro_semantico("variavel ja declarada.");
        }

        Variavel *nova_lista = realloc(
            variaveis,
            (quantidade_variaveis + 1) * sizeof(Variavel)
        );

        if (nova_lista == NULL) {
            printf("Erro ao alocar memoria.\n");
            exit(1);
        }

        variaveis = nova_lista;

        variaveis[quantidade_variaveis].nome = malloc(strlen(nome) + 1);

        if (variaveis[quantidade_variaveis].nome == NULL) {
            printf("Erro ao alocar memoria.\n");
            exit(1);
        }

        strcpy(variaveis[quantidade_variaveis].nome, nome);
        variaveis[quantidade_variaveis].tipo = tipo;
        variaveis[quantidade_variaveis].escopo = nivel_escopo;

        quantidade_variaveis++;
    }

    static void verificar_variavel(const char *nome) {
        if (!variavel_declarada(nome)) {
            erro_semantico("variavel nao declarada.");
        }
    }

    static void erro_sintatico(const char *mensagem) {
        Token *token = token_atual();

        fprintf(stderr, "Erro sintatico na linha %d, coluna %d: %s\n",
            token->linha, token->coluna, mensagem);

        exit(1);
    }

    static int eh_tipo() {
        Token *token = token_atual();

        if (token->tipo != TOKEN_PALAVRA_CHAVE) {
            return 0;
        }

        return igual_ignorando_maiusculas(token->valor, "Gentiy_e_simpliys") ||
            igual_ignorando_maiusculas(token->valor, "Baguncei_a_divisao") ||
            igual_ignorando_maiusculas(token->valor, "Solzinho_tumblr") ||
            igual_ignorando_maiusculas(token->valor, "Friozinho_tumblr");
    }

    static TipoToken identificar_tipo_variavel(const char *tipo) {
        if (igual_ignorando_maiusculas(tipo, "Gentiy_e_simpliys")) {
            return TOKEN_INTEIRO;
        }

        if (igual_ignorando_maiusculas(tipo, "Baguncei_a_divisao")) {
            return TOKEN_DECIMAL;
        }

        if (igual_ignorando_maiusculas(tipo, "Solzinho_tumblr")) {
            return TOKEN_STRING;
        }

        if (igual_ignorando_maiusculas(tipo, "Friozinho_tumblr")) {
            return TOKEN_CARACTERE;
        }

        erro_semantico("tipo de variavel desconhecido.");
        return TOKEN_FIM;
    }

    static TipoToken analisar_expressao();

    static TipoToken analisar_fator() {
        Token *token = token_atual();

        if (token->tipo == TOKEN_INTEIRO ||
            token->tipo == TOKEN_DECIMAL ||
            token->tipo == TOKEN_STRING ||
            token->tipo == TOKEN_CARACTERE) {

            TipoToken tipo = token->tipo;
            avancar();
            return tipo;
        }

        else if (token->tipo == TOKEN_IDENTIFICADOR) {
            TipoToken tipo = obter_tipo_variavel(token->valor);
            avancar();
            return tipo;
        }

        else if (strcmp(token->valor, "(") == 0) {
            avancar();

            TipoToken tipo = analisar_expressao();

            if (strcmp(token_atual()->valor, ")") != 0) {
                erro_sintatico("esperado ')' na expressao.");
            }

            avancar();
            return tipo;
        }

        else if (strcmp(token->valor, "-") == 0) {
            avancar();

            TipoToken tipo = analisar_fator();

            if (!eh_numerico(tipo)) {
                erro_semantico("operador '-' exige um valor numerico.");
            }

            return tipo;
        }

        erro_sintatico("expressao invalida.");
        return TOKEN_FIM;
    }

    static TipoToken analisar_termo() {
        TipoToken tipo = analisar_fator();

        while (strcmp(token_atual()->valor, "*") == 0 ||
            strcmp(token_atual()->valor, "/") == 0 ||
            strcmp(token_atual()->valor, "%") == 0) {

            char operador = token_atual()->valor[0];
            avancar();

            TipoToken proximo = analisar_fator();

            if (!eh_numerico(tipo) || !eh_numerico(proximo)) {
                erro_semantico("operacao aritmetica exige valores numericos.");
            }

            if (operador == '%' &&
                (tipo != TOKEN_INTEIRO || proximo != TOKEN_INTEIRO)) {
                erro_semantico("operador '%' exige valores inteiros.");
            }

            if (tipo == TOKEN_DECIMAL || proximo == TOKEN_DECIMAL) {
                tipo = TOKEN_DECIMAL;
            }
            else {
                tipo = TOKEN_INTEIRO;
            }
        }

        return tipo;
    }

    static TipoToken analisar_expressao_aritmetica() {
        TipoToken tipo = analisar_termo();

        while (strcmp(token_atual()->valor, "+") == 0 ||
            strcmp(token_atual()->valor, "-") == 0) {

            avancar();

            TipoToken proximo = analisar_termo();

            if (!eh_numerico(tipo) || !eh_numerico(proximo)) {
                erro_semantico("operacao aritmetica exige valores numericos.");
            }

            if (tipo == TOKEN_DECIMAL || proximo == TOKEN_DECIMAL) {
                tipo = TOKEN_DECIMAL;
            }
            else {
                tipo = TOKEN_INTEIRO;
            }
        }

        return tipo;
    }

    static int eh_operador_relacional() {
        Token *token = token_atual();

        if (token->tipo != TOKEN_OPERADOR) {
            return 0;
        }

        return strcmp(token->valor, "==") == 0 ||
            strcmp(token->valor, "!=") == 0 ||
            strcmp(token->valor, ">") == 0 ||
            strcmp(token->valor, "<") == 0 ||
            strcmp(token->valor, ">=") == 0 ||
            strcmp(token->valor, "<=") == 0;
    }

    static int eh_operador_logico() {
        Token *token = token_atual();

        if (token->tipo != TOKEN_OPERADOR) {
            return 0;
        }

        return strcmp(token->valor, "&&") == 0 ||
            strcmp(token->valor, "||") == 0;
    }

    static TipoToken analisar_expressao_relacional() {
    TipoToken tipo = analisar_expressao_aritmetica();

    if (eh_operador_relacional()) {
        char operador[3];
        strcpy(operador, token_atual()->valor);

        avancar();

        TipoToken proximo = analisar_expressao_aritmetica();

        if (eh_numerico(tipo) && eh_numerico(proximo)) {
            return TOKEN_LOGICO;
        }

        if (tipo == proximo &&
            (tipo == TOKEN_STRING || tipo == TOKEN_CARACTERE) &&
            (strcmp(operador, "==") == 0 ||
             strcmp(operador, "!=") == 0)) {
            return TOKEN_LOGICO;
        }

        erro_semantico("tipos incompativeis ou operador relacional invalido.");
    }

    return tipo;
}

    static TipoToken analisar_expressao_and() {
        TipoToken tipo = analisar_expressao_relacional();

        while (token_atual()->tipo == TOKEN_OPERADOR &&
            strcmp(token_atual()->valor, "&&") == 0) {

            if (tipo != TOKEN_LOGICO) {
                erro_semantico("o operador && exige expressoes logicas.");
            }

            avancar();

            TipoToken proximo = analisar_expressao_relacional();

            if (proximo != TOKEN_LOGICO) {
                erro_semantico("o operador && exige expressoes logicas.");
            }
        }

        return tipo;
    }

    static TipoToken analisar_expressao_logica() {
    TipoToken tipo = analisar_expressao_and();

    while (eh_operador_logico() &&
           strcmp(token_atual()->valor, "||") == 0) {

        if (tipo != TOKEN_LOGICO) {
            erro_semantico("o operador || exige expressoes logicas.");
        }

        avancar();

        TipoToken proximo = analisar_expressao_and();

        if (proximo != TOKEN_LOGICO) {
            erro_semantico("o operador || exige expressoes logicas.");
        }

        tipo = TOKEN_LOGICO;
    }

    return tipo;
}

    static TipoToken analisar_expressao() {
        return analisar_expressao_logica();
    }

    static void analisar_declaracao() {
        TipoToken tipo = identificar_tipo_variavel(token_atual()->valor);

        avancar();

        if (token_atual()->tipo != TOKEN_IDENTIFICADOR) {
            erro_sintatico("esperado um identificador apos o tipo.");
        }

        registrar_variavel(token_atual()->valor, tipo);
        avancar();

        if (strcmp(token_atual()->valor, "=") == 0) {
            avancar();

            TipoToken tipo_expressao = analisar_expressao();

            if (!tipos_compativeis(tipo, tipo_expressao)) {
                erro_semantico("tipo da expressao incompatível com a variavel.");
            }
        }

        if (strcmp(token_atual()->valor, ";") != 0) {
            erro_sintatico("esperado ';' ao final da declaracao.");
        }

        avancar();
    }

    static void analisar_atribuicao() {
        TipoToken tipo_variavel = obter_tipo_variavel(token_atual()->valor);

        avancar();

        if (strcmp(token_atual()->valor, "=") != 0) {
            erro_sintatico("esperado '=' na atribuicao.");
        }

        avancar();

        TipoToken tipo_expressao = analisar_expressao();

        if (!tipos_compativeis(tipo_variavel, tipo_expressao)) {
            erro_semantico("tipo da expressao incompatível com a variavel.");
        }

        if (strcmp(token_atual()->valor, ";") != 0) {
            erro_sintatico("esperado ';' ao final da atribuicao.");
        }

        avancar();
    }   


    static void analisar_saida() {
        avancar();

        if (strcmp(token_atual()->valor, "(") != 0) {
            erro_sintatico("esperado '(' apos Hello_Dubai.");
        }

        avancar();

        analisar_expressao();

        if (strcmp(token_atual()->valor, ")") != 0) {
            erro_sintatico("esperado ')' ao final da saida.");
        }

        avancar();

        if (strcmp(token_atual()->valor, ";") != 0) {
            erro_sintatico("esperado ';' ao final da saida.");
        }

        avancar();
    }


    static void analisar_entrada() {
        avancar();

        if (strcmp(token_atual()->valor, "(") != 0) {
            erro_sintatico("esperado '(' apos Acho_Auge.");
        }

        avancar();

        if (token_atual()->tipo != TOKEN_IDENTIFICADOR) {
            erro_sintatico("esperado um identificador dentro de Acho_Auge.");
        }

        verificar_variavel(token_atual()->valor);
        avancar();

        if (strcmp(token_atual()->valor, ")") != 0) {
            erro_sintatico("esperado ')' ao final da entrada.");
        }

        avancar();

        if (strcmp(token_atual()->valor, ";") != 0) {
            erro_sintatico("esperado ';' ao final da entrada.");
        }

        avancar();
    }

    static void analisar_bloco();           
    static void analisar_condicional();


    static void analisar_for() {
    avancar();

    if (strcmp(token_atual()->valor, "(") != 0) {
        erro_sintatico("esperado '(' apos Mana_Motivo_Um.");
    }

    avancar();

    int escopo_anterior = nivel_escopo;
    nivel_escopo++;

    int escopo_for = nivel_escopo;

    // Inicializacao
    if (eh_tipo()) {
        TipoToken tipo = identificar_tipo_variavel(token_atual()->valor);

        avancar();

        if (token_atual()->tipo != TOKEN_IDENTIFICADOR) {
            erro_sintatico("esperado identificador na inicializacao do for.");
        }

        registrar_variavel(token_atual()->valor, tipo);
        avancar();

        if (strcmp(token_atual()->valor, "=") == 0) {
            avancar();

            TipoToken tipo_expressao = analisar_expressao();

            if (!tipos_compativeis(tipo, tipo_expressao)) {
                erro_semantico("tipo incompativel na inicializacao do for.");
            }
        }
    }
    else if (token_atual()->tipo == TOKEN_IDENTIFICADOR) {
        TipoToken tipo_variavel = obter_tipo_variavel(token_atual()->valor);
        avancar();

        if (strcmp(token_atual()->valor, "=") != 0) {
            erro_sintatico("esperado '=' na inicializacao do for.");
        }

        avancar();

        TipoToken tipo_expressao = analisar_expressao();

        if (!tipos_compativeis(tipo_variavel, tipo_expressao)) {
            erro_semantico("tipo incompativel na inicializacao do for.");
        }
    }

    if (strcmp(token_atual()->valor, ";") != 0) {
        erro_sintatico("esperado ';' apos inicializacao do for.");
    }

    avancar();

    // Condicao
    if (strcmp(token_atual()->valor, ";") != 0) {
        TipoToken tipo_condicao = analisar_expressao();

        if (tipo_condicao != TOKEN_LOGICO) {
            erro_semantico("a condicao do for deve ser uma expressao logica.");
        }
    }

    if (strcmp(token_atual()->valor, ";") != 0) {
        erro_sintatico("esperado ';' apos condicao do for.");
    }

    avancar();

    // Atualizacao
    if (token_atual()->tipo == TOKEN_IDENTIFICADOR) {
        TipoToken tipo_variavel = obter_tipo_variavel(token_atual()->valor);
        avancar();

        if (strcmp(token_atual()->valor, "=") != 0) {
            erro_sintatico("esperado '=' na atualizacao do for.");
        }

        avancar();

        TipoToken tipo_expressao = analisar_expressao();

        if (!tipos_compativeis(tipo_variavel, tipo_expressao)) {
            erro_semantico("tipo incompativel na atualizacao do for.");
        }
    }

    if (strcmp(token_atual()->valor, ")") != 0) {
        erro_sintatico("esperado ')' ao final do for.");
    }

    avancar();

    analisar_bloco();

    // Remocao das variaveis do escopo do for
    for (int i = 0; i < quantidade_variaveis;) {
        if (variaveis[i].escopo == escopo_for) {
            free(variaveis[i].nome);

            for (int j = i; j < quantidade_variaveis - 1; j++) {
                variaveis[j] = variaveis[j + 1];
            }

            quantidade_variaveis--;
        }
        else {
            i++;
        }
    }

    nivel_escopo = escopo_anterior;
}

    static void analisar_repeticao() {
        avancar();

        if (strcmp(token_atual()->valor, "(") != 0) {
            erro_sintatico("esperado '(' apos Quero_sair_daqui.");
        }

        avancar();

        TipoToken tipo_condicao = analisar_expressao();

        if (tipo_condicao != TOKEN_LOGICO) {
            erro_semantico("a condicao do while deve ser uma expressao logica.");
        }

        if (strcmp(token_atual()->valor, ")") != 0) {
            erro_sintatico("esperado ')' apos a condicao.");
        }

        avancar();

        analisar_bloco();
    }

    static void analisar_retorno() {
        avancar();

        analisar_expressao();

        if (strcmp(token_atual()->valor, ";") != 0) {
            erro_sintatico("esperado ';' apos o retorno.");
        }

        avancar();
    }

    static void analisar_bloco() {
    if (strcmp(token_atual()->valor, "{") != 0) {
        erro_sintatico("esperado '{' para iniciar o bloco.");
    }

    nivel_escopo++;
    int escopo_atual = nivel_escopo;

    avancar();

    while (token_atual()->tipo != TOKEN_FIM &&
           strcmp(token_atual()->valor, "}") != 0) {

        if (eh_tipo()) {
            analisar_declaracao();
        }
        else if (token_atual()->tipo == TOKEN_IDENTIFICADOR) {
            analisar_atribuicao();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Hello_Dubai")) {
            analisar_saida();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Acho_Auge")) {
            analisar_entrada();
        }
        else if (strcmp(token_atual()->valor, "{") == 0) {
            analisar_bloco();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Serviu")) {
            analisar_condicional();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Quero_sair_daqui")) {
            analisar_repeticao();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Mana_Motivo_Um")) {
            analisar_for();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Passada")) {
            analisar_retorno();
        }
        else {
            erro_sintatico("comando nao reconhecido dentro do bloco.");
        }
    }

    if (strcmp(token_atual()->valor, "}") != 0) {
        erro_sintatico("esperado '}' para finalizar o bloco.");
    }

    avancar();

    for (int i = 0; i < quantidade_variaveis;) {
    if (variaveis[i].escopo == escopo_atual) {
        free(variaveis[i].nome);

        for (int j = i; j < quantidade_variaveis - 1; j++) {
            variaveis[j] = variaveis[j + 1];
        }

        quantidade_variaveis--;
    }
    else {
        i++;
    }
}

    nivel_escopo--;
}



    static void analisar_condicional() {
        avancar();

        if (strcmp(token_atual()->valor, "(") != 0) {
            erro_sintatico("esperado '(' apos Serviu.");
        }

        avancar();

        TipoToken tipo_condicao = analisar_expressao();

        if (tipo_condicao != TOKEN_LOGICO) {
    erro_semantico("a condicao do if deve ser uma expressao logica.");
}

        if (strcmp(token_atual()->valor, ")") != 0) {
            erro_sintatico("esperado ')' apos a condicao.");
        }

        avancar();
        analisar_bloco();

        while (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
            igual_ignorando_maiusculas(token_atual()->valor, "Serviu_no_Flop")) {

            avancar();

            if (strcmp(token_atual()->valor, "(") != 0) {
                erro_sintatico("esperado '(' apos Serviu_no_Flop.");
            }

            avancar();

            tipo_condicao = analisar_expressao();

            if (tipo_condicao != TOKEN_LOGICO) {
                erro_semantico("a condicao do else if deve ser uma expressao logica.");
            }

            if (strcmp(token_atual()->valor, ")") != 0) {
                erro_sintatico("esperado ')' apos a condicao.");
            }

            avancar();
            analisar_bloco();
        }

        if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
            igual_ignorando_maiusculas(token_atual()->valor, "Flopou")) {

            avancar();
            analisar_bloco();
        }
    }


    void analisar_sintaxe(ListaTokens tokens) {
    nivel_escopo = 0;
    lista = &tokens;
    posicao = 0;

    for (int i = 0; i < quantidade_variaveis; i++) {
        free(variaveis[i].nome);
    }

    free(variaveis);
    variaveis = NULL;
    quantidade_variaveis = 0;

    while (token_atual()->tipo != TOKEN_FIM) {

        if (eh_tipo()) {
            analisar_declaracao();
        }
        else if (token_atual()->tipo == TOKEN_IDENTIFICADOR) {
            analisar_atribuicao();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Hello_Dubai")) {
            analisar_saida();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Acho_Auge")) {
            analisar_entrada();
        }
        else if (strcmp(token_atual()->valor, "{") == 0) {
            analisar_bloco();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Serviu")) {
            analisar_condicional();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Quero_sair_daqui")) {
            analisar_repeticao();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Mana_Motivo_Um")) {
            analisar_for();
        }
        else if (token_atual()->tipo == TOKEN_PALAVRA_CHAVE &&
                 igual_ignorando_maiusculas(token_atual()->valor, "Passada")) {
            analisar_retorno();
        }
        else {
            erro_sintatico("comando nao reconhecido pelo parser.");
        }
    }

    printf("\nAnalise sintatica e semantica concluida com sucesso!\n");
}
