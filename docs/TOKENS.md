# Tokens reconhecidos

| Token | O que é | Exemplos |
|---|---|---|
| PALAVRA_CHAVE | palavra reservada | `Serviu`, `Hello_Dubai` |
| IDENTIFICADOR | letra ou `_`, depois letras, números ou `_` | `idade`, `_x1` |
| INTEIRO | dígitos | `18` |
| DECIMAL | dígitos, ponto, dígitos | `1.75` |
| STRING | texto entre aspas duplas (`\n \t \" \\`) | `"Maria"` |
| CARACTERE | um caractere entre aspas simples | `'M'` |
| OPERADOR | | `+ - * / % = == != > < >= <= && \|\|` |
| DELIMITADOR | | `; ( ) { }` |
| FIM | fim do arquivo | |

Palavras reservadas: `Gentiy_e_simpliys`, `Baguncei_a_divisao`, `Solzinho_tumblr`, `Friozinho_tumblr`, `Serviu`, `Serviu_no_Flop`, `Flopou`, `Quero_sair_daqui`, `Mana_Motivo_Um`, `Passada`, `Hello_Dubai`, `Acho_Auge`.

## Demonstração (`exemplos/validos/teste_lexer.flop`)

```
Gentiy_e_simpliys idade = 18;
Baguncei_a_divisao altura = 1.75;
Solzinho_tumblr nome = "Maria\nSilva";
Friozinho_tumblr inicial = 'M';

Serviu (idade >= 18) {
    Hello_Dubai(nome);
}```

Saída:

```
--- Tokens reconhecidos ---
Linha: 1 | Coluna: 1 | Tipo: PALAVRA_CHAVE | Valor: Gentiy_e_simpliys
Linha: 1 | Coluna: 19 | Tipo: IDENTIFICADOR | Valor: idade
Linha: 1 | Coluna: 25 | Tipo: OPERADOR | Valor: =
Linha: 1 | Coluna: 27 | Tipo: INTEIRO | Valor: 18
Linha: 1 | Coluna: 29 | Tipo: DELIMITADOR | Valor: ;
Linha: 2 | Coluna: 1 | Tipo: PALAVRA_CHAVE | Valor: Baguncei_a_divisao
Linha: 2 | Coluna: 20 | Tipo: IDENTIFICADOR | Valor: altura
Linha: 2 | Coluna: 27 | Tipo: OPERADOR | Valor: =
Linha: 2 | Coluna: 29 | Tipo: DECIMAL | Valor: 1.75
Linha: 2 | Coluna: 33 | Tipo: DELIMITADOR | Valor: ;
Linha: 3 | Coluna: 1 | Tipo: PALAVRA_CHAVE | Valor: Solzinho_tumblr
Linha: 3 | Coluna: 17 | Tipo: IDENTIFICADOR | Valor: nome
Linha: 3 | Coluna: 22 | Tipo: OPERADOR | Valor: =
Linha: 3 | Coluna: 24 | Tipo: STRING | Valor: Maria\nSilva
Linha: 3 | Coluna: 38 | Tipo: DELIMITADOR | Valor: ;
Linha: 4 | Coluna: 1 | Tipo: PALAVRA_CHAVE | Valor: Friozinho_tumblr
Linha: 4 | Coluna: 18 | Tipo: IDENTIFICADOR | Valor: inicial
Linha: 4 | Coluna: 26 | Tipo: OPERADOR | Valor: =
Linha: 4 | Coluna: 28 | Tipo: CARACTERE | Valor: M
Linha: 4 | Coluna: 31 | Tipo: DELIMITADOR | Valor: ;
Linha: 6 | Coluna: 1 | Tipo: PALAVRA_CHAVE | Valor: Serviu
Linha: 6 | Coluna: 8 | Tipo: DELIMITADOR | Valor: (
Linha: 6 | Coluna: 9 | Tipo: IDENTIFICADOR | Valor: idade
Linha: 6 | Coluna: 15 | Tipo: OPERADOR | Valor: >=
Linha: 6 | Coluna: 18 | Tipo: INTEIRO | Valor: 18
Linha: 6 | Coluna: 20 | Tipo: DELIMITADOR | Valor: )
Linha: 6 | Coluna: 22 | Tipo: DELIMITADOR | Valor: {
Linha: 7 | Coluna: 5 | Tipo: PALAVRA_CHAVE | Valor: Hello_Dubai
Linha: 7 | Coluna: 16 | Tipo: DELIMITADOR | Valor: (
Linha: 7 | Coluna: 17 | Tipo: IDENTIFICADOR | Valor: nome
Linha: 7 | Coluna: 21 | Tipo: DELIMITADOR | Valor: )
Linha: 7 | Coluna: 22 | Tipo: DELIMITADOR | Valor: ;
Linha: 8 | Coluna: 1 | Tipo: DELIMITADOR | Valor: }
Linha: 8 | Coluna: 2 | Tipo: FIM | Valor: 
```
