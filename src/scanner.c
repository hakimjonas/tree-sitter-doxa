// External scanner for Doxa's nested block comments.
//
// tree-sitter's built-in lexing cannot count nesting depth, so `/* */
// block comments that nest are declared as an external token and
// scanned here. The scanner consumes `/* ... */` spans, tracking the
// depth of nested `/*` openings, and reports the whole span as one
// `block_comment` token.

#include "tree_sitter/parser.h"

#include <stdbool.h>
#include <stdint.h>

enum TokenType {
  BLOCK_COMMENT,
};

void *tree_sitter_doxa_external_scanner_create(void) { return NULL; }

void tree_sitter_doxa_external_scanner_destroy(void *payload) {}

unsigned tree_sitter_doxa_external_scanner_serialize(void *payload,
                                                     char *buffer) {
  return 0;
}

void tree_sitter_doxa_external_scanner_deserialize(void *payload,
                                                   const char *buffer,
                                                   unsigned length) {}

bool tree_sitter_doxa_external_scanner_scan(void *payload, TSLexer *lexer,
                                             const bool *valid_symbols) {
  if (!valid_symbols[BLOCK_COMMENT]) {
    return false;
  }
  // The scanner may be invoked with the cursor on whitespace ahead of
  // the comment; skip it (marked as skipped) before matching `/*`.
  // Without this, a comment separated from the previous token by a
  // space is never recognized: the scanner would bail on the space
  // and the internal lexer would consume `/*` as an error character.
  while (lexer->lookahead == ' ' || lexer->lookahead == '\t' ||
         lexer->lookahead == '\r' || lexer->lookahead == '\n') {
    lexer->advance(lexer, true);
  }
  if (lexer->lookahead != '/') {
    return false;
  }
  lexer->advance(lexer, false);
  if (lexer->lookahead != '*') {
    return false;
  }
  lexer->advance(lexer, false);

  unsigned depth = 1;
  while (depth > 0) {
    if (lexer->eof(lexer)) {
      // Unterminated comment: report what was consumed so the parser
      // can recover with a MISSING node instead of stalling.
      lexer->result_symbol = BLOCK_COMMENT;
      return true;
    }
    int32_t c = lexer->lookahead;
    if (c == '/') {
      lexer->advance(lexer, false);
      if (lexer->lookahead == '*') {
        lexer->advance(lexer, false);
        depth += 1;
      }
    } else if (c == '*') {
      lexer->advance(lexer, false);
      if (lexer->lookahead == '/') {
        lexer->advance(lexer, false);
        depth -= 1;
      }
    } else {
      lexer->advance(lexer, false);
    }
  }

  lexer->result_symbol = BLOCK_COMMENT;
  return true;
}
