#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<malloc.h>
#include"keye.h"

unsigned char err=0;

KeyeTok* lex(const char* code) {
 const int len=strlen(code);
 unsigned int ti=0;
 unsigned int cap=16;
 KeyeTok* res=malloc(cap*sizeof(KeyeTok));
 char* word=alloca((len+2)*sizeof(char));
 unsigned int wi=0;
 for (int i=0;i<len;i++) {
  if (isalpha(code[i]) || code[i]=='_') {
   for (;i<len && (isalnum(code[i]) || code[i]=='_');i++) {
    word[wi]=code[i];
    wi++;
   }
   word[wi]=0;
   if (streq(word,"let")) {
    res[ti]=(KeyeTok){.type=TokLet,.val=0};
   } else if (streq(word,"if")) {
    res[ti]=(KeyeTok){.type=TokIf,.val=0};
   } else if (streq(word,"else")) {
    res[ti]=(KeyeTok){.type=TokElse,.val=0};
   } else if (streq(word,"while")) {
    res[ti]=(KeyeTok){.type=TokWhile,.val=0};
   } else if (streq(word,"for")) {
    res[ti]=(KeyeTok){.type=TokFor,.val=0};
   } else if (streq(word,"fn")) {
    res[ti]=(KeyeTok){.type=TokFn,.val=0};
   } else if (streq(word,"return")) {
    res[ti]=(KeyeTok){.type=TokReturn,.val=0};
   } else {
    res[ti]=(KeyeTok){.type=TokName,.val=strdup(word)};
   }
   ti++;
   if (ti>=cap) {
    cap*=2;
    res=realloc(res,cap*sizeof(KeyeTok));
   }
   word[0]=0;
   wi=0;
  } else if (isdigit(code[i]) || code[i]=='.') {
   char real=0;
   for (;i<len && (isdigit(code[i]) || code[i]=='.');i++) {
    if (code[i]=='.') {
     if (real) {
      printf("Unexpected '.'");
      err=1;
      break;
     }
     real=1;
    }
    word[wi]=code[i];
    wi++;
   }
   word[wi]=0;
   rzstrip(word);
   if (real) {
    appendz(word);
    lzstrip(word);
    res[ti]=(KeyeTok){.type=TokReal,.val=strdup(word)};
   } else
    res[ti]=(KeyeTok){.type=TokNat,.val=strdup(word)};
   ti++;
   if (ti>=cap) {
    cap*=2;
    res=realloc(res,cap*sizeof(KeyeTok));
   }
   word[0]=0;
   wi=0;
  } else if (code[i]=='"') {
   i++;
   char c=1;
   for (;i<len;i++) {
    if (code[i]=='"') c--;
    if (c==0) break;
    word[wi]=code[i];
    wi++;
   }
   if (c!=0) {
    printf("Error while reading string");
    err=1;
    break;
   }
   word[wi]=0;
   res[ti]=(KeyeTok){.type=TokNat,.val=strdup(word)};
   ti++;
   if (ti>=cap) {
    cap*=2;
    res=realloc(res,cap*sizeof(KeyeTok));
   }
   word[0]=0;
   wi=0;
  }

  if (i<len) {
   if (code[i]==';') {
    res[ti]=(KeyeTok){.type=TokEOL,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='(') {
    res[ti]=(KeyeTok){.type=TokSExpr,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]==')') {
    res[ti]=(KeyeTok){.type=TokEExpr,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='{') {
    res[ti]=(KeyeTok){.type=TokSBlock,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='}') {
    res[ti]=(KeyeTok){.type=TokEBlock,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]==':') {
    i++;
    if (i>=len) {
     printf("Unexpected end of file\n");
     err=1;
     break;
    }
    if (code[i]=='=') {
     res[ti]=(KeyeTok){.type=TokAssign,.val=0};
     ti++;
     if (ti>=cap) {
      cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
     }
    } else {
     printf("Expected '='\n");
     err=1;
     break;
    }
   } else if (code[i]=='+') {
    if (i+1<len && code[i+1]=='+') {
     i++;
     res[ti]=(KeyeTok){.type=TokInc,.val=0};
    }
    else res[ti]=(KeyeTok){.type=TokAdd,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='-') {
    if (i+1<len && code[i+1]=='-') {
     i++;
     res[ti]=(KeyeTok){.type=TokDec,.val=0};
     ti++;
     if (ti>=cap) {
      cap*=2;
      res=realloc(res,cap*sizeof(KeyeTok));
     }
    } else if (i+1<len && (isdigit(code[i+1]) || code[i+1]=='.')) {
     i++;
     word[wi]='-';
     wi++;
     char real=0;
     for (;i<len && (isdigit(code[i]) || code[i]=='.');i++) {
      if (code[i]=='.') {
       if (real) {
        printf("Unexpected '.'");
        err=1;
        break;
       }
       real=1;
      }
      word[wi]=code[i];
      wi++;
     }
     word[wi]=0;
     nrzstrip(word);
     if (real) {
      nappendz(word);
      lzstrip(word);
      res[ti]=(KeyeTok){.type=TokReal,.val=strdup(word)};
     } else
      res[ti]=(KeyeTok){.type=TokNat,.val=strdup(word)};
     ti++;
     if (ti>=cap) {
      cap*=2;
      res=realloc(res,cap*sizeof(KeyeTok));
     }
     word[0]=0;
     wi=0;
     i--;
    } else {
     res[ti]=(KeyeTok){.type=TokSub,.val=0};
     ti++;
     if (ti>=cap) {
      cap*=2;
      res=realloc(res,cap*sizeof(KeyeTok));
     }
    }
   } else if (code[i]=='*') {
    if (i+1<len && code[i+1]=='/') {
     printf("Unexpected '*/'\n");
     err=1;
     break;
    }
    res[ti]=(KeyeTok){.type=TokMul,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='/') {
    if (i+1<len && code[i+1]=='/') {
     for (;i<len && code[i]!='\n';i++);
    } else if (i+1<len && code[i+1]=='*') {
     i++;
     for (int c=0;i<len;i++) {
      if (code[i]=='"') {
       if (c==0) c++;
       else c--;
      }
      if (code[i]=='*')
       if (i+1<len && code[i+1]=='/' && c==0) break;
     }
     i++;
    } else {
     res[ti]=(KeyeTok){.type=TokDiv,.val=0};
     ti++;
     if (ti>=cap) {
      cap*=2;
      res=realloc(res,cap*sizeof(KeyeTok));
     }
    }
   } else if (code[i]=='%') {
    res[ti]=(KeyeTok){.type=TokMod,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='&') {
    res[ti]=(KeyeTok){.type=TokAnd,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='|') {
    res[ti]=(KeyeTok){.type=TokOr,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='~') {
    res[ti]=(KeyeTok){.type=TokXor,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='@') {
    res[ti]=(KeyeTok){.type=TokAdr,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='^') {
    res[ti]=(KeyeTok){.type=TokPtr,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='#') {
    res[ti]=(KeyeTok){.type=TokIdx,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='=') {
    res[ti]=(KeyeTok){.type=TokEqu,.val=0};
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='!') {
    if (i+1<len && code[i+1]=='=') {
     i++;
     res[ti]=(KeyeTok){.type=TokNotEqu,.val=0};
    } else {
     res[ti]=(KeyeTok){.type=TokNot,.val=0};
    }
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='<') {
    if (i+1<len && code[i+1]=='=') {
     i++;
     res[ti]=(KeyeTok){.type=TokLessEqu,.val=0};
    } else {
     res[ti]=(KeyeTok){.type=TokLess,.val=0};
    }
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   } else if (code[i]=='>') {
    if (i+1<len && code[i+1]=='=') {
     i++;
     res[ti]=(KeyeTok){.type=TokMoreEqu,.val=0};
    } else {
     res[ti]=(KeyeTok){.type=TokMore,.val=0};
    }
    ti++;
    if (ti>=cap) {
     cap*=2;
     res=realloc(res,cap*sizeof(KeyeTok));
    }
   }
  }
 }
 res=realloc(res,(ti+1)*sizeof(KeyeTok));
 res[ti]=(KeyeTok){.type=TokEOT,.val=0};
 return res;
}

void parse(Parser *p) {
 while (p->cur.type!=TokEOT) {
  printf("%d (",p->pos);
  ttprint(p->cur);
  if (p->cur.val!=0) printf("'%s'",p->cur.val);
  printf(")\n");
  free(p->cur.val);
  parser_advance(p);
 }
 return;
}

int main() {
 FILE* fin=fopen("main.keye","r");
 if (fin==NULL) return -1;
 fseek(fin,0,2);
 unsigned int fsize=ftell(fin);
 fseek(fin,0,0);
 char buf[fsize+1];
 fread(buf,fsize,sizeof(char),fin);
 buf[fsize]=0;
 fclose(fin);
 KeyeTok *tokens=lex(buf);
 if (err) {
  for (unsigned int i=0;tokens[i].type!=TokEOT;i++) {
   free(tokens[i].val);
  }
  free(tokens);
  return err;
 }
 err=0;
 Parser p=parser_new(tokens);
 parse(&p);
 free(tokens);
 return err;
}
