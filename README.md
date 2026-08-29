# tree-sitter-doxa

A [tree-sitter](https://tree-sitter.github.io/) grammar for
[Doxa](https://github.com/hakimjonas/doxa), a dependently typed proof
checker.

## Source of truth

This repository is generated. The grammar is written as a declarative
IR (`doxa.ir.json` in the Doxa repository, `tool/grammar/`) and lowered
to `src/grammar.json` by
[rumil_grammars](https://github.com/hakimjonas/rumil-dart). The
`generate.sh` script in the Doxa repository regenerates
`src/grammar.json`, runs `tree-sitter generate`, runs the corpus tests,
and syncs the query files. Hand edits to `src/grammar.json` or
`src/parser.c` are overwritten on the next regeneration.

Two files are hand-written and safe to edit here:

- `src/scanner.c` — external scanner for nested `/* /* */ */` block
  comments. tree-sitter's built-in lexing cannot count nesting depth.
- `queries/*.scm` — highlighting, bracket, indentation, and outline
  queries. The Zed extension consumes copies of these files.

## Scope

The generated parser is a structural editor backend for Zed, Neovim,
Helix, and similar consumers. It parses the Doxa surface syntax into a
concrete syntax tree for highlighting, folding, and outline views. It
does not check, elaborate, or format source code, and it does not
replace the authoritative Doxa parser (`doxa/lib/src/parse.dart`,
built on the rumil combinator library).

## Acceptance

Every file in the Doxa standard library, the checked example, and the
positive parser fixtures must parse with zero `ERROR` or `MISSING`
nodes, and `tree-sitter test` runs the corpus in `corpus/doxa.txt`.
Both run as part of `generate.sh`.

## License

GPL-3.0-or-later, matching the Doxa repository.
