#include "lexer.h"
#include <assert.h>
#include <string.h>
static Token expect(Lexer *l,TokenType type,const char *text){Token t=lexer_next(l);assert(t.type==type);assert(t.length==strlen(text));assert(memcmp(l->source+t.start,text,t.length)==0);return t;}
int main(void){
 const char source[]="// declaration\r\nlet answer = 42;\nfn greet(name) -> true { return \"hello\"; }";
 Lexer l;lexer_init(&l,source,sizeof(source)-1);
 Token t=expect(&l,TOKEN_LET,"let");assert(t.line==2&&t.column==1);
 expect(&l,TOKEN_IDENTIFIER,"answer");expect(&l,TOKEN_EQUAL,"=");expect(&l,TOKEN_INTEGER,"42");expect(&l,TOKEN_SEMICOLON,";");
 t=expect(&l,TOKEN_FN,"fn");assert(t.line==3&&t.column==1);
 expect(&l,TOKEN_IDENTIFIER,"greet");expect(&l,TOKEN_LEFT_PAREN,"(");expect(&l,TOKEN_IDENTIFIER,"name");expect(&l,TOKEN_RIGHT_PAREN,")");expect(&l,TOKEN_ARROW,"->");expect(&l,TOKEN_TRUE,"true");expect(&l,TOKEN_LEFT_BRACE,"{");expect(&l,TOKEN_RETURN,"return");expect(&l,TOKEN_STRING,"\"hello\"");expect(&l,TOKEN_SEMICOLON,";");expect(&l,TOKEN_RIGHT_BRACE,"}");expect(&l,TOKEN_EOF,"");
 lexer_init(&l,"",0);expect(&l,TOKEN_EOF,"");
 const char bad[]="\"unfinished";lexer_init(&l,bad,sizeof(bad)-1);assert(lexer_next(&l).type==TOKEN_ERROR);assert(strcmp(l.error,"unterminated string literal")==0);
 const char newline[]="\"one\ntwo\"";lexer_init(&l,newline,sizeof(newline)-1);assert(lexer_next(&l).type==TOKEN_ERROR);assert(strcmp(l.error,"newline in string literal")==0);
 const char escape[]="\"bad\\";lexer_init(&l,escape,sizeof(escape)-1);assert(lexer_next(&l).type==TOKEN_ERROR);assert(strcmp(l.error,"unterminated escape in string literal")==0);
 const char nul[]={'a','\0','b'};lexer_init(&l,nul,sizeof(nul));expect(&l,TOKEN_IDENTIFIER,"a");assert(lexer_next(&l).type==TOKEN_ERROR);assert(strcmp(l.error,"NUL byte is not allowed in source text")==0);
 const char unknown[]="@";lexer_init(&l,unknown,sizeof(unknown)-1);assert(lexer_next(&l).type==TOKEN_ERROR);
 return 0;
}
