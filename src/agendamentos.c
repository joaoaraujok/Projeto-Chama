#include "agendamentos.h"
#include "arquivos.h"
#include "medicos.h"
#include "pacientes.h"
#include "procedimentos.h"
#include "utilitarios.h"

#include <stdio.h>
#include <string.h>o) {
    int idx = buscar_medico_por_id(sys, id_medico);
    return (idx >= 0) ? sys->medicos[idx].nome : "[Medico Removido]";
}

static const char *obter_nome_procedimento(const Sistema *sys, int id_proc) {
    int idx = buscar_procedimento_por_id(sys, id_proc);
    return (idx >= 0) ? sys->procedimentos[idx].nome : "[Proc. Removido]";
}

static void imprimir_cabecalho_tabela_agendamentos(void) {
    printf("  %-4s | %-10s | %-5s | %-20s | %-18s | %-18s | %-9s\n",
           "ID", "Data", "Hora", "Paciente", "Medico", "Procedimento", "Status");
    printf("  -----+------------+-------+----------------------+--------------------+--------------------+----------\n");
}

void imprimir_agendamento_linha(const Sistema *sys, const Agendamento *ag) {
    printf("  %-4d | %-10s | %-5s | %-20.20s | %-18.18s | %-18.18s | %-9s\n",
           ag->id,
           ag->data,
           ag->hora,
           obter_nome_paciente(sys, ag->id_paciente),
           obter_nome_medico(sys, ag->id_medico),
           obter_nome_procedimento(sys, ag->id_procedimento),
           nome_status_agendamento(ag->status));
}

static int selecionar_paciente_ativo(const Sistema *sys) {
    listar_pacientes_ativos(sys);
    printf("\n");
    int id = ler_inteiro("ID do paciente (0 para cancelar): ", 0, 999999);
    if (id == 0) return -1;
    int idx = buscar_paciente_por_id(sys, id);
    if (idx < 0 || !sys->pacientes[idx].ativo) {
        exibir_erro("Paciente inexistente ou inativo.");
        return -1;
    }
    return id;
}

static int selecionar_medico_ativo(const Sistema *sys) {
    listar_medicos_ativos(sys);
    printf("\n");
    int id = ler_inteiro("ID do medico (0 para cancelar): ", 0, 999999);
    if (id == 0) return -1;
    int idx = buscar_medico_por_id(sys, id);
    if (idx < 0 || !sys->medicos[idx].ativo) {
        exibir_erro("Medico inexistente ou inativo.");
        return -1;
    }
    return id;
}

static int selecionar_procedimento_ativo(const Sistema *sys) {
    listar_procedimentos_ativos(sys);
    printf("\n");
    int id = ler_inteiro("ID do procedimento (0 para cancelar): ", 0, 999999);
    if (id == 0) return -1;
    int idx = buscar_procedimento_por_id(sys, id);
    if (idx < 0 || !sys->procedimentos[idx].ativo) {
        exibir_erro("Procedimento inexistente ou inativo.");
        return -1;
    }
    return id;
}

static void ler_data_hora_futura(char *data_out, char *hora_out) {
    while (1) {
        ler_texto_obrigatorio("Data do atendimento (DD/MM/AAAA): ", data_out, MAX_DATA);
        if (!validar_data(data_out)) {
            exibir_erro("Data invalida. Use DD/MM/AAAA.");
            continue;
        }
        ler_texto_obrigatorio("Horario (HH:MM, entre 07:00 e 17:30, multiplos de 30 min): ",
                              hora_out, MAX_HORA);
        if (!validar_slot_atendimento(hora_out)) {
            exibir_erro("Horario fora da grade de atendimento (07:00 as 17:30, ex: 08:00 ou 08:30).");
            continue;
        }
        if (data_hora_passada(data_out, hora_out)) {
            exibir_erro("Nao e permitido agendar em data ou horario passado.");
            continue;
        }
        return;
    }
}

