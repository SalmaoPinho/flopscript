# FlopScript

Trabalho Final de Compiladores – PUC Goiás

**Alunos:** Arthur de Oliveria, Arthur Rodrigues, Samuel Pinho

## Finalidade
Linguagem pequena e didática, escrita em C. O programa pré-processa o código-fonte, gera os tokens e faz a análise sintática e semântica. O resultado final é a **validação completa da entrada** (o código não é executado).

## Comandos

| FlopScript | Equivalente em C |
|---|---|
| `Gentiy_e_simpliys` | `int` |
| `Baguncei_a_divisao` | decimal |
| `Solzinho_tumblr` | texto |
| `Friozinho_tumblr` | `char` |
| `Hello_Dubai(expr);` | saída |
| `Acho_Auge(id);` | entrada |
| `Serviu` / `Serviu_no_Flop` / `Flopou` | `if` / `else if` / `else` |
| `Quero_sair_daqui` | `while` |
| `Mana_Motivo_Um` | `for` |
| `Passada expr;` | `return` |

## Regras básicas
- Comandos simples terminam com `;` e blocos usam `{ }`.
- Comentário de linha: `;-;`
- Comentário de várias linhas: começa e termina com `S2`
- Palavras reservadas e nomes de variáveis não diferenciam maiúsculas de minúsculas.
- Condições precisam ser comparações ou combinações delas com `&&` e `||`.

## Exemplo
```
Gentiy_e_simpliys idade = 20;   ;-; declaracao

Serviu (idade >= 18) {
    Hello_Dubai("Maior de idade");
}
```

## Como executar
No terminal, dentro da pasta do projeto:

```
gcc src/main.c src/preprocessor.c src/lexer.c src/parser.c -o flopscript
./flopscript exemplos/validos/teste_for.flop
```
No Windows também dá para usar o executável pronto: `flopscript.exe exemplos\validos\teste_for.flop`

## Organização
- `src/`: código-fonte
- `exemplos/validos/` e `exemplos/invalidos/` (léxicos, sintáticos, semânticos)
- `docs/`: gramática, tokens, regra semântica e testes

## Limitações
- Não há execução nem tradução do código.
- A sequência `S2` inicia um comentário mesmo no meio de um nome.
- Escreva `;-;` separado do `;` do comando por um espaço.
- Textos e nomes têm no máximo 255 caracteres; não há escapes em `char`.
- Não há operador de negação (`!`), apenas `!=`.
