#ifndef PROISC_LEXER_H
#define PROISC_LEXER_H
#include <stddef.h>
typedef enum {
 TOKEN_EOF=0, TOKEN_ERROR, TOKEN_IDENTIFIER, TOKEN_INTEGER, TOKEN_STRING,
 TOKEN_LET, TOKEN_FN, TOKEN_RETURN, TOKEN_TRUE, TOKEN_FALSE,
 TOKEN_LEFT_PAREN, TOKEN_RIGHT_PAREN, TOKEN_LEFT_BRACE, TOKEN_RIGHT_BRACE,
 TOKEN_COMMA, TOKEN_SEMICOLON, TOKEN_COLON, TOKEN_PLUS, TOKEN_MINUS,
 TOKEN_STAR, TOKEN_SLASH, TOKEN_EQUAL, TOKEN_EQUAL_EQUAL, TOKEN_BANG_EQUAL,
 TOKEN_LESS, TOKEN_LESS_EQUAL, TOKEN_GREATER, TOKEN_GREATER_EQUAL, TOKEN_ARROW
} TokenType;
typedef struct { TokenType type; size_t start; size_t length; unsigned int line; unsigned int column; } Token;
typedef struct {
 const char *source; size_t length; size_t position;
 unsigned int line; unsigned int column; char error[128];
} Lexer;
void lexer_init(Lexer *lexer, const char *source, size_t length);
Token lexer_next(Lexer *lexer);
const char *token_type_name(TokenType type);
#endif