static void criar_agendamento(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Agendamentos - Novo Agendamento");

    if (sys->total_agendamentos >= MAX_AGENDAMENTOS) {
        exibir_erro("Capacidade maxima de agendamentos atingida.");
        return;
    }

    int id_paciente = selecionar_paciente_ativo(sys);
    if (id_paciente < 0) return;
    printf("\n");

    int id_medico = selecionar_medico_ativo(sys);
    if (id_medico < 0) return;
    printf("\n");

    int id_procedimento = selecionar_procedimento_ativo(sys);
    if (id_procedimento < 0) return;
    printf("\n");

    char data[MAX_DATA];
    char hora[MAX_HORA];
    while (1) {
        ler_data_hora_futura(data, hora);
        if (verificar_conflito_horario(sys, id_medico, data, hora, -1)) {
            exibir_erro("Conflito: o medico ja possui agendamento neste dia e horario.");
            if (!confirmar_acao("Deseja informar outra data/horario?")) {
                return;
            }
            continue;
        }
        break;
    }

    Agendamento novo;
    memset(&novo, 0, sizeof(Agendamento));
    novo.id = sys->prox_id_agendamento;
    novo.id_paciente = id_paciente;
    novo.id_medico = id_medico;
    novo.id_procedimento = id_procedimento;
    strcpy(novo.data, data);
    strcpy(novo.hora, hora);
    novo.status = STATUS_AGENDADO;
    ler_texto_opcional("Observacao (opcional): ", novo.observacao, MAX_OBS);

    sys->agendamentos[sys->total_agendamentos++] = novo;
    sys->prox_id_agendamento++;

    if (salvar_agendamentos(sys)) {
        printf("\n");
        exibir_sucesso("Agendamento realizado com sucesso.");
        printf("  ID do agendamento: %d\n", novo.id);
    }
}

static void verificar_disponibilidade(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Agendamentos - Disponibilidade de Horarios");

    int id_medico = selecionar_medico_ativo(sys);
    if (id_medico < 0) return;

    char data[MAX_DATA];
    while (1) {
        ler_texto_obrigatorio("Informe a data para consulta (DD/MM/AAAA): ", data, MAX_DATA);
        if (validar_data(data)) break;
        exibir_erro("Data invalida. Use DD/MM/AAAA.");
    }

    char grade_horarios[TOTAL_SLOTS_DIA][MAX_HORA];
    int ocupado[TOTAL_SLOTS_DIA] = {0};

    for (int s = 0; s < TOTAL_SLOTS_DIA; s++) {
        indice_para_slot(s, grade_horarios[s]);
    }

    for (int i = 0; i < sys->total_agendamentos; i++) {
        const Agendamento *ag = &sys->agendamentos[i];
        if (ag->id_medico == id_medico &&
            ag->status != STATUS_CANCELADO &&
            strcmp(ag->data, data) == 0) {
            int idx_slot = slot_para_indice(ag->hora);
            if (idx_slot >= 0 && idx_slot < TOTAL_SLOTS_DIA) {
                ocupado[idx_slot] = 1;
            }
        }
    }

    printf("\nGrade de horarios - %s | Data: %s\n\n",
           obter_nome_medico(sys, id_medico), data);

    for (int s = 0; s < TOTAL_SLOTS_DIA; s++) {
        const char *estado = ocupado[s] ? "[OCUPADO]" : "[ LIVRE ]";
        printf("  %s %s", grade_horarios[s], estado);
        if ((s + 1) % 4 == 0) {
            printf("\n");
        } else {
            printf("   ");
        }
    }
    if (TOTAL_SLOTS_DIA % 4 != 0) printf("\n");
}

static void listar_agendamentos_ativos_para_acao(const Sistema *sys) {
    int qtd = 0;
    imprimir_cabecalho_tabela_agendamentos();
    for (int i = 0; i < sys->total_agendamentos; i++) {
        if (sys->agendamentos[i].status == STATUS_AGENDADO) {
            imprimir_agendamento_linha(sys, &sys->agendamentos[i]);
            qtd++;
        }
    }
    if (qtd == 0) {
        exibir_alerta("Nao ha agendamentos em aberto (status Agendado).");
    }
}

