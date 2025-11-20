#include "io/io.h"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
//Permitir caracters especiais na consola    
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // Habilitar ANSI (se necessário)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode)) SetConsoleMode(hOut, mode | 0x0004);
#endif

    //carregar dados
    std::vector<Colaborador> lista;
    int nextId = 1;
    carregarDados(lista, nextId);

    //variavel de opção do menu
    int opc;
    do {
        limparEcrã();
        std::cout << "=============================\n";
        std::cout << "       RH AVANÇADO\n";
        std::cout << "=============================\n";
        std::cout << "1. Listar colaboradores\n";
        std::cout << "2. Adicionar colaborador\n";
        std::cout << "3. Editar colaborador\n";
        std::cout << "4. Remover colaborador\n";
        std::cout << "5. Marcar férias\n";
        std::cout << "6. Marcar falta\n";
        std::cout << "7. Visualizar calendário do colaborador\n";
        std::cout << "8. Buscar colaborador por ID ou nome\n";
        std::cout << "9. Gerir formações/cursos de um colaborador\n";
        std::cout << "10. Gerir notas/observações de um colaborador\n";
        std::cout << "11. Relatórios mensais\n";
        std::cout << "12. Estatísticas por departamento\n";
        std::cout << "13. Dashboard resumido\n";
        std::cout << "14. Exportar CSV colaborador\n";
        std::cout << "15. Exportar CSV departamento\n";
        std::cout << "0. Sair\n";
        std::cout << "Escolha: ";
        std::cin >> opc; std::cin.ignore();

        switch (opc) {
            case 1: listarColaboradores(lista); pausa(); break;
            case 2: adicionarColaborador(lista, nextId); pausa(); break;
            case 3: editarColaborador(lista); pausa(); break;
            case 4: removerColaborador(lista); pausa(); break;
            case 5: marcarDia(lista, 'F'); pausa(); break;
            case 6: marcarDia(lista, 'X'); pausa(); break;
            case 7: verCalendario(lista); pausa(); break;
            case 8: buscarColaborador(lista); pausa(); break;
            case 9: {
                int idx = escolherColaborador(lista);
                if (idx >= 0) gerirFormacoes(lista[idx]);
                break;
            }
            case 10: {
                int idx = escolherColaborador(lista);
                if (idx >= 0) gerirNotas(lista[idx]);
                break;
            }
            case 11: {
                int mes, ano;
                std::cout << "Mês: "; std::cin >> mes;
                std::cout << "Ano: "; std::cin >> ano; std::cin.ignore();
                relatorioMensal(lista, mes, ano);
                pausa();
                break;
            }
            case 12: estatisticasDepartamento(lista); pausa(); break;
            case 13: {
                int ano; std::cout << "Ano: "; std::cin >> ano; std::cin.ignore();
                dashboardResumido(lista, ano); pausa();
                break;
            }
            case 14: {
                int idx = escolherColaborador(lista);
                if (idx >= 0) {
                    std::cout << "Ficheiro (ex: out.csv): ";
                    std::string f; std::getline(std::cin, f);
                    exportarCSVColaborador(lista[idx], f);
                }
                pausa();
                break;
            }
            case 15: {
                std::cout << "Departamento: ";
                std::string dept; std::getline(std::cin, dept);
                std::cout << "Ficheiro (ex: dept.csv): ";
                std::string f; std::getline(std::cin, f);
                exportarCSVDepartamento(lista, dept, f);
                pausa();
                break;
            }
            case 0:
                guardarDados(lista);
                std::cout << "Dados guardados. Adeus!\n";
                break;
            default:
                std::cout << "Opção inválida.\n"; pausa();
        }

    } while (opc != 0);

    return 0;
}
