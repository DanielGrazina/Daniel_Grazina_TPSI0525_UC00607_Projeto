#ifndef IO_H
#define IO_H

#include "../colaborador/colaborador.h"
#include <vector>
#include <string>

std::string cifra(const std::string& texto, int chave = 3);
std::string decifra(const std::string& texto, int chave = 3);

void guardarDados(const std::vector<Colaborador>& lista);
void carregarDados(std::vector<Colaborador>& lista, int &nextId);

void limparEcrã();
void pausa();

void listarColaboradores(const std::vector<Colaborador>& lista);
void adicionarColaborador(std::vector<Colaborador>& lista, int &nextId);
void editarColaborador(std::vector<Colaborador>& lista);
void removerColaborador(std::vector<Colaborador>& lista);
int escolherColaborador(const std::vector<Colaborador>& lista);

void marcarDia(std::vector<Colaborador>& lista, char tipo);
void verCalendario(const std::vector<Colaborador>& lista);

void relatorioMensal(const std::vector<Colaborador>& lista, int mes, int ano);
void buscarColaborador(const std::vector<Colaborador>& lista);
void estatisticasDepartamento(const std::vector<Colaborador>& lista);
void dashboardResumido(const std::vector<Colaborador>& lista, int ano);

void gerirFormacoes(Colaborador &c);
void gerirNotas(Colaborador &c);

void exportarCSVColaborador(const Colaborador &c, const std::string &filename);
void exportarCSVDepartamento(const std::vector<Colaborador>& lista, const std::string &dept, const std::string &filename);

#endif