static void reagendar_atendimento(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Agendamentos - Reagendamento");
    listar_agendamentos_ativos_para_acao(sys);
    printf("\n");

    int id = ler_inteiro("ID do agendamento para reagendar (0 para cancelar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_agendamento_por_id(sys, id);
    if (idx < 0) {
        exibir_erro("Agendamento nao encontrado.");
        return;
    }

    Agendamento *ag = &sys->agendamentos[idx];
    if (ag->status != STATUS_AGENDADO) {
        exibir_erro("Operacao invalida: somente agendamentos com status 'Agendado' podem ser reagendados.");
        return;
    }

    char nova_data[MAX_DATA];
    char nova_hora[MAX_HORA];
    while (1) {
        ler_data_hora_futura(nova_data, nova_hora);
        if (verificar_conflito_horario(sys, ag->id_medico, nova_data, nova_hora, ag->id)) {
            exibir_erro("Conflito: o medico ja possui agendamento neste novo horario.");
            if (!confirmar_acao("Deseja tentar outra data/horario?")) {
                return;
            }
            continue;
        }
        break;
    }

    if (confirmar_acao("Confirma o reagendamento?")) {
        strcpy(ag->data, nova_data);
        strcpy(ag->hora, nova_hora);
        if (salvar_agendamentos(sys)) {
            exibir_sucesso("Agendamento reagendado com sucesso.");
        }
    } else {
        exibir_alerta("Reagendamento cancelado.");
    }
}

static void cancelar_agendamento(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Agendamentos - Cancelamento");
    listar_agendamentos_ativos_para_acao(sys);
    printf("\n");

    int id = ler_inteiro("ID do agendamento para cancelar (0 para voltar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_agendamento_por_id(sys, id);
    if (idx < 0) {
        exibir_erro("Agendamento nao encontrado.");
        return;
    }

    Agendamento *ag = &sys->agendamentos[idx];
    if (ag->status != STATUS_AGENDADO) {
        exibir_erro("Operacao invalida: apenas agendamentos 'Agendado' podem ser cancelados.");
        return;
    }

    printf("\n");
    imprimir_cabecalho_tabela_agendamentos();
    imprimir_agendamento_linha(sys, ag);
    printf("\n");

    if (confirmar_acao("Confirma o cancelamento deste agendamento?")) {
        ag->status = STATUS_CANCELADO;
        if (salvar_agendamentos(sys)) {
            exibir_sucesso("Agendamento cancelado.");
        }
    } else {
        exibir_alerta("Operacao abortada.");
    }
}

static void atualizar_status_atendimento(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Agendamentos - Atualizar Status");
    listar_agendamentos_ativos_para_acao(sys);
    printf("\n");

    int id = ler_inteiro("ID do agendamento (0 para voltar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_agendamento_por_id(sys, id);
    if (idx < 0) {
        exibir_erro("Agendamento nao encontrado.");
        return;
    }

    Agendamento *ag = &sys->agendamentos[idx];
    if (ag->status != STATUS_AGENDADO) {
        exibir_erro("Operacao invalida: agendamentos cancelados ou finalizados nao podem ser alterados.");
        return;
    }

    printf("\nNovo status:\n");
    printf("  1. Realizado\n");
    printf("  2. Faltou\n");
    printf("  0. Voltar\n\n");

    int op = ler_inteiro("Opcao: ", 0, 2);
    if (op == 0) return;

    ag->status = (op == 1) ? STATUS_REALIZADO : STATUS_FALTOU;
    if (salvar_agendamentos(sys)) {
        exibir_sucesso("Status do atendimento atualizado.");
    }
}

static void consultar_historico(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Agendamentos - Historico");

    if (sys->total_agendamentos == 0) {
        exibir_alerta("Nenhum agendamento registrado.");
        return;
    }

    printf("  1. Listar todos os agendamentos\n");
    printf("  2. Filtrar por Paciente (ID)\n");
    printf("  3. Filtrar por Medico (ID)\n");
    printf("  4. Filtrar por Data\n");
    printf("  0. Voltar\n\n");

    int op = ler_inteiro("Opcao: ", 0, 4);
    if (op == 0) return;

    int filtro_id = 0;
    char filtro_data[MAX_DATA] = "";

    if (op == 2) {
        filtro_id = ler_inteiro("Informe o ID do paciente: ", 1, 999999);
    } else if (op == 3) {
        filtro_id = ler_inteiro("Informe o ID do medico: ", 1, 999999);
    } else if (op == 4) {
        while (1) {
            ler_texto_obrigatorio("Informe a data (DD/MM/AAAA): ", filtro_data, MAX_DATA);
            if (validar_data(filtro_data)) break;
            exibir_erro("Data invalida.");
        }
    }

    printf("\n");
    imprimir_cabecalho_tabela_agendamentos();
    int encontrados = 0;
    for (int i = 0; i < sys->total_agendamentos; i++) {
        const Agendamento *ag = &sys->agendamentos[i];
        int corresponde = 0;
        if (op == 1) corresponde = 1;
        else if (op == 2 && ag->id_paciente == filtro_id) corresponde = 1;
        else if (op == 3 && ag->id_medico == filtro_id) corresponde = 1;
        else if (op == 4 && strcmp(ag->data, filtro_data) == 0) corresponde = 1;

        if (corresponde) {
            imprimir_agendamento_linha(sys, ag);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        exibir_alerta("Nenhum registro encontrado para o filtro informado.");
    }
}

void menu_agendamentos(Sistema *sys) {
    int op = -1;
    do {
        limpar_tela();
        exibir_cabecalho("Agendamentos e Atendimentos");
        printf("  1. Novo Agendamento\n");
        printf("  2. Verificar Disponibilidade de Horarios\n");
        printf("  3. Reagendar Atendimento\n");
        printf("  4. Cancelar Agendamento\n");
        printf("  5. Atualizar Status do Atendimento\n");
        printf("  6. Consultar Historico\n");
        printf("  0. Voltar ao Menu Principal\n\n");

        op = ler_inteiro("Escolha uma opcao: ", 0, 6);
        switch (op) {
            case 1: criar_agendamento(sys); pausar_tela(); break;
            case 2: verificar_disponibilidade(sys); pausar_tela(); break;
            case 3: reagendar_atendimento(sys); pausar_tela(); break;
            case 4: cancelar_agendamento(sys); pausar_tela(); break;
            case 5: atualizar_status_atendimento(sys); pausar_tela(); break;
            case 6: consultar_historico(sys); pausar_tela(); break;
            case 0: break;
        }
    } while (op != 0);
}


const char *nome_status_agendamento(StatusAgendamento status) {
    switch (status) {
        case STATUS_AGENDADO:  return "Agendado";
        case STATUS_REALIZADO: return "Realizado";
        case STATUS_CANCELADO: return "Cancelado";
        case STATUS_FALTOU:    return "Faltou";
        default:               return "Desconhecido";
    }
}

int buscar_agendamento_por_id(const Sistema *sys, int id) {
    for (int i = 0; i < sys->total_agendamentos; i++) {
        if (sys->agendamentos[i].id == id) {
            return i;
        }
    }
    return -1;
}

int verificar_conflito_horario(const Sistema *sys, int id_medico,
                               const char *data, const char *hora,
                               int ignorar_agendamento_id) {
    for (int i = 0; i < sys->total_agendamentos; i++) {
        const Agendamento *ag = &sys->agendamentos[i];
        if (ag->id == ignorar_agendamento_id) continue;
        if (ag->status == STATUS_CANCELADO) continue;
        if (ag->id_medico == id_medico &&
            strcmp(ag->data, data) == 0 &&
            strcmp(ag->hora, hora) == 0) {
            return 1;
        }
    }
    return 0;
}

static const char *obter_nome_paciente(const Sistema *sys, int id_paciente) {
    int idx = buscar_paciente_por_id(sys, id_paciente);
    return (idx >= 0) ? sys->pacientes[idx].nome : "[Paciente Removido]";
}

static const char *obter_nome_medico(const Sistema *sys, int id_medic