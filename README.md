# CHAMA Gestão

Sistema acadêmico de gerenciamento administrativo de agendamentos e atendimentos hospitalares em linguagem **C (C11)**, desenvolvido para atender necessidades administrativas propostas para o **Hospital Chama** (Arapiraca/AL), sem uso de frameworks ou bibliotecas externas.

- **Segmento / Estabelecimento escolhido:** Hospital — Hospital Chama (Arapiraca/AL)
- **Linguagem:** C (padrão C11, bibliotecas padrão apenas)

---

## 1. Compilação e Execução

### Pré-requisitos
- Compilador C compatível com C11 (`gcc`).
- `make` ou `mingw32-make` (opcional; também é possível compilar diretamente com `gcc`).

### Compilando com Make
```bash
# Linux / macOS / MSYS2
make
./chama_gestao

# Windows (MinGW / WinLibs)
mingw32-make
.\chama_gestao.exe
```

### Compilando diretamente com GCC
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/*.c -o chama_gestao
./chama_gestao
```

Os arquivos binários de persistência são criados automaticamente no diretório `dados/` na primeira gravação, sem depender de arquivos prévios.

---

## 2. Engenharia de Requisitos (Valente, 2020 — Cap. 3)

Com base no Capítulo 3 de *Engenharia de Software Moderna* (Valente, 2020), a definição de requisitos estabelece a ponte entre o problema administrativo hospitalar e a solução em software.

### 2.1 Requisitos Funcionais (RF)
- **RF01 — Gerenciar Pacientes:** Permitir cadastrar, listar ativos, consultar (por ID, CPF ou nome), editar e inativar logicamente pacientes, validando CPF (11 dígitos e dígitos verificadores) e impedindo CPFs duplicados.
- **RF02 — Gerenciar Médicos e Especialidades:** Permitir cadastrar, listar ativos, consultar (por ID, nome ou especialidade), editar e inativar logicamente médicos, impedindo CRMs duplicados.
- **RF03 — Gerenciar Procedimentos e Exames:** Permitir cadastrar, listar ativos, consultar (por ID ou nome), editar e inativar logicamente procedimentos classificados como `Consulta` ou `Exame`, com duração estimada.
- **RF04 — Agendar Consultas e Exames:** Permitir criar agendamentos vinculando paciente, médico e procedimento ativos, em data/horário futuros dentro da grade de atendimento (`07:00` às `17:30`, intervalos de 30 minutos).
- **RF05 — Verificar Disponibilidade e Conflitos:** Impedir dois agendamentos não cancelados para o mesmo médico na mesma data e horário, e exibir grade diária de horários livres/ocupados por médico.
- **RF06 — Reagendar, Cancelar e Atualizar Status:** Permitir reagendar, cancelar ou atualizar status (`Realizado`, `Faltou`) exclusivamente para agendamentos em estado `Agendado`, bloqueando alterações em registros cancelados ou finalizados.
- **RF07 — Consultar Histórico:** Permitir consultar o histórico completo de agendamentos ou filtrar por paciente, médico ou data, preservando referências mesmo quando um cadastro foi inativado.
- **RF08 — Emitir Relatórios Administrativos:** Gerar relatórios por período, produção por médico, produção por procedimento e indicadores gerais (totais e percentuais de realização, cancelamento e faltas).
- **RF09 — Persistência Local:** Carregar e salvar automaticamente os dados em arquivos binários locais (`dados/*.dat`), mantendo o estado entre reinicializações.

### 2.2 Requisitos Não-Funcionais (RNF)
- **RNF01 — Linguagem e Portabilidade:** Implementado exclusivamente em linguagem C (C11) com bibliotecas padrão (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`, `time.h`), compilável com GCC sem dependências externas.
- **RNF02 — Confiabilidade e Segurança de Entrada:** Leituras textuais feitas com `fgets` e validação centralizada para evitar *buffer overflow*, entradas vazias, datas inválidas e loops em `EOF`.
- **RNF03 — Integridade Referencial:** Adoção de exclusão lógica (`ativo = 0`) nos cadastros para não corromper históricos e relatórios antigos.
- **RNF04 — Usabilidade em Terminal:** Interface CLI organizada com menus hierárquicos, cabeçalhos por módulo, tabelas alinhadas, confirmação antes de exclusões/cancelamentos e uso moderado de cores ANSI.
- **RNF05 — Manutenibilidade e Baixo Acoplamento:** Arquitetura modular separando apresentação, domínio, persistência e utilitários, sem variáveis globais.
- **RNF06 — Desempenho e Capacidade Controlada:** Uso de arrays estáticos de capacidade fixa (`MAX_PACIENTES=200`, `MAX_MEDICOS=50`, `MAX_PROCEDIMENTOS=100`, `MAX_AGENDAMENTOS=500`) com acesso imediato em memória.

### 2.3 Histórias de Usuários (User Stories)
- **HU01 (Recepcionista — Cadastro de Paciente):** *Como recepcionista, quero cadastrar pacientes com validação automática de CPF e bloqueio de duplicidade, para evitar fichas duplicadas e erros de identificação.*
  - **Critérios de aceitação:** CPF com formato inválido ou dígitos verificadores incorretos é rejeitado; CPF já existente impede novo cadastro; campos obrigatórios não podem ficar vazios.
- **HU02 (Atendente — Verificação de Agenda):** *Como atendente de agendamento, quero visualizar a grade horária de um médico em uma data específica, para informar rapidamente ao paciente quais horários estão livres.*
  - **Critérios de aceitação:** Exibição dos 22 horários (`07:00` a `17:30`) marcados como `[ LIVRE ]` ou `[OCUPADO]`, considerando agendamentos não cancelados.
- **HU03 (Atendente — Agendamento sem Conflito):** *Como atendente, quero registrar consultas e exames garantindo que não haja choque de horário nem datas passadas, para manter a agenda médica organizada.*
  - **Critérios de aceitação:** Datas anteriores ao relógio do sistema são bloqueadas; horários já ocupados pelo mesmo médico são rejeitados.
- **HU04 (Atendente — Cancelamento e Reagendamento):** *Como atendente, quero cancelar ou reagendar um atendimento em aberto, para liberar o horário na agenda caso o paciente desista ou precise trocar o dia.*
  - **Critérios de aceitação:** Somente agendamentos com status `Agendado` podem ser alterados; após cancelado, o horário volta a ficar livre.
- **HU05 (Gestor Administrativo — Relatórios):** *Como gestor do hospital, quero consultar relatórios por período, médico, procedimento e indicadores gerais, para acompanhar a demanda e as taxas de comparecimento e cancelamento.*
  - **Critérios de aceitação:** Totais consolidados por status (`Agendado`, `Realizado`, `Cancelado`, `Faltou`) e percentuais calculados corretamente.

### 2.4 Casos de Uso e Diagrama

```mermaid
flowchart LR
    Atendente(["Atendente / Recepcionista"])
    Gestor(["Gestor Administrativo"])

    subgraph CHAMA["CHAMA Gestao (Escopo Administrativo)"]
        UC1["UC01 - Gerenciar Pacientes"]
        UC2["UC02 - Gerenciar Medicos"]
        UC3["UC03 - Gerenciar Procedimentos"]
        UC4["UC04 - Agendar Consulta ou Exame"]
        UC5["UC05 - Verificar Disponibilidade"]
        UC6["UC06 - Reagendar / Cancelar / Atualizar Status"]
        UC7["UC07 - Consultar Historico"]
        UC8["UC08 - Emitir Relatorios e Indicadores"]
    end

    Atendente --> UC1
    Atendente --> UC2
    Atendente --> UC3
    Atendente --> UC4
    Atendente --> UC5
    Atendente --> UC6
    Atendente --> UC7

    Gestor --> UC7
    Gestor --> UC8

    UC4 -.->|"<<include>>"| UC5
```

**Especificação resumida dos casos de uso principais:**
- **UC04 — Agendar Consulta ou Exame:** Ator seleciona paciente ativo, médico ativo e procedimento ativo, informa data/hora futuras e observação opcional. Fluxo alternativo: se houver conflito de horário ou data passada, o sistema exibe erro e solicita nova data/hora.
- **UC06 — Reagendar / Cancelar / Atualizar Status:** Ator seleciona um agendamento existente. Pré-condição: status deve ser `Agendado`. Pós-condição: dados atualizados e gravados em `dados/agendamentos.dat`.
- **UC08 — Emitir Relatórios e Indicadores:** Ator escolhe visão (Período, Médico, Procedimento ou Indicadores Gerais) e o sistema consolida os registros em memória sem alterar dados.

### 2.5 Produto Mínimo Viável (MVP)
O **MVP** do CHAMA Gestão concentra-se exclusivamente no **núcleo administrativo de agendamentos e cadastros**, entregando valor imediato de ponta a ponta:
- **Incluído no MVP:** Cadastros base (pacientes, médicos, procedimentos/exames), agendamento com controle de conflito e grade de disponibilidade, ciclo de status (`Agendado`, `Realizado`, `Cancelado`, `Faltou`), histórico filtrado, relatórios administrativos e persistência binária local.
- **Fora do MVP (escopo não implementado por decisão de projeto):** Prontuário eletrônico, diagnósticos/prescrições médicas, faturamento/convênios ANS, ponto eletrônico de funcionários e integrações externas.

---

## 3. Arquitetura do Projeto

O projeto é dividido em três camadas lógicas com baixo acoplamento e sem variáveis globais:

- **Interface e Fluxo (`src/main.c`):** Menu principal, inicialização da `struct Sistema` e encerramento seguro.
- **Domínio / Regras de Negócio:**
  - `src/pacientes.c/.h`: Cadastro, listagem, consulta (ID, CPF, nome), edição e exclusão lógica.
  - `src/medicos.c/.h`: Cadastro, listagem, consulta (ID, nome, especialidade), edição e exclusão lógica.
  - `src/procedimentos.c/.h`: Cadastro, listagem, consulta, edição e exclusão lógica de consultas e exames.
  - `src/agendamentos.c/.h`: Criação, grade de disponibilidade, detecção de conflitos, reagendamento, cancelamento, atualização de status e histórico.
  - `src/relatorios.c/.h`: Relatórios por período, médico, procedimento e indicadores gerais.
- **Infraestrutura e Persistência:**
  - `src/tipos.h`: Constantes de capacidade, `enum`s e `struct`s compartilhadas.
  - `src/arquivos.c/.h`: Persistência binária (`dados/*.dat`) com validação de integridade e recuperação de IDs sequenciais.
  - `src/utilitarios.c/.h`: Leitura segura via `fgets`, validação de CPF (módulo 11), datas (com anos bissextos), horários (`07:00`–`17:30`, intervalos de 30 min) e formatação de terminal.

---

## 4. Mapeamento das 7 Estruturas Obrigatórias

| Requisito | Arquivo | Função / Local | Descrição do Uso |
| :--- | :--- | :--- | :--- |
| **1. Condicionais (`if/else`, `switch/case`)** | `src/main.c`<br>`src/agendamentos.c` | `main()` (L30)<br>`nome_status_agendamento()` (L12)<br>`verificar_conflito_horario()` (L34-40) | Navegação de menus, conversão de enums para texto e validação de regras de conflito. |
| **2. Repetições (`while`, `do/while`, `for`)** | `src/agendamentos.c`<br>`src/utilitarios.c` | `menu_agendamentos()` (L430-451)<br>`ler_data_hora_futura()` (L118)<br>`verificar_disponibilidade()` (L211-236) | `do/while` nos menus, `while` para validação de entrada até dado válido e `for` para varredura de coleções. |
| **3. Subprogramas (Funções)** | `src/pacientes.c`<br>`src/arquivos.c` | `buscar_paciente_por_id()`, `ler_cpf_valido()`, `carregar_colecao()`, `salvar_colecao()` | Modularização de buscas, validações reutilizáveis e rotinas genéricas de I/O. |
| **4. Matrizes e Listas (Arrays)** | `src/tipos.h`<br>`src/agendamentos.c`<br>`src/relatorios.c` | `Sistema` (L70-87)<br>`grade_horarios[TOTAL_SLOTS_DIA][MAX_HORA]` (`agendamentos.c:208`)<br>`matriz_med[MAX_MEDICOS][4]` (`relatorios.c:73`)<br>`matriz_proc[MAX_PROCEDIMENTOS][4]` (`relatorios.c:110`) | Armazenamento das entidades em arrays de capacidade fixa e consolidação tabular por matrizes bidimensionais. |
| **5. Strings** | `src/utilitarios.c` | `trim_string()`, `contem_substring_ci()`, `normalizar_cpf()`, `formatar_cpf()` | Sanitização, busca *case-insensitive*, normalização e formatação de CPF e datas. |
| **6. Estruturas (`struct`)** | `src/tipos.h` | `Paciente` (L34), `Medico` (L43), `Procedimento` (L51), `Agendamento` (L59), `Sistema` (L70) | Modelagem de todas as entidades administrativas e encapsulamento do estado sem globais. |
| **7. Arquivos (`fopen`, `fread`, `fwrite`, `fclose`)** | `src/arquivos.c` | `carregar_colecao()` (L25-68)<br>`salvar_colecao()` (L73-97) | Persistência binária dos 4 arquivos `.dat` com cabeçalho de contagem e checagem de erros. |

---

## 5. Roteiro de Apresentação (10 a 15 minutos)

### 1) Quais foram as demandas encontradas no estabelecimento para o projeto?
No escopo proposto para o **Hospital Chama** (Arapiraca/AL), as demandas administrativas levantadas como base do projeto concentram-se na organização do fluxo de atendimento ambulatorial e de exames:
- Centralizar o cadastro de pacientes, médicos/especialidades e procedimentos/exames com identificadores únicos e sem duplicidade de CPF ou CRM.
- Controlar agendamentos evitando marcações em datas passadas e choques de horário para o mesmo médico.
- Consultar rapidamente a disponibilidade de horários em um dia específico.
- Registrar alterações de situação do atendimento (reagendamento, cancelamento, realização ou falta) e manter histórico confiável.
- Gerar visão gerencial por período, médico, procedimento e taxas de comparecimento/cancelamento.

### 2) Quais foram os objetivos traçados para o seu projeto?
- Desenvolver um sistema interativo de terminal em **C11 puro**, modular, estável e sem dependências externas.
- Garantir integridade referencial e validação rigorosa de dados (CPF, datas, horários e estados de agendamento).
- Assegurar persistência local confiável entre sessões por meio de arquivos binários.
- Demonstrar na prática todas as estruturas fundamentais exigidas pela disciplina de forma natural e integrada ao domínio.

### 3) Quais os requisitos desenvolvidos para o seu projeto?
Foram implementados todos os 9 Requisitos Funcionais (**RF01** a **RF09**) e os 6 Requisitos Não-Funcionais (**RNF01** a **RNF06**) descritos na Seção 2, cobrindo: CRUD completo com exclusão lógica de pacientes, médicos e procedimentos; agendamento com checagem temporal e de conflito; grade de disponibilidade; ciclo de vida do agendamento; histórico filtrado; 4 relatórios administrativos; e persistência automática em `.dat`.

### 4) O que foi atendido pelo seu projeto?
Todo o escopo administrativo proposto para o MVP foi integralmente atendido e validado em execução. Registros excluídos logicamente permanecem preservados para não quebrar o histórico e os relatórios. Itens clínicos ou financeiros (prontuário eletrônico, diagnósticos, faturamento e convênios) não fazem parte do escopo administrativo definido para esta entrega.

### 5) Quais e onde foram utilizadas as estruturas no código?
Conforme detalhado na tabela da Seção 4:
- **Condicionais (`if/else`, `switch/case`):** menus em `main.c` e módulos, validações de conflito e tradução de enums (`agendamentos.c`, `procedimentos.c`).
- **Repetições (`while`, `do/while`, `for`):** laços de menu (`do/while`), validação de entradas (`while`) e varredura de arrays/matrizes (`for`).
- **Subprogramas:** funções especializadas e reutilizáveis em todos os módulos (`buscar_*`, `ler_*`, `carregar_colecao`, `salvar_colecao`).
- **Matrizes e listas:** vetores de entidades em `Sistema` (`tipos.h`), grade de horários `grade_horarios[TOTAL_SLOTS_DIA][MAX_HORA]` (`agendamentos.c`) e matrizes de consolidação `matriz_med[MAX_MEDICOS][4]` e `matriz_proc[MAX_PROCEDIMENTOS][4]` (`relatorios.c`).
- **Strings:** manipulação, sanitização e validação de nomes, CPF, CRM, datas e horas (`utilitarios.c`).
- **Estruturas (`struct`):** `Paciente`, `Medico`, `Procedimento`, `Agendamento` e `Sistema` (`tipos.h`).
- **Arquivos:** leitura e gravação binária com `fopen`, `fread`, `fwrite` e `fclose` (`arquivos.c`).

---

## 6. Evidências de Testes Realizados

Todos os módulos foram compilados com `gcc -std=c11 -Wall -Wextra -Wpedantic -O2` sem *warnings* e validados via execução automatizada:
- **Cadastros e Validações:** Rejeição de CPF inválido (`11111111111`), bloqueio de CPF duplicado, edição parcial mantendo campos com ENTER e exclusão lógica com confirmação.
- **Agendamentos:** Bloqueio de data passada (`01/01/2020`), bloqueio de conflito de horário para o mesmo médico, verificação de grade de disponibilidade, reagendamento válido, atualização de status para `Realizado`, bloqueio de cancelamento de agendamento finalizado, cancelamento válido liberando o horário para novo encaixe e histórico completo.
- **Relatórios:** Consolidação correta por período, médico, procedimento e indicadores gerais.
- **Persistência e Resiliência:** Inicialização limpa sem arquivos prévios, recarregamento após encerramento, tratamento seguro de arquivo vazio (0 bytes) e detecção de cabeçalho corrompido.

---

## 7. Limitações Conhecidas do Protótipo

- **Capacidade estática:** Limites definidos em `src/tipos.h` (`MAX_PACIENTES=200`, `MAX_MEDICOS=50`, `MAX_PROCEDIMENTOS=100`, `MAX_AGENDAMENTOS=500`), adequados ao escopo acadêmico sem alocação dinâmica.
- **Grade horária fixa:** Os agendamentos operam em slots de 30 minutos entre `07:00` e `17:30`; procedimentos de duração maior não bloqueiam múltiplos slots consecutivos automaticamente.
- **Exclusão lógica:** Registros inativados permanecem nos arquivos binários para manter a integridade referencial do histórico e relatórios.
