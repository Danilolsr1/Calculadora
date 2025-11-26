#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "calculadora.h"

#define MAX 512
#define PI 3.14159265

typedef struct {
    float itens[MAX];
    int topo;
} PilhaFloat;

typedef struct {
    char itens[MAX][100];
    int topo;
} PilhaChar;

void initPilhaFloat(PilhaFloat *p) { p->topo = -1; }
int pilhaFloatVazia(PilhaFloat *p) { return p->topo == -1; }
void pushFloat(PilhaFloat *p, float valor) { 
    if (p->topo < MAX-1) p->itens[++(p->topo)] = valor; 
}
float popFloat(PilhaFloat *p) { 
    return !pilhaFloatVazia(p) ? p->itens[(p->topo)--] : 0; 
}

void initPilhaChar(PilhaChar *p) { p->topo = -1; }
int pilhaCharVazia(PilhaChar *p) { return p->topo == -1; }
void pushChar(PilhaChar *p, char *valor) { 
    if (p->topo < MAX-1) strcpy(p->itens[++(p->topo)], valor); 
}
char* popChar(PilhaChar *p) { 
    return !pilhaCharVazia(p) ? p->itens[(p->topo)--] : NULL; 
}

int ehOperador(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

int ehFuncao(char *token) {
    return strcmp(token, "raiz") == 0 || strcmp(token, "sen") == 0 || 
           strcmp(token, "cos") == 0 || strcmp(token, "tg") == 0 || 
           strcmp(token, "log") == 0;
}

int ehNumero(char *str) {
    if (*str == '-' || *str == '+') str++;
    int ponto = 0, digitos = 0;
    while (*str) {
        if (*str >= '0' && *str <= '9') digitos = 1;
        else if (*str == '.') { if (ponto) return 0; ponto = 1; }
        else return 0;
        str++;
    }
    return digitos;
}

float grausParaRadianos(float graus) {
    return graus * PI / 180.0;
}

float getValorPosFixa(char *StrPosFixa) {
    PilhaFloat pilha;
    initPilhaFloat(&pilha);
    
    char temp[512];
    strcpy(temp, StrPosFixa);
    char *token = strtok(temp, " ");
    
    while (token != NULL) {
        if (ehNumero(token)) {
            pushFloat(&pilha, atof(token));
        }
        else if (ehOperador(token[0]) && strlen(token) == 1) {
            float b = popFloat(&pilha);
            float a = popFloat(&pilha);
            float r;
            
            switch (token[0]) {
                case '+': r = a + b; break;
                case '-': r = a - b; break;
                case '*': r = a * b; break;
                case '/': r = a / b; break;
                case '%': r = fmod(a, b); break;
                case '^': r = pow(a, b); break;
                default: r = 0;
            }
            pushFloat(&pilha, r);
        }
        else if (ehFuncao(token)) {
            float a = popFloat(&pilha);
            float r;
            
            if (strcmp(token, "raiz") == 0) r = sqrt(a);
            else if (strcmp(token, "sen") == 0) r = sin(grausParaRadianos(a));
            else if (strcmp(token, "cos") == 0) r = cos(grausParaRadianos(a));
            else if (strcmp(token, "tg") == 0) r = tan(grausParaRadianos(a));
            else if (strcmp(token, "log") == 0) r = log10(a);
            else r = 0;
            
            pushFloat(&pilha, r);
        }
        token = strtok(NULL, " ");
    }
    
    return popFloat(&pilha);
}

char * getFormaInFixa(char *Str) {
    static char resultado[512];
    PilhaChar pilha;
    initPilhaChar(&pilha);
    
    char temp[512];
    strcpy(temp, Str);
    char *token = strtok(temp, " ");
    
    while (token != NULL) {
        if (ehNumero(token)) {
            pushChar(&pilha, token);
        }
        else if (ehOperador(token[0]) && strlen(token) == 1) {
            char *b = popChar(&pilha);
            char *a = popChar(&pilha);
            if (!a || !b) return NULL;
            
            char expr[512];
            sprintf(expr, "(%s%c%s)", a, token[0], b);
            pushChar(&pilha, expr);
        }
        else if (ehFuncao(token)) {
            char *a = popChar(&pilha);
            if (!a) return NULL;
            
            char expr[512];
            sprintf(expr, "%s(%s)", token, a);
            pushChar(&pilha, expr);
        }
        else {
            return NULL;
        }
        token = strtok(NULL, " ");
    }
    
    char *final = popChar(&pilha);
    if (!final || !pilhaCharVazia(&pilha)) return NULL;
    
    strcpy(resultado, final);
    return resultado;
}