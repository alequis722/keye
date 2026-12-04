#ifndef __KEYE_H__
#define __KEYE_H__

#include<string.h>
#include<stdio.h>

typedef enum {
 TokEOT=0,
 TokEOL,
 TokSep,
 TokStr,
 TokNat,
 TokReal,
 TokName,
 TokAssign,
 TokSExpr,
 TokEExpr,
 TokSBlock,
 TokEBlock,
 TokAdd,
 TokInc,
 TokSub,
 TokDec,
 TokMul,
 TokDiv,
 TokMod,
 TokEqu,
 TokNot,
 TokNotEqu,
 TokLess,
 TokLessEqu,
 TokMore,
 TokMoreEqu,
 TokAnd,
 TokOr,
 TokXor,
 TokAdr,
 TokPtr,
 TokIdx,
 TokLet,
 TokIf,
 TokElse,
 TokWhile,
 TokFor,
 TokFn,
 TokReturn,
} TokType;

typedef struct {
 TokType type;
 char* val;
} KeyeTok;

void ttprint(KeyeTok token) {
 switch (token.type) {
  case TokEOT: printf("End of token"); break;
  case TokEOL: printf(";"); break;
  case TokSep: printf(","); break;
  case TokStr: printf("String"); break;
  case TokNat: printf("Natural"); break;
  case TokReal: printf("Real"); break;
  case TokName: printf("Name"); break;
  case TokAssign: printf(":="); break;
  case TokSExpr: printf("("); break;
  case TokEExpr: printf(")"); break;
  case TokSBlock: printf("{"); break;
  case TokEBlock: printf("}"); break;
  case TokLet: printf("Let"); break;
  case TokIf: printf("If"); break;
  case TokElse: printf("Else"); break;
  case TokWhile: printf("While"); break;
  case TokFor: printf("For"); break;
  case TokFn: printf("Fn"); break;
  case TokReturn: printf("Return"); break;
  case TokAdd: printf("+"); break;
  case TokInc: printf("++"); break;
  case TokSub: printf("-"); break;
  case TokDec: printf("--"); break;
  case TokMul: printf("*"); break;
  case TokDiv: printf("/"); break;
  case TokMod: printf("%%"); break;
  case TokEqu: printf("="); break;
  case TokNot: printf("!"); break;
  case TokLess: printf("<"); break;
  case TokMore: printf(">"); break;
  case TokNotEqu: printf("!="); break;
  case TokLessEqu: printf("<="); break;
  case TokMoreEqu: printf(">="); break;
  case TokAnd: printf("&"); break;
  case TokOr: printf("|"); break;
  case TokXor: printf("~");
  case TokAdr: printf("@"); break;
  case TokPtr: printf("^"); break;
  case TokIdx: printf("#"); break;
  default: printf("Unknown: %d",token.type); break;
 }
 printf(" ");
 return;
}

unsigned int tokenlen(const KeyeTok* tokens) {
 for (unsigned int i=0;;i++)
  if (tokens[i].type==TokEOT) return i;
}

char streq(const char* a,const char* b) {
 if (strlen(a)!=strlen(b)) return 0;
 for (int i=0;a[i]!=0;i++)
  if (a[i]!=b[i]) return 0;
 return 1;
}

void rzstrip(char* s) {
 unsigned int i=0;
 char a=0;
 for (unsigned int j=0;s[j]!=0;j++) {
  if (a==0 && s[j]=='0') continue;
  s[i]=s[j];
  i++;
  a=1;
 }
 s[i]=0;
 if (s[0]==0) {
  s[0]='0';
  s[1]=0;
 }
 return;
}

void nrzstrip(char* s) {
 unsigned int i=1;
 char a=0;
 for (unsigned int j=1;s[j]!=0;j++) {
  if (a==0 && s[j]=='0') continue;
  s[i]=s[j];
  i++;
  a=1;
 }
 s[i]=0;
 if (s[1]==0) {
  s[1]='0';
  s[2]=0;
 }
 return;
}

void lzstrip(char* s) {
 const long long len=strlen(s);
 if (s[len]=='.') {
  s[len+1]='0';
  s[len+2]=0;
  return;
 }
 long long i=len;
 for (;i>=0;i--) {
  if (s[i]=='0') s[i]=0;
  else break;
 }
 if (i-1>=0 && s[i-1]=='.') {
  s[i]='0';
  s[i]=0;
 }
 return;
}

void appendz(char* s) {
 if (s[0]=='.') {
  char tmp;
  long long i=0,j=1;
  for (;s[j]!=0;i++,j++) {
   tmp=s[j];
   s[j]=s[i];
  }
  s[j]=tmp;
  s[j+1]=0;
  s[0]='0';
 }
 return;
}

void nappendz(char* s) {
 if (s[1]=='.') {
  char tmp;
  long long i=1,j=2;
  for (;s[j]!=0;i++,j++) {
   tmp=s[j];
   s[j]=s[i];
  }
  s[j]=tmp;
  s[j+1]=0;
  s[1]='0';
 }
 return;
}

typedef struct {
 KeyeTok* tokens;
 KeyeTok cur;
 unsigned int pos;
} Parser;

Parser parser_new(KeyeTok* t) {
 return (Parser){.tokens=t,.cur=t[0],.pos=0};
}

void parser_advance(Parser* p) {
 p->pos++;
 if (p->cur.type!=TokEOT)
  p->cur=p->tokens[p->pos];
 return;
}

void parser_expect(Parser* p,TokType tt,const char* x,int* err) {
 if (p->cur.type!=tt) {
  *err=1;
  printf("Expected '%s'\n",x);
 }
 return;
}

typedef enum {
 NodeAdd,
 NodeSub,
 NodeMul,
 NodeDiv,
} NodeType;

typedef struct {
 NodeType type;

 char* value;

 struct Node* lhs;
 struct Node* rhs;
} Node;

#endif
