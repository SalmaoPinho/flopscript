# Análise semântica

## Regra principal: compatibilidade de tipos
O valor atribuído precisa ser compatível com o tipo da variável (`tipos_compativeis` em `src/parser.c`).

- Tipos iguais são aceitos.
- Um decimal aceita um inteiro.
- Um inteiro aceita o resultado de uma comparação (0 ou 1).
- Qualquer outra combinação é erro.

Exemplo (`exemplos/invalidos/semanticos/tipo_incompativel.flop`):
```
Solzinho_tumblr nome = "Maria";

nome = 25;
```
A sintaxe está correta (`id = expressao ;`), mas o significado não: `nome` é texto e `25` é inteiro.

**Erro sintático x semântico:** o sintático acontece quando a ordem dos tokens não segue a gramática (ex.: falta `;`). O semântico acontece quando a frase segue a gramática, mas não faz sentido.

## Outras regras implementadas
- Variável não declarada ou declarada duas vezes (não há redeclaração em bloco interno).
- Variáveis de um bloco ou `for` deixam de existir ao sair dele.
- Aritmética só com números; `%` só com inteiros.
- `&&`, `||` e condições exigem expressões lógicas.
- Texto e caractere só aceitam `==` e `!=`, entre valores do mesmo tipo.
