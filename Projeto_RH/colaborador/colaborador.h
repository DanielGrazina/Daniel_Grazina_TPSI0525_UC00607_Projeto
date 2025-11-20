#ifndef COLABORADOR_H
#define COLABORADOR_H

#include <string>
#include <map>
#include <vector>

//Estrutura da formação/curso
struct Formacao {
    std::string nome_curso;
    std::string data_conclusao; // YYYY-MM-DD
};

//Estrutura de notas
struct Nota {
    std::string texto;
    std::string data; // YYYY-MM-DD
};

//Estrutura dos colaboradores
struct Colaborador {
    int id;
    std::string nome;
    std::string departamento;
    /* 
        Estrutura da data: "YYYY-MM-DD"
        'F' (férias) ou 'X' (falta) 
    */
    std::map<std::string,char> marcacoes;
    std::vector<Formacao> formacoes;
    std::vector<Nota> notas;
};

bool bissexto(int ano);
int diasNoMes(int mes, int ano);
bool validarData(int dia, int mes, int ano);
bool fimDeSemana(int dia, int mes, int ano);

#endif
