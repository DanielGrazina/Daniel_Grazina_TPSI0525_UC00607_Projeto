# 📘 README — Sistema RH Avançado (C++ / Consola)

## 🧾 Descrição Geral

Este projeto implementa um **Sistema de Recursos Humanos em C++**, executado por consola, capaz de gerir colaboradores, férias, faltas, formações e notas internas.
É uma versão expandida do mini-sistema inicial, incorporando novas funcionalidades avançadas de análise, relatórios e gestão interna.

O foco do projeto é **organizacional** e **modular**, usando iostream, ficheiros .h e .cpp, persistência de dados e encriptação simples.

---

## 🧩 Funcionalidades Implementadas
🔹 Funcionalidades Base (do mini-sistema original)

    • Adicionar colaborador (evitando duplicados)
    • Listar colaboradores
    • Procurar por ID ou nome
    • Marcar e desmarcar férias/faltas (validando dias)
    • Impedir férias/faltas ao fim de semana
    • Visualizar calendário mensal com:
        • Dias normais
        • Férias (F)
        • Faltas (X)
        • Fins de semana destacados
    • Gravação e leitura de dados em ficheiro
    • Encriptação simples nos nomes ao guardar (desencriptação ao carregar)
    • Suporte a anos bissextos
    • Código modular em .h e .cpp

---

### ✨ Novas Funcionalidades Avançadas
#### ✔ 1. Relatórios Mensais
    Geração de um relatório com:
        • Total de férias por colaborador
        • Total de faltas por colaborador

#### ✔ 2. Busca de Colaborador
    Pesquisa por:
        • Nome
        • ID
    Mostra:
        • Dados básicos
        • Calendário do mês atual

#### ✔ 3. Estatísticas de Departamento
    • Total de férias por departamento
    • Total de faltas por departamento
    • Indicação do departamento com mais ausências

#### ✔ 4. Aviso de Conflito de Férias
    Antes de marcar férias:
        • Verifica se outro colaborador do mesmo departamento já tem férias nesse dia
        • Mostra aviso, mas deixa confirmar a marcação
#### ✔ 5. Dashboard Resumido
    Tabela geral com todos os colaboradores, indicando:
        Nome | Férias | Faltas | Dias restantes (22 - férias)

    Dias anuais disponíveis = 22

#### ✔ 6. Formação / Cursos
    Cada colaborador pode ter uma lista de formações.
    Operações CRUD incluídas:
        • Adicionar formação
        • Editar formação
        • Remover formação
        • Listar formações

#### ✔ 7. Notas Internas / Observações
    Cada colaborador pode ter uma lista de notas internas.
    CRUD completo:
        • Adicionar nota
        • Editar nota
        • Remover nota
        • Listar notas

#### ✔ 8. Exportação de Relatórios
    Exportação para .txt ou .csv de:
        • Calendário completo de um colaborador
        • Calendário de um departamento inteiro

#### ✔ 9. Interface de Consola Melhorada
    • Menus claros e numerados
    • Pausas entre operações
    • Limpeza de ecrã entre menus
    • Cores ANSI (compatível com Windows 10+, Linux)
    • Tratamento de erros e confirmação de ações

---

## 🧩 Estrutura do Programa
    Projeto_RH/ 
    │ 
    ├─ colaborador/ 
    │ ├─ colaborador.cpp 
    │ └─ colaborador.h 
    ├─ io/ 
    │ ├─ io.cpp 
    │ └─ io.h 
    ├─ dados/ 
    │ └─ dados.txt 
    ├─ csv/ 
    │ └─ exemplo.csv
    ├─ main.cpp 
    └─ README.md

---

## 🔐 Cifra Pedagógica (Encriptação)

Para garantir uma simples privacidade dos nomes gravados em ficheiro, é usada uma **Cifra de César**, que consiste em deslocar cada caractere **+3 posições** na tabela ASCII.

**Exemplo:**
```
Texto original:  ANA
Texto cifrado:   DQD
```

No momento de leitura, o programa faz a operação inversa (−3 posições), recuperando o nome original.

💡 **Esta cifra é apenas pedagógica** — serve para demonstrar o conceito de encriptação, não sendo segura para uso real.

---

## 💾 Persistência dos Dados

Os dados são guardados no ficheiro `dados.txt` no formato:

```
(Nome cifrado);YYYY-MM-DD:F,YYYY-MM-DD:X,
```

**Exemplo:**
```
DQR;2025-07-15:F,2025-08-01:X,
```

Ao iniciar o programa, o ficheiro é lido, os nomes são decifrados e as marcações são reconstruídas na memória.

---

## 🖥️ Compilação

### Compilar:
```bash
g++ main.cpp io/io.cpp colaborador/colaborador.cpp -o ProjetoRH.exe -std=c++17
```

### Executar:
```bash
./ProjetoRH
```