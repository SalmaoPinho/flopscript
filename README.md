# flopscript — Trabalho Final de Compiladores

- **Instituição:** Pontifícia Universidade Católica de Goiás (PUC Goiás)
- **Disciplina:** Compiladores
- **Integrante(s):** Samuel Pinho dos Santos Cardoso, Arthur Rodrigues, Arthur Oliveira
- **Linguagem de implementação:** C
- **Gravação e transcrição no Microsoft Teams:** [Inserir link]

> **Situação atual:** os arquivos em `src/` e `testes/`, assim como o `Makefile`,
> estão vazios e servem apenas como estrutura inicial. O compilador ainda não está
> implementado. As descrições técnicas e os comandos abaixo são uma especificação
> e um roteiro; não representam funcionalidades implementadas nem resultados de
> testes executados. Atualize esta documentação após implementar e validar cada
> etapa.

## 1. Finalidade e visão geral

O **flopscript** é proposto como uma linguagem imperativa pequena para declarar
variáveis, calcular expressões aritméticas, avaliar condições e exibir resultados.
O trabalho deverá ser implementado em C e percorrer as etapas de pré-processamento,
análise léxica, análise sintática e análise semântica. **Defina o comportamento final
do programa** após a implementação: interpretador, tradutor ou apenas analisador.

### Exemplo proposto

```text
var x = 10;
var y = 20;
se (x < y) {
    escreva(x + y);
}
```

Confirme que os comandos e operadores deste exemplo correspondem à linguagem
efetivamente implementada.

## 2. Organização sugerida

Organize os arquivos de acordo com a implementação. Esta é uma estrutura prevista,
não uma lista de arquivos que já existem:

```text
flopscript/
├── README.md
├── src/
│   ├── main.c
│   ├── preprocessador.c
│   ├── lexer.c
│   ├── parser.c
│   └── semantico.c
├── testes/
│   ├── valido_completo.txt
│   ├── erro_lexico.txt
│   ├── erro_sintatico.txt
│   └── erro_semantico.txt
└── Makefile
```

Adapte os nomes e a divisão dos arquivos ao código real.

## 3. Pré-processamento

Descreva aqui o que o pré-processador realmente faz antes da análise léxica:

- **Leitura da entrada:** [informar como o arquivo é aberto e lido]
- **Comentários:** [informar se há comentários e como são removidos]
- **Espaços e quebras de linha:** [informar o que é normalizado ou preservado]
- **Localização de erros:** [informar como as linhas são contadas]

Não declare remoção ou normalização de conteúdo que o código não execute.

## 4. Analisador léxico e tokens

Preencha a tabela com os tokens realmente reconhecidos pelo lexer. Os nomes abaixo
são exemplos de nomenclatura, não uma lista confirmada pela implementação.

| Categoria | Exemplos ou padrão | Token gerado |
|---|---|---|
| Palavras reservadas | `var`, `se`, `senao`, `escreva` | `[TOKENS IMPLEMENTADOS]` |
| Identificadores | `[a-zA-Z_][a-zA-Z0-9_]*` | `[TOKEN IMPLEMENTADO]` |
| Números | `[INFORMAR FORMATOS ACEITOS]` | `[TOKENS IMPLEMENTADOS]` |
| Operadores | `+`, `-`, `*`, `/`, `=`, `==`, `<`, `>` | `[TOKENS IMPLEMENTADOS]` |
| Delimitadores | `(`, `)`, `{`, `}`, `;` | `[TOKENS IMPLEMENTADOS]` |
| Fim de arquivo | fim da entrada | `[TOKEN IMPLEMENTADO]` |

**Erros léxicos:** descreva a mensagem e o comportamento observados quando há
caractere inválido, incluindo se a linha é informada.

## 5. Análise sintática e gramática

- **Método:** [informar o método realmente implementado, por exemplo, descida
  recursiva]
- **Recuperação de erros:** [informar se o parser interrompe ou continua após erro]

Gramática inicial proposta — ajuste-a para corresponder ao parser e aos tokens
implementados:

```bnf
<programa>       ::= <lista_cmd>
<lista_cmd>      ::= <comando> <lista_cmd> | ε
<comando>        ::= <declaracao> | <atribuicao> | <condicional> | <escrita>
<declaracao>     ::= "var" ID "=" <expressao> ";"
<atribuicao>     ::= ID "=" <expressao> ";"
<condicional>    ::= "se" "(" <condicao> ")" "{" <lista_cmd> "}"
<escrita>        ::= "escreva" "(" <expressao> ")" ";"
<condicao>       ::= <expressao> <op_rel> <expressao>
<op_rel>         ::= "==" | "!=" | "<" | "<=" | ">" | ">="
<expressao>      ::= <termo> (("+" | "-") <termo>)*
<termo>          ::= <unario> (("*" | "/") <unario>)*
<unario>         ::= ("+" | "-") <unario> | <primario>
<primario>       ::= ID | NUM | "(" <expressao> ")"
```

Esta gramática é apenas uma proposta: remova produções e operadores que não sejam
suportados e inclua as construções que o parser aceitar.

## 6. Análise semântica

Documente somente as regras verificadas pelo código e a estrutura usada para isso:

- **Tabela de símbolos:** [informar estrutura de dados, campos e escopo]
- **Declaração duplicada:** [informar se é detectada e como]
- **Uso de variável não declarada:** [informar se é detectado e como]
- **Tipos e operações:** [informar regras implementadas, se houver]
- **Localização de erros:** [informar se a linha é reportada]

Em geral, um erro sintático ocorre quando a entrada não segue a gramática; um erro
semântico ocorre quando uma construção sintaticamente válida viola uma regra da
linguagem, como usar uma variável não declarada. Inclua apenas os exemplos que o
programa efetivamente detecta.

## 7. Compilação e execução

Os comandos a seguir são um modelo para um projeto cuja estrutura e ponto de entrada
sejam compatíveis. **Ainda não podem ser executados neste repositório**, pois os arquivos de código
estão vazios.

### Linux

```sh
gcc src/*.c -o compilador
./compilador testes/valido_completo.txt
```

### Windows com MinGW

```powershell
gcc src\*.c -o compilador.exe
.\compilador.exe testes\valido_completo.txt
```

Se houver dependências, flags ou um Makefile, substitua os comandos pelos comandos
reais e testados.

## 8. Testes realizados

Adicione os quatro arquivos de teste indicados abaixo. Para cada caso, registre a
entrada, o comando executado e a saída copiada do programa. **Não preencha uma saída
esperada como se fosse resultado obtido**: execute o compilador e registre o
resultado real.

### 8.1 Entrada válida — `testes/valido_completo.txt`

Entrada proposta:

```text
var a = 5;
escreva(a + 3);
```

- **Saída obtida:** [executar e colar a saída real]
- **Resultado esperado:** [descrever conforme o comportamento implementado]

### 8.2 Erro léxico — `testes/erro_lexico.txt`

Entrada proposta:

```text
var a = 10 $ 2;
```

- **Saída obtida:** [executar e colar a mensagem real]

### 8.3 Erro sintático — `testes/erro_sintatico.txt`

Entrada proposta (declaração sem ponto e vírgula):

```text
var a = 10
```

- **Saída obtida:** [executar e colar a mensagem real]

### 8.4 Erro semântico — `testes/erro_semantico.txt`

Entrada proposta (uso de variável não declarada):

```text
escreva(nao_declarada + 1);
```

- **Saída obtida:** [executar e colar a mensagem real]

## 9. Roteiro para a apresentação

1. Apresente o objetivo e um exemplo de programa flopscript.
2. Mostre como a entrada é pré-processada e quais tokens o lexer produz.
3. Explique o método sintático e as produções implementadas.
4. Mostre a tabela de símbolos e as regras semânticas.
5. Compile o programa e execute os quatro casos de teste.
6. Compartilhe o link da gravação e confirme que a gravação e a transcrição estão
   acessíveis aos avaliadores.
