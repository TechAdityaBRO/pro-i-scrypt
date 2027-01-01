#include "lexer.h"
#include <stdio.h>
#include <string.h>
static int at_end(const Lexer *l){return l->position>=l->length;}
static char peek(const Lexer *l){return at_end(l)?'\0':l->source[l->position];}
static char peek_next(const Lexer *l){size_t n=l->position+1;return n<l->length?l->source[n]:'\0';}
static char advance(Lexer *l){
 if(at_end(l))return '\0';
 char c=l->source[l->position++];
 if(c=='\r'){l->line++;l->column=1;l->previous_was_cr=1;}
 else if(c=='\n'){if(!l->previous_was_cr)l->line++;l->column=1;l->previous_was_cr=0;}
 else{l->column++;l->previous_was_cr=0;}
 return c;
}
static Token make_token(const Lexer *l,TokenType t,size_t s,unsigned int line,unsigned int col){Token x={t,s,l->position-s,line,col};return x;}
static Token error_token(Lexer *l,size_t s,unsigned int line,unsigned int col,const char *m){(void)snprintf(l->error,sizeof(l->error),"%s",m);return make_token(l,TOKEN_ERROR,s,line,col);}
static int alpha(char c){return(c>='a'&&c<='z')||(c>='A'&&c<='Z')||c=='_';}
static int digit(char c){return c>='0'&&c<='9';}
static TokenType keyword(const char *s,size_t n){
 if(n==3&&memcmp(s,"let",3)==0)return TOKEN_LET;
 if(n==2&&memcmp(s,"fn",2)==0)return TOKEN_FN;
 if(n==6&&memcmp(s,"return",6)==0)return TOKEN_RETURN;
 if(n==4&&memcmp(s,"true",4)==0)return TOKEN_TRUE;
 if(n==5&&memcmp(s,"false",5)==0)return TOKEN_FALSE;
 return TOKEN_IDENTIFIER;
}
void lexer_init(Lexer *l,const char *s,size_t n){l->source=s;l->length=n;l->position=0;l->line=1;l->column=1;l->previous_was_cr=0;l->error[0]='\0';}
Token lexer_next(Lexer *l){
 for(;;){
  while(!at_end(l)&&(peek(l)==' '||peek(l)=='\r'||peek(l)=='\t'||peek(l)=='\n'))advance(l);
  if(!at_end(l)&&peek(l)=='/'&&peek_next(l)=='/'){while(!at_end(l)&&peek(l)!='\n'&&peek(l)!='\r')advance(l);continue;}
  break;
 }
 size_t s=l->position;unsigned int line=l->line,col=l->column;
 if(at_end(l))return make_token(l,TOKEN_EOF,s,line,col);
 char c=advance(l);
 if(c=='\0')return error_token(l,s,line,col,"NUL byte is not allowed in source text");
 if(alpha(c)){while(!at_end(l)&&(alpha(peek(l))||digit(peek(l))))advance(l);return make_token(l,keyword(l->source+s,l->position-s),s,line,col);}
 if(digit(c)){while(!at_end(l)&&digit(peek(l)))advance(l);return make_token(l,TOKEN_INTEGER,s,line,col);}
 if(c=='"'){
  while(!at_end(l)&&peek(l)!='"'){
   if(peek(l)=='\r'||peek(l)=='\n')return error_token(l,s,line,col,"newline in string literal");
   if(peek(l)=='\\'){advance(l);if(at_end(l)||peek(l)=='\r'||peek(l)=='\n')return error_token(l,s,line,col,"unterminated escape in string literal");advance(l);}
   else advance(l);
  }
  if(at_end(l))return error_token(l,s,line,col,"unterminated string literal");
  advance(l);return make_token(l,TOKEN_STRING,s,line,col);
 }
 switch(c){
 case '(':return make_token(l,TOKEN_LEFT_PAREN,s,line,col);
 case ')':return make_token(l,TOKEN_RIGHT_PAREN,s,line,col);
 case '{':return make_token(l,TOKEN_LEFT_BRACE,s,line,col);
 case '}':return make_token(l,TOKEN_RIGHT_BRACE,s,line,col);
 case ',':return make_token(l,TOKEN_COMMA,s,line,col);
 case ';':return make_token(l,TOKEN_SEMICOLON,s,line,col);
 case ':':return make_token(l,TOKEN_COLON,s,line,col);
 case '+':return make_token(l,TOKEN_PLUS,s,line,col);
 case '*':return make_token(l,TOKEN_STAR,s,line,col);
 case '/':return make_token(l,TOKEN_SLASH,s,line,col);
 case '-':if(!at_end(l)&&peek(l)=='>'){advance(l);return make_token(l,TOKEN_ARROW,s,line,col);}return make_token(l,TOKEN_MINUS,s,line,col);
 case '=':if(!at_end(l)&&peek(l)=='='){advance(l);return make_token(l,TOKEN_EQUAL_EQUAL,s,line,col);}return make_token(l,TOKEN_EQUAL,s,line,col);
 case '!':if(!at_end(l)&&peek(l)=='='){advance(l);return make_token(l,TOKEN_BANG_EQUAL,s,line,col);}break;
 case '<':if(!at_end(l)&&peek(l)=='='){advance(l);return make_token(l,TOKEN_LESS_EQUAL,s,line,col);}return make_token(l,TOKEN_LESS,s,line,col);
 case '>':if(!at_end(l)&&peek(l)=='='){advance(l);return make_token(l,TOKEN_GREATER_EQUAL,s,line,col);}return make_token(l,TOKEN_GREATER,s,line,col);
 default:break;
 }
 return error_token(l,s,line,col,"unexpected character");
}
const char *token_type_name(TokenType t){
 static const char *const n[]={"EOF","ERROR","IDENTIFIER","INTEGER","STRING","LET","FN","RETURN","TRUE","FALSE","LEFT_PAREN","RIGHT_PAREN","LEFT_BRACE","RIGHT_BRACE","COMMA","SEMICOLON","COLON","PLUS","MINUS","STAR","SLASH","EQUAL","EQUAL_EQUAL","BANG_EQUAL","LESS","LESS_EQUAL","GREATER","GREATER_EQUAL","ARROW"};
 size_t count=sizeof(n)/sizeof(n[0]);return(size_t)t<count?n[t]:"UNKNOWN";
}
