#include "lexer.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
static char peek(const Lexer *l) { return l->position < l->length ? l->source[l->position] : '\0'; }
static char peek_next(const Lexer *l) { size_t n=l->position+1; return n<l->length?l->source[n]:'\0'; }
static char advance(Lexer *l) {
 char c=peek(l); if(c=='\0') return c; l->position++;
 if(c=='\n'){l->line++;l->column=1;}else{l->column++;} return c;
}
static Token make_token(const Lexer *l,TokenType t,size_t s,unsigned int line,unsigned int col){
 Token token={t,s,l->position-s,line,col}; return token;
}
static Token error_token(Lexer *l,size_t s,unsigned int line,unsigned int col,const char *msg){
 (void)snprintf(l->error,sizeof(l->error),"%s",msg); return make_token(l,TOKEN_ERROR,s,line,col);
}
static int alpha(char c){return isalpha((unsigned char)c)||c=='_';}
static int digit(char c){return isdigit((unsigned char)c);}
static TokenType keyword(const char *s,size_t n){
 if(n==3&&memcmp(s,"let",3)==0)return TOKEN_LET;
 if(n==2&&memcmp(s,"fn",2)==0)return TOKEN_FN;
 if(n==6&&memcmp(s,"return",6)==0)return TOKEN_RETURN;
 if(n==4&&memcmp(s,"true",4)==0)return TOKEN_TRUE;
 if(n==5&&memcmp(s,"false",5)==0)return TOKEN_FALSE;
 return TOKEN_IDENTIFIER;
}
void lexer_init(Lexer *l,const char *source,size_t length){
 l->source=source;l->length=length;l->position=0;l->line=1;l->column=1;l->error[0]='\0';
}
Token lexer_next(Lexer *l){
 for(;;){
  while(peek(l)==' '||peek(l)=='\r'||peek(l)=='\t'||peek(l)=='\n')advance(l);
  if(peek(l)=='/'&&peek_next(l)=='/'){while(peek(l)!='\n'&&peek(l)!='\0')advance(l);continue;}
  break;
 }
 size_t start=l->position; unsigned int line=l->line,col=l->column; char c=advance(l);
 if(c=='\0')return make_token(l,TOKEN_EOF,start,line,col);
 if(alpha(c)){while(alpha(peek(l))||digit(peek(l)))advance(l);return make_token(l,keyword(l->source+start,l->position-start),start,line,col);}
 if(digit(c)){while(digit(peek(l)))advance(l);return make_token(l,TOKEN_INTEGER,start,line,col);}
 if(c=='"'){
  while(peek(l)!='"'&&peek(l)!='\0'){
   if(peek(l)=='\\'){advance(l);if(peek(l)!='\0')advance(l);}else advance(l);
  }
  if(peek(l)=='\0')return error_token(l,start,line,col,"unterminated string literal");
  advance(l);return make_token(l,TOKEN_STRING,start,line,col);
 }
 switch(c){
  case '(':return make_token(l,TOKEN_LEFT_PAREN,start,line,col);
  case ')':return make_token(l,TOKEN_RIGHT_PAREN,start,line,col);
  case '{':return make_token(l,TOKEN_LEFT_BRACE,start,line,col);
  case '}':return make_token(l,TOKEN_RIGHT_BRACE,start,line,col);
  case ',':return make_token(l,TOKEN_COMMA,start,line,col);
  case ';':return make_token(l,TOKEN_SEMICOLON,start,line,col);
  case ':':return make_token(l,TOKEN_COLON,start,line,col);
  case '+':return make_token(l,TOKEN_PLUS,start,line,col);
  case '*':return make_token(l,TOKEN_STAR,start,line,col);
  case '/':return make_token(l,TOKEN_SLASH,start,line,col);
  case '-':if(peek(l)=='>'){advance(l);return make_token(l,TOKEN_ARROW,start,line,col);}return make_token(l,TOKEN_MINUS,start,line,col);
  case '=':if(peek(l)=='='){advance(l);return make_token(l,TOKEN_EQUAL_EQUAL,start,line,col);}return make_token(l,TOKEN_EQUAL,start,line,col);
  case '!':if(peek(l)=='='){advance(l);return make_token(l,TOKEN_BANG_EQUAL,start,line,col);}break;
  case '<':if(peek(l)=='='){advance(l);return make_token(l,TOKEN_LESS_EQUAL,start,line,col);}return make_token(l,TOKEN_LESS,start,line,col);
  case '>':if(peek(l)=='='){advance(l);return make_token(l,TOKEN_GREATER_EQUAL,start,line,col);}return make_token(l,TOKEN_GREATER,start,line,col);
  default:break;
 }
 return error_token(l,start,line,col,"unexpected character");
}
const char *token_type_name(TokenType type){
 static const char *const names[]={"EOF","ERROR","IDENTIFIER","INTEGER","STRING","LET","FN","RETURN","TRUE","FALSE","LEFT_PAREN","RIGHT_PAREN","LEFT_BRACE","RIGHT_BRACE","COMMA","SEMICOLON","COLON","PLUS","MINUS","STAR","SLASH","EQUAL","EQUAL_EQUAL","BANG_EQUAL","LESS","LESS_EQUAL","GREATER","GREATER_EQUAL","ARROW"};
 size_t count=sizeof(names)/sizeof(names[0]);return (size_t)type<count?names[type]:"UNKNOWN";
}
