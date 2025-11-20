#include "colaborador.h"
#include <ctime>

//Verificar ano bissexto
bool bissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

//Verificar dias do mês
int diasNoMes(int mes, int ano) {
    static int diasMes[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (mes == 2) return bissexto(ano) ? 29 : 28;
    return diasMes[mes-1];
}

//Validar data
bool validarData(int dia, int mes, int ano) {
    if (ano < 1900 || mes < 1 || mes > 12) return false;
    return dia >= 1 && dia <= diasNoMes(mes, ano);
}

//verificar fim de semana
bool fimDeSemana(int dia, int mes, int ano) {
    std::tm t = {};
    t.tm_year = ano - 1900;
    t.tm_mon = mes - 1;
    t.tm_mday = dia;
    std::mktime(&t);
    int w = t.tm_wday; // 0 = Sunday
    return (w == 0 || w == 6);
}
