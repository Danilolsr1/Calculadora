#include <stdio.h>
#include <string.h>
#include "calculadora.h"

int main() {
    printf("=== TESTADOR DE EXPRESSOES ===\n");
    

    char expr1[] = "3 4 + 5 *";
    char *infixa1 = getFormaInFixa(expr1);
    float valor1 = getValorPosFixa(expr1);
    printf("1. Posfixa: %s\n", expr1);
    printf("   Infixa: %s\n", infixa1);
    printf("   Valor: %.2f\n\n", valor1);
    

    char expr2[] = "7 2 * 4 +";
    char *infixa2 = getFormaInFixa(expr2);
    float valor2 = getValorPosFixa(expr2);
    printf("2. Posfixa: %s\n", expr2);
    printf("   Infixa: %s\n", infixa2);
    printf("   Valor: %.2f\n\n", valor2);
    

    char expr3[] = "8 5 2 4 + * + ";
    char *infixa3 = getFormaInFixa(expr3);
    float valor3 = getValorPosFixa(expr3);
    printf("3. Posfixa: %s\n", expr3);
    printf("   Infixa: %s\n", infixa3);
    printf("   Valor: %.2f\n\n", valor3);
    

    char expr4[] = "6 2 / 3 + 4 *";
    char *infixa4 = getFormaInFixa(expr4);
    float valor4 = getValorPosFixa(expr4);
    printf("4. Posfixa: %s\n", expr4);
    printf("   Infixa: %s\n", infixa4);
    printf("   Valor: %.2f\n\n", valor4);
    
    char expr5[] = "9 5 2 8 * 4 + * +";
    char *infixa5 = getFormaInFixa(expr5);
    float valor5 = getValorPosFixa(expr5);
    printf("5. Posfixa: %s\n", expr5);
    printf("   Infixa: %s\n", infixa5);
    printf("   Valor: %.2f\n\n", valor5);
    
    char expr6[] = "2 3 + log 5 /";
    char *infixa6 = getFormaInFixa(expr6);
    float valor6 = getValorPosFixa(expr6);
    printf("6. Posfixa: %s\n", expr6);
    printf("   Infixa: %s\n", infixa6);
    printf("   Valor: %.2f\n\n", valor6);
    
    
    char expr7[] = "10 log 3 ^ 2 +";
    char *infixa7 = getFormaInFixa(expr7);
    float valor7 = getValorPosFixa(expr7);
    printf("7. Posfixa: %s\n", expr7);
    printf("   Infixa: %s\n", infixa7);
    printf("   Valor: %.2f\n\n", valor7);
    
    char expr8[] = "45 60 + 30 cos *";
    char *infixa8 = getFormaInFixa(expr8);
    float valor8 = getValorPosFixa(expr8);
    printf("8. Posfixa: %s\n", expr8);
    printf("   Infixa: %s\n", infixa8);
    printf("   Valor: %.2f\n\n", valor8);
    
    char expr9[] = "0.5 45 sen 2 ^ +";
    char *infixa9 = getFormaInFixa(expr9);
    float valor9 = getValorPosFixa(expr9);
    printf("9. Posfixa: %s\n", expr9);
    printf("   Infixa: %s\n", infixa9);
    printf("   Valor: %.2f\n\n", valor9);
    
    return 0;
}
