# Gramática Livre de Contexto

Notação: `{ }` repete zero ou mais vezes, `[ ]` é opcional, `|` é alternativa. Terminais entre aspas; `id`, `inteiro`, `decimal`, `string` e `caractere` vêm do léxico.

```
programa     -> { comando } FIM

comando      -> declaracao | atribuicao | saida | entrada | bloco
              | condicional | repeticao | para | retorno

declaracao   -> tipo id [ "=" expressao ] ";"
tipo         -> "Gentiy_e_simpliys" | "Baguncei_a_divisao"
              | "Solzinho_tumblr"   | "Friozinho_tumblr"
atribuicao   -> id "=" expressao ";"
saida        -> "Hello_Dubai" "(" expressao ")" ";"
entrada      -> "Acho_Auge" "(" id ")" ";"
bloco        -> "{" { comando } "}"
condicional  -> "Serviu" "(" expressao ")" bloco
                { "Serviu_no_Flop" "(" expressao ")" bloco }
                [ "Flopou" bloco ]
repeticao    -> "Quero_sair_daqui" "(" expressao ")" bloco
para         -> "Mana_Motivo_Um" "(" [ inicio ] ";" [ expressao ] ";" [ passo ] ")" bloco
inicio       -> tipo id [ "=" expressao ] | passo
passo        -> id "=" expressao
retorno      -> "Passada" expressao ";"

expressao    -> e_and { "||" e_and }
e_and        -> relacional { "&&" relacional }
relacional   -> aritmetica [ op_rel aritmetica ]
op_rel       -> "==" | "!=" | ">" | "<" | ">=" | "<="
aritmetica   -> termo { ( "+" | "-" ) termo }
termo        -> fator { ( "*" | "/" | "%" ) fator }
fator        -> inteiro | decimal | string | caractere | id
              | "(" expressao ")" | "-" fator
```

**Método:** análise descendente recursiva. Cada regra principal tem uma função em `src/parser.c`. A ordem das regras de expressão define a precedência: `*` antes de `+`, depois comparações, `&&` e por último `||`.
