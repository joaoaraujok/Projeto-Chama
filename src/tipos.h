#ifndef TIPOS_H
#define TIPOS_H

#define MAX_PACIENTES 200
#define MAX_MEDICOS 50
#define MAX_PROCEDIMENTOS 100
#define MAX_AGENDAMENTOS 500

#define MAX_NOME 80
#define MAX_CPF 12
#define MAX_TELEFONE 20
#define MAX_DATA 11
#define MAX_HORA 6
#define MAX_CRM 20
#define MAX_ESPECIALIDADE 50
#define MAX_OBS 120

#define HORA_INICIO_ATENDIMENTO 7
#define HORA_FIM_ATENDIMENTO 18
#define TOTAL_SLOTS_DIA ((HORA_FIM_ATENDIMENTO - HORA_INICIO_ATENDIMENTO) * 2)

typedef enum {
    PROC_CONSULTA = 1,
    PROC_EXAME = 2
} TipoProcedimento;

typedef enum {
    STATUS_AGENDADO = 1,
    STATUS_REALIZADO = 2,
    STATUS_CANCELADO = 3,
    STATUS_FALTOU = 4
} StatusAgendamento;

typedef struct {
    int id;
    char nome[MAX_NOME];
    char cpf[MAX_CPF];
    char telefone[MAX_TELEFONE];
    char data_nascimento[MAX_DATA];
    int ativo;
} Paciente;

typedef struct {
    int id;
    char nome[MAX_NOME];
    char crm[MAX_CRM];
    char especialidade[MAX_ESPECIALIDADE];
    int ativo;
} Medico;

typedef struct {
    int id;
    char nome[MAX_NOME];
    TipoProcedimento tipo;
    int duracao_min;
    int ativo;
} Procedimento;

typedef struct {
    int id;
    int id_paciente;
    int id_medico;
    int id_procedimento;
    char data[MAX_DATA];
    char hora[MAX_HORA];
    StatusAgendamento status;
    char observacao[MAX_OBS];
} Agendamento;

typedef struct {
    Paciente pacientes[MAX_PACIENTES];
    int total_pacientes;
    int prox_id_paciente;

    Medico medicos[MAX_MEDICOS];
    int total_medicos;
    int prox_id_medico;

    Procedimento procedimentos[MAX_PROCEDIMENTOS];
    int total_procedimentos;
    int prox_id_procedimento;

    Agendamento agendamentos[MAX_AGENDAMENTOS];
    int total_agendamentos;
    int prox_id_agendamento;
} Sistema;

#endif
