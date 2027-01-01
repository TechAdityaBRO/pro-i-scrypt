#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char *read_file(const char *path,size_t *length){
 FILE *f=fopen(path,"rb");if(!f){fprintf(stderr,"proisc: cannot open '%s'\n",path);return NULL;}
 if(fseek(f,0,SEEK_END)!=0){fclose(f);fprintf(stderr,"proisc: cannot seek '%s'\n",path);return NULL;}
 long size=ftell(f);if(size<0||fseek(f,0,SEEK_SET)!=0){fclose(f);fprintf(stderr,"proisc: cannot determine size of '%s'\n",path);return NULL;}
 char *buffer=(char*)malloc((size_t)size+1);if(!buffer){fclose(f);fprintf(stderr,"proisc: out of memory\n");return NULL;}
 size_t count=fread(buffer,1,(size_t)size,f);if(ferror(f)){free(buffer);fclose(f);fprintf(stderr,"proisc: failed to read '%s'\n",path);return NULL;}
 fclose(f);buffer[count]='\0';*length=count;return buffer;
}
int main(int argc,char **argv){
 if(argc!=3||strcmp(argv[1],"--tokens")!=0){fprintf(stderr,"Usage: proisc --tokens <source-file>\n");return 2;}
 size_t length=0;char *source=read_file(argv[2],&length);if(!source)return 1;
 Lexer lexer;lexer_init(&lexer,source,length);
 for(;;){
  Token token=lexer_next(&lexer);
  if(token.type==TOKEN_ERROR){fprintf(stderr,"%s:%u:%u: %s\n",argv[2],token.line,token.column,lexer.error);free(source);return 1;}
  printf("%-16s %u:%u",token_type_name(token.type),token.line,token.column);
  if(token.type!=TOKEN_EOF){printf("  ");fwrite(source+token.start,1,token.length,stdout);}
  putchar('\n');if(token.type==TOKEN_EOF)break;
 }
 free(source);return 0;
}
