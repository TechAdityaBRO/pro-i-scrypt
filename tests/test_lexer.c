#include "lexer.h"
#include <assert.h>
#include <string.h>
static void expect(Lexer *l,TokenType type,const char *text){
 Token t=lexer_next(l);assert(t.type==type);assert(t.length==strlen(text));
 assert(memcmp(l->source+t.start,text,t.length)==0);
}
int main(void){
 const char source[]="// declaration\nlet answer = 42;\nfn greet(name) -> true { return \"hello\"; }";
 Lexer l;lexer_init(&l,source,sizeof(source)-1);
 expect(&l,TOKEN_LET,"let");expect(&l,TOKEN_IDENTIFIER,"answer");expect(&l,TOKEN_EQUAL,"=");
 expect(&l,TOKEN_INTEGER,"42");expect(&l,TOKEN_SEMICOLON,";");expect(&l,TOKEN_FN,"fn");
 expect(&l,TOKEN_IDENTIFIER,"greet");expect(&l,TOKEN_LEFT_PAREN,"(");expect(&l,TOKEN_IDENTIFIER,"name");
 expect(&l,TOKEN_RIGHT_PAREN,")");expect(&l,TOKEN_ARROW,"->");expect(&l,TOKEN_TRUE,"true");
 expect(&l,TOKEN_LEFT_BRACE,"{");expect(&l,TOKEN_RETURN,"return");expect(&l,TOKEN_STRING,"\"hello\"");
 expect(&l,TOKEN_SEMICOLON,";");expect(&l,TOKEN_RIGHT_BRACE,"}");expect(&l,TOKEN_EOF,"");
 const char invalid[]="\"unfinished";lexer_init(&l,invalid,sizeof(invalid)-1);
 assert(lexer_next(&l).type==TOKEN_ERROR);assert(strcmp(l.error,"unterminated string literal")==0);
 const char unknown[]="@";lexer_init(&l,unknown,sizeof(unknown)-1);
 assert(lexer_next(&l).type==TOKEN_ERROR);assert(strcmp(l.error,"unexpected character")==0);
 return 0;
}
