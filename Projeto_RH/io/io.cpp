#include "io.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

// Cifra simples (Cifra de César)
std::string cifra(const std::string &texto, int chave)
{
    std::string r;
    for (unsigned char c : texto)
    {
        if (c >= 'A' && c <= 'Z')
            r += char('A' + (c - 'A' + chave) % 26);
        else if (c >= 'a' && c <= 'z')
            r += char('a' + (c - 'a' + chave) % 26);
        else if (c >= '0' && c <= '9')
            r += char('0' + (c - '0' + chave) % 10);
        else
            r += c; // mantém acentos e pontuação
    }
    return r;
}

std::string decifra(const std::string &texto, int chave)
{
    return cifra(texto, 26 - (chave % 26)); // funciona para letras; números também com 10
}

// Utilitários
void limparEcrã()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausa()
{
    std::cout << "\nPrima ENTER para continuar...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Dados
void guardarDados(const std::vector<Colaborador> &lista)
{
    std::ofstream f("dados/dados.txt", std::ios::trunc);
    if (!f.is_open())
    {
        std::cerr << "Erro a abrir ficheiro para gravação.\n";
        return;
    }
    for (auto &c : lista)
    {
        //Encriptar dados
        f << c.id << ";"
          << cifra(c.nome) << ";"
          << cifra(c.departamento) << ";";

        // marcações
        for (auto &m : c.marcacoes)
        {
            f << m.first << ":" << m.second << ",";
        }
        f << "|";

        // formações
        for (auto &fm : c.formacoes)
        {
            // escapar ':' e ',' não é implementado (assumimos que não aparecem)
            f << fm.nome_curso << "::" << fm.data_conclusao << ",";
        }
        f << "|";

        // notas
        for (auto &nt : c.notas)
        {
            f << nt.texto << "::" << nt.data << ",";
        }
        f << "\n";
    }
}

void carregarDados(std::vector<Colaborador> &lista, int &nextId)
{
    std::ifstream f("dados/dados.txt");
    if (!f.is_open())
    {
        nextId = 1;
        return;
    }
    std::string linha;
    int maxId = 0;
    while (std::getline(f, linha))
    {
        if (linha.empty()) //ignorar caso vazia
            continue;
        
        std::stringstream ss(linha);
        Colaborador c;
        std::string campo;

        // id
        if (!std::getline(ss, campo, ';'))
            continue;
        c.id = std::stoi(campo);
        if (c.id > maxId)
            maxId = c.id;

        // nome cifrado
        if (!std::getline(ss, campo, ';'))
            continue;
        c.nome = decifra(campo);

        // departamento cifrado
        if (!std::getline(ss, campo, ';'))
            continue;
        c.departamento = decifra(campo);

        // marcacoes up to '|'
        if (!std::getline(ss, campo, '|'))
            continue;
        if (!campo.empty())
        {
            std::stringstream sm(campo);
            std::string item;
            while (std::getline(sm, item, ','))
            {
                if (item.size() < 3)//ignorar caso vazio
                    continue;
                auto pos = item.find(':');
                if (pos == std::string::npos)
                    continue;
                std::string data = item.substr(0, pos);
                char tipo = item[pos + 1];
                c.marcacoes[data] = tipo;
            }
        }

        // formacoes up to '|'
        if (!std::getline(ss, campo, '|'))
            continue;
        if (!campo.empty())
        {
            std::stringstream sf(campo);
            std::string item;
            while (std::getline(sf, item, ','))
            {
                if (item.empty())//ignorar caso vazio
                    continue;
                auto pos = item.find("::");
                if (pos == std::string::npos)
                    continue;
                Formacao fm{item.substr(0, pos), item.substr(pos + 2)};
                c.formacoes.push_back(fm);
            }
        }

        // notas
        if (!std::getline(ss, campo))
            campo = "";
        if (!campo.empty())
        {
            std::stringstream sn(campo);
            std::string item;
            while (std::getline(sn, item, ','))
            {
                if (item.empty())//ignorar caso vazio
                    continue;
                auto pos = item.find("::");
                if (pos == std::string::npos)
                    continue;
                Nota nt{item.substr(0, pos), item.substr(pos + 2)};
                c.notas.push_back(nt);
            }
        }

        lista.push_back(c);
    }
    nextId = maxId + 1;
}

// Interações
void listarColaboradores(const std::vector<Colaborador> &lista)
{
    std::cout << "\n--- Lista de Colaboradores ---\n";
    for (auto &c : lista)
    {
        std::cout << "ID: " << c.id
                  << " | Nome: " << c.nome
                  << " | Departamento: " << c.departamento << "\n";
    }
}

//Função utilitária
int escolherColaborador(const std::vector<Colaborador> &lista)
{
    if (lista.empty())
    {
        std::cout << "Sem colaboradores.\n";
        return -1;
    }
    listarColaboradores(lista);
    std::cout << "Escolha ID: ";
    int id;
    std::cin >> id;
    std::cin.ignore();
    for (size_t i = 0; i < lista.size(); ++i)
        if (lista[i].id == id)
            return (int)i;
    std::cout << "ID não encontrado.\n";
    return -1;
}

void adicionarColaborador(std::vector<Colaborador> &lista, int &nextId)
{
    Colaborador c;
    c.id = nextId++;
    std::cout << "Nome: ";
    std::getline(std::cin, c.nome);
    std::cout << "Departamento: ";
    std::getline(std::cin, c.departamento);

    // evitar duplicados simples
    for (auto &ex : lista)
    {
        if (ex.nome == c.nome)
        {
            std::cout << "Já existe colaborador com esse nome. Confirmar adição? (s/n): ";
            char ch;
            std::cin >> ch;
            std::cin.ignore();
            if (ch != 's' && ch != 'S')
            {
                std::cout << "Adição cancelada.\n";
                return;
            }
            break;
        }
    }
    lista.push_back(c);
    std::cout << "Colaborador adicionado com ID " << c.id << ".\n";
}

void editarColaborador(std::vector<Colaborador> &lista)
{
    int idx = escolherColaborador(lista);
    if (idx < 0)
        return;
    Colaborador &c = lista[idx];
    std::cout << "Nome atual: " << c.nome << " | novo nome (enter p/ manter): ";
    std::string s;
    std::getline(std::cin, s);
    if (!s.empty())
        c.nome = s;
    std::cout << "Departamento atual: " << c.departamento << " | novo dept (enter p/ manter): ";
    std::getline(std::cin, s);
    if (!s.empty())
        c.departamento = s;
    std::cout << "Editado.\n";
}

void removerColaborador(std::vector<Colaborador> &lista)
{
    int idx = escolherColaborador(lista);
    if (idx < 0)
        return;
    std::cout << "Confirmar remoção de " << lista[idx].nome << " (s/n): ";
    char ch;
    std::cin >> ch;
    std::cin.ignore();
    if (ch == 's' || ch == 'S')
    {
        lista.erase(lista.begin() + idx);
        std::cout << "Removido.\n";
    }
    else
        std::cout << "Cancelado.\n";
}

// Marcação
void marcarDia(std::vector<Colaborador> &lista, char tipo)
{
    int idx = escolherColaborador(lista);
    if (idx < 0)
        return;
    int d, m, a;
    std::cout << "Data (dia mes ano): ";
    std::cin >> d >> m >> a;
    std::cin.ignore();
    if (!validarData(d, m, a))
    {
        std::cout << "Data inválida.\n";
        return;
    }
    if (fimDeSemana(d, m, a))
    {
        std::cout << "Não se podem marcar fins de semana.\n";
        return;
    }
    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << a << "-" << std::setw(2) << m << "-" << std::setw(2) << d;
    std::string data = oss.str();

    // aviso de conflito: verificar se outro do mesmo departamento já tem F nesse dia (apenas para férias)
    if (tipo == 'F')
    {
        Colaborador &c = lista[idx];
        for (auto &out : lista)
        {
            if (out.id == c.id)
                continue;
            if (out.departamento == c.departamento)
            {
                auto it = out.marcacoes.find(data);
                if (it != out.marcacoes.end() && it->second == 'F')
                {
                    std::cout << "Aviso: " << out.nome << " do departamento " << out.departamento
                              << " já tem férias nesse dia (" << data << ").\n";
                    std::cout << "Deseja prosseguir e marcar na mesma? (s/n): ";
                    char ch;
                    std::cin >> ch;
                    std::cin.ignore();
                    if (ch != 's' && ch != 'S')
                        return;
                    break;
                }
            }
        }
    }

    if (lista[idx].marcacoes.count(data) && lista[idx].marcacoes[data] == tipo)
    {
        lista[idx].marcacoes.erase(data);
        std::cout << "Marcação removida.\n";
    }
    else
    {
        lista[idx].marcacoes[data] = tipo;
        std::cout << "Dia marcado.\n";
    }
}

// Calendário melhorado
void verCalendario(const std::vector<Colaborador> &lista)
{
    int idx = escolherColaborador(lista);
    if (idx < 0)
        return;
    int mes, ano;
    std::cout << "Mês (1-12): ";
    std::cin >> mes;
    std::cout << "Ano: ";
    std::cin >> ano;
    std::cin.ignore();

    const Colaborador &c = lista[idx];

    std::tm t = {};
    t.tm_year = ano - 1900;
    t.tm_mon = mes - 1;
    t.tm_mday = 1;
    std::mktime(&t);
    int primeiro = t.tm_wday; // 0 dom

    int dias = diasNoMes(mes, ano);

    limparEcrã();
    std::cout << "Calendário — " << c.nome << " (" << mes << "/" << ano << ")\n";
    std::cout << "Dom  Seg  Ter  Qua  Qui  Sex  Sáb\n";

    // Tamanho da célula
    for (int i = 0; i < primeiro; ++i)
        std::cout << "     ";

    for (int d = 1; d <= dias; ++d)
    {

        std::ostringstream key;
        key << std::setw(4) << std::setfill('0') << ano
            << "-" << std::setw(2) << mes
            << "-" << std::setw(2) << d;

        char marc = ' ';
        auto it = c.marcacoes.find(key.str());
        if (it != c.marcacoes.end())
            marc = it->second;

        bool fs = fimDeSemana(d, mes, ano);

        // Criar célula consistente
        std::ostringstream cel;
        cel << std::setw(2) << d;

        if (fs)
            cel << ".";
        else if (marc != ' ')
            cel << marc;
        else
            cel << " ";

        cel << "  ";

        std::cout << cel.str();

        if ((primeiro + d - 1) % 7 == 6)
            std::cout << "\n";
    }
    std::cout << "\n";
}

// Relatórios e funcionalidades avançadas
void relatorioMensal(const std::vector<Colaborador> &lista, int mes, int ano)
{
    std::cout << "\nRelatório para " << mes << "/" << ano << "\n";
    for (auto &c : lista)
    {
        int fer = 0, falt = 0;
        for (auto &m : c.marcacoes)
        {
            if (m.first.size() >= 7)
            {
                int my = std::stoi(m.first.substr(0, 4));
                int mm = std::stoi(m.first.substr(5, 2));
                if (mm == mes && my == ano)
                {
                    if (m.second == 'F')
                        fer++;
                    if (m.second == 'X')
                        falt++;
                }
            }
        }
        std::cout << "ID:" << c.id << " | " << c.nome << " | Férias: " << fer << " | Faltas: " << falt << "\n";
    }
}

void buscarColaborador(const std::vector<Colaborador> &lista)
{
    std::cout << "Pesquisar por nome ou ID: ";
    std::string termo;
    std::getline(std::cin, termo);
    bool achou = false;
    for (auto &c : lista)
    {
        std::ostringstream sid;
        sid << c.id;
        if (c.nome.find(termo) != std::string::npos || sid.str() == termo)
        {
            achou = true;
            std::cout << "ID: " << c.id << " | Nome: " << c.nome << " | Departamento: " << c.departamento << "\n";
            // Mostra calendário do mês atual
            time_t now = time(nullptr);
            tm *lt = localtime(&now);
            int mes = lt->tm_mon + 1;
            int ano = lt->tm_year + 1900;
            // Reusar verCalendario-like summary:
            int fer = 0, falt = 0;
            for (auto &m : c.marcacoes)
            {
                int my = std::stoi(m.first.substr(0, 4));
                int mm = std::stoi(m.first.substr(5, 2));
                if (mm == mes && my == ano)
                {
                    if (m.second == 'F')
                        fer++;
                    if (m.second == 'X')
                        falt++;
                }
            }
            std::cout << "Mês atual: " << mes << "/" << ano << " | Férias: " << fer << " | Faltas: " << falt << "\n";
            std::cout << "Formações: " << c.formacoes.size() << " | Notas: " << c.notas.size() << "\n";
        }
    }
    if (!achou)
        std::cout << "Nada encontrado.\n";
}

void estatisticasDepartamento(const std::vector<Colaborador> &lista)
{
    std::map<std::string, std::pair<int, int>> stats; // dept -> (fer,falt)
    for (auto &c : lista)
    {
        for (auto &m : c.marcacoes)
        {
            if (m.second == 'F')
                stats[c.departamento].first++;
            if (m.second == 'X')
                stats[c.departamento].second++;
        }
    }
    std::string topDept;
    int topTotal = -1;
    for (auto &kv : stats)
    {
        int total = kv.second.first + kv.second.second;
        std::cout << "Departamento: " << kv.first << " | Férias: " << kv.second.first << " | Faltas: " << kv.second.second << "\n";
        if (total > topTotal)
        {
            topTotal = total;
            topDept = kv.first;
        }
    }
    if (topTotal >= 0)
        std::cout << "Departamento com mais ausências: " << topDept << " (" << topTotal << ")\n";
    else
        std::cout << "Sem dados.\n";
}

void dashboardResumido(const std::vector<Colaborador> &lista, int ano)
{
    std::cout << "Nome\tFérias\tFaltas\tDias restantes\n"; // supondo 22
    int totalFer = 0;
    for (auto &c : lista)
    {
        int fer = 0, falt = 0;
        for (auto &m : c.marcacoes)
        {
            int my = std::stoi(m.first.substr(0, 4));
            if (my == ano)
            {
                if (m.second == 'F')
                    fer++;
                if (m.second == 'X')
                    falt++;
            }
        }
        totalFer += fer;
        int restantes = 22 - fer;
        if (restantes < 0)
            restantes = 0;
        std::cout << c.nome << "\t" << fer << "\t" << falt << "\t" << restantes << "\n";
    }
    std::cout << "Total de férias no ano " << ano << ": " << totalFer << "\n";
}

// Formação / Notas
void listarFormacoes(const Colaborador &c)
{
    std::cout << "--- Formações de " << c.nome << " ---\n";
    for (size_t i = 0; i < c.formacoes.size(); ++i)
        std::cout << i + 1 << ". " << c.formacoes[i].nome_curso << " | " << c.formacoes[i].data_conclusao << "\n";
}

void listarNotas(const Colaborador &c)
{
    std::cout << "--- Notas de " << c.nome << " ---\n";
    for (size_t i = 0; i < c.notas.size(); ++i)
        std::cout << i + 1 << ". " << c.notas[i].texto << " | " << c.notas[i].data << "\n";
}

void gerirFormacoes(Colaborador &c)
{
    int op;
    do
    {
        limparEcrã();
        std::cout << "--- FORMAÇÕES / CURSOS DE " << c.nome << " ---\n";
        std::cout << "1. Listar\n2. Adicionar\n3. Editar\n4. Remover\n0. Voltar\nEscolha: ";
        std::cin >> op;
        std::cin.ignore();
        if (op == 1)
        {
            listarFormacoes(c);
            pausa();
        }
        else if (op == 2)
        {
            Formacao fm;
            std::cout << "Nome do curso: ";
            std::getline(std::cin, fm.nome_curso);
            std::cout << "Data (YYYY-MM-DD): ";
            std::getline(std::cin, fm.data_conclusao);
            c.formacoes.push_back(fm);
            std::cout << "Adicionada.\n";
            pausa();
        }
        else if (op == 3)
        {
            listarFormacoes(c);
            std::cout << "Índice a editar: ";
            int idx;
            std::cin >> idx;
            std::cin.ignore();
            if (idx >= 1 && idx <= (int)c.formacoes.size())
            {
                std::cout << "Novo nome (enter p/ manter): ";
                std::string s;
                std::getline(std::cin, s);
                if (!s.empty())
                    c.formacoes[idx - 1].nome_curso = s;
                std::cout << "Nova data (enter p/ manter): ";
                std::getline(std::cin, s);
                if (!s.empty())
                    c.formacoes[idx - 1].data_conclusao = s;
                std::cout << "Editado.\n";
            }
            else
                std::cout << "Índice inválido.\n";
            pausa();
        }
        else if (op == 4)
        {
            listarFormacoes(c);
            std::cout << "Índice a remover: ";
            int idx;
            std::cin >> idx;
            std::cin.ignore();
            if (idx >= 1 && idx <= (int)c.formacoes.size())
            {
                c.formacoes.erase(c.formacoes.begin() + idx - 1);
                std::cout << "Removido.\n";
            }
            else
                std::cout << "Índice inválido.\n";
            pausa();
        }
    } while (op != 0);
}

void gerirNotas(Colaborador &c)
{
    int op;
    do
    {
        limparEcrã();
        std::cout << "--- NOTAS / OBSERVAÇÕES DE " << c.nome << " ---\n";
        std::cout << "1. Listar\n2. Adicionar\n3. Editar\n4. Remover\n0. Voltar\nEscolha: ";
        std::cin >> op;
        std::cin.ignore();
        if (op == 1)
        {
            listarNotas(c);
            pausa();
        }
        else if (op == 2)
        {
            Nota nt;
            std::cout << "Texto da nota: ";
            std::getline(std::cin, nt.texto);
            std::cout << "Data (YYYY-MM-DD): ";
            std::getline(std::cin, nt.data);
            c.notas.push_back(nt);
            std::cout << "Adicionada.\n";
            pausa();
        }
        else if (op == 3)
        {
            listarNotas(c);
            std::cout << "Índice a editar: ";
            int idx;
            std::cin >> idx;
            std::cin.ignore();
            if (idx >= 1 && idx <= (int)c.notas.size())
            {
                std::cout << "Novo texto (enter p/ manter): ";
                std::string s;
                std::getline(std::cin, s);
                if (!s.empty())
                    c.notas[idx - 1].texto = s;
                std::cout << "Nova data (enter p/ manter): ";
                std::getline(std::cin, s);
                if (!s.empty())
                    c.notas[idx - 1].data = s;
                std::cout << "Editado.\n";
            }
            else
                std::cout << "Índice inválido.\n";
            pausa();
        }
        else if (op == 4)
        {
            listarNotas(c);
            std::cout << "Índice a remover: ";
            int idx;
            std::cin >> idx;
            std::cin.ignore();
            if (idx >= 1 && idx <= (int)c.notas.size())
            {
                c.notas.erase(c.notas.begin() + idx - 1);
                std::cout << "Removido.\n";
            }
            else
                std::cout << "Índice inválido.\n";
            pausa();
        }
    } while (op != 0);
}

// Exportação CSV
void exportarCSVColaborador(const Colaborador &c, const std::string &filename)
{
    std::ofstream f("csv/" + filename);
    if (!f.is_open())
    {
        std::cout << "Erro a criar ficheiro.\n";
        return;
    }
    f << "ID,Nome,Departamento,Data,Tipo\n";
    for (auto &m : c.marcacoes)
    {
        f << c.id << "," << c.nome << "," << c.departamento << "," << m.first << "," << m.second << "\n";
    }
    std::cout << "Exportado para " << filename << "\n";
}

void exportarCSVDepartamento(const std::vector<Colaborador> &lista, const std::string &dept, const std::string &filename)
{
    std::ofstream f("csv/" + filename);
    if (!f.is_open())
    {
        std::cout << "Erro a criar ficheiro.\n";
        return;
    }
    f << "ID,Nome,Departamento,Data,Tipo\n";
    for (auto &c : lista)
    {
        if (c.departamento != dept)
            continue;
        for (auto &m : c.marcacoes)
            f << c.id << "," << c.nome << "," << c.departamento << "," << m.first << "," << m.second << "\n";
    }
    std::cout << "Exportado para " << filename << "\n";
}