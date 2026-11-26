#include "relatorios.h"
#include "agendamentos.h"
#include "procedimentos.h"
#include "utilitarios.h"

#include <stdio.h>

static void relatorio_por_periodo(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Relatorios - Por Periodo");

    if (sys->total_agendamentos == 0) {
        exibir_alerta("Nenhum agendamento registrado.");
        return;
    }

    char inicio[MAX_DATA], fim[MAX_DATA];
    while (1) {
        ler_texto_obrigatorio("Data inicial (DD/MM/AAAA): ", inicio, MAX_DATA);
        if (validar_data(inicio)) break;
        exibir_erro("Data inicial invalida.");
    }
    while (1) {
        ler_texto_obrigatorio("Data final (DD/MM/AAAA): ", fim, MAX_DATA);
        if (!validar_data(fim)) {
            exibir_erro("Data final invalida.");
            continue;
        }
        if (comparar_datas(inicio, fim) > 0) {
            exibir_erro("A data final deve ser igual ou posterior a data inicial.");
            continue;
        }
        break;
    }

    int cont_status[4] = {0};
    int encontrados = 0;

    printf("\nAgendamentos de %s ate %s:\n\n", inicio, fim);
    printf("  %-4s | %-10s | %-5s | %-20s | %-18s | %-18s | %-9s\n",
           "ID", "Data", "Hora", "Paciente", "Medico", "Procedimento", "Status");
    printf("  -----+------------+-------+----------------------+--------------------+--------------------+----------\n");

    for (int i = 0; i < sys->total_agendamentos; i++) {
        const Agendamento *ag = &sys->agendamentos[i];
        if (comparar_datas(ag->data, inicio) >= 0 && comparar_datas(ag->data, fim) <= 0) {
            imprimir_agendamento_linha(sys, ag);
            if (ag->status >= STATUS_AGENDADO && ag->status <= STATUS_FALTOU) {
                cont_status[ag->status - 1]++;
            }
            encontrados++;
        }
    }

    if (encontrados == 0) {
        exibir_alerta("Nenhum agendamento encontrado neste periodo.");
    } else {
        printf("\nResumo do periodo (%d registros):\n", encontrados);
        printf("  Agendados: %d | Realizados: %d | Cancelados: %d | Faltas: %d\n",
               cont_status[0], cont_status[1], cont_status[2], cont_status[3]);
    }
}

static void relatorio_por_medico(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Relatorios - Producao por Medico");

    if (sys->total_medicos == 0) {
        exibir_alerta("Nenhum medico cadastrado.");
        return;
    }

    int matriz_med[MAX_MEDICOS][4] = {{0}};

    for (int i = 0; i < sys->total_agendamentos; i++) {
        const Agendamento *ag = &sys->agendamentos[i];
        for (int m = 0; m < sys->total_medicos; m++) {
            if (sys->medicos[m].id == ag->id_medico) {
                if (ag->status >= STATUS_AGENDADO && ag->status <= STATUS_FALTOU) {
                    matriz_med[m][ag->status - 1]++;
                }
                break;
            }
        }
    }

    printf("  %-4s | %-24s | %-16s | %5s | %5s | %5s | %5s | %5s\n",
           "ID", "Medico", "Especialidade", "Agend", "Realiz", "Canc", "Falt", "Total");
    printf("  -----+--------------------------+------------------+-------+-------+-------+-------+------\n");

    for (int m = 0; m < sys->total_medicos; m++) {
        int tot = matriz_med[m][0] + matriz_med[m][1] + matriz_med[m][2] + matriz_med[m][3];
        printf("  %-4d | %-24.24s | %-16.16s | %5d | %5d | %5d | %5d | %5d\n",
               sys->medicos[m].id,
               sys->medicos[m].nome,
               sys->medicos[m].especialidade,
               matriz_med[m][0], matriz_med[m][1], matriz_med[m][2], matriz_med[m][3], tot);
    }
}

static void relatorio_por_procedimento(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Relatorios - Por Procedimento e Exame");

    if (sys->total_procedimentos == 0) {
        exibir_alerta("Nenhum procedimento cadastrado.");
        return;
    }

    int matriz_proc[MAX_PROCEDIMENTOS][4] = {{0}};

    for (int i = 0; i < sys->total_agendamentos; i++) {
        const Agendamento *ag = &sys->agendamentos[i];
        for (int p = 0; p < sys->total_procedimentos; p++) {
            if (sys->procedimentos[p].id == ag->id_procedimento) {
                if (ag->status >= STATUS_AGENDADO && ag->status <= STATUS_FALTOU) {
                    matriz_proc[p][ag->status - 1]++;
                }
                break;
            }
        }
    }

    printf("  %-4s | %-28s | %-8s | %5s | %5s | %5s | %5s | %5s\n",
           "ID", "Procedimento", "Tipo", "Agend", "Realiz", "Canc", "Falt", "Total");
    printf("  -----+------------------------------+----------+-------+-------+-------+-------+------\n");

    for (int p = 0; p < sys->total_procedimentos; p++) {
        int tot = matriz_proc[p][0] + matriz_proc[p][1] + matriz_proc[p][2] + matriz_proc[p][3];
        printf("  %-4d | %-28.28s | %-8s | %5d | %5d | %5d | %5d | %5d\n",
               sys->procedimentos[p].id,
               sys->procedimentos[p].nome,
               nome_tipo_procedimento(sys->procedimentos[p].tipo),
               matriz_proc[p][0], matriz_proc[p][1], matriz_proc[p][2], matriz_proc[p][3], tot);
    }
}

static void indicadores_gerais(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Relatorios - Indicadores Gerais");

    int pac_ativos = 0, med_ativos = 0, proc_ativos = 0;
    for (int i = 0; i < sys->total_pacientes; i++) {
        if (sys->pacientes[i].ativo) pac_ativos++;
    }
    for (int i = 0; i < sys->total_medicos; i++) {
        if (sys->medicos[i].ativo) med_ativos++;
    }
    for (int i = 0; i < sys->total_procedimentos; i++) {
        if (sys->procedimentos[i].ativo) proc_ativos++;
    }

    int st[4] = {0};
    int consultas = 0, exames = 0;
    for (int i = 0; i < sys->total_agendamentos; i++) {
        const Agendamento *ag = &sys->agendamentos[i];
        if (ag->status >= STATUS_AGENDADO && ag->status <= STATUS_FALTOU) {
            st[ag->status - 1]++;
        }
        for (int p = 0; p < sys->total_procedimentos; p++) {
            if (sys->procedimentos[p].id == ag->id_procedimento) {
                if (sys->procedimentos[p].tipo == PROC_CONSULTA) consultas++;
                else if (sys->procedimentos[p].tipo == PROC_EXAME) exames++;
                break;
            }
        }
    }

    int tot_ag = sys->total_agendamentos;
    double pct_real = (tot_ag > 0) ? (100.0 * st[1] / tot_ag) : 0.0;
    double pct_canc = (tot_ag > 0) ? (100.0 * st[2] / tot_ag) : 0.0;
    double pct_falt = (tot_ag > 0) ? (100.0 * st[3] / tot_ag) : 0.0;

    printf("  Cadastros:\n");
    printf("    Pacientes:     %d ativos / %d total\n", pac_ativos, sys->total_pacientes);
    printf("    Medicos:       %d ativos / %d total\n", med_ativos, sys->total_medicos);
    printf("    Procedimentos: %d ativos / %d total\n\n", proc_ativos, sys->total_procedimentos);

    printf("  Agendamentos (%d total):\n", tot_ag);
    printf("    Agendados:     %d\n", st[0]);
    printf("    Realizados:    %d (%.1f%%)\n", st[1], pct_real);
    printf("    Cancelados:    %d (%.1f%%)\n", st[2], pct_canc);
    printf("    Faltas:        %d (%.1f%%)\n\n", st[3], pct_falt);

    printf("  Por Tipo de Atendimento:\n");
    printf("    Consultas:     %d\n", consultas);
    printf("    Exames:        %d\n", exames);
}

void menu_relatorios(const Sistema *sys) {
    int op = -1;
    do {
        limpar_tela();
        exibir_cabecalho("Relatorios Administrativos");
        printf("  1. Relatorio por Periodo\n");
        printf("  2. Relatorio por Medico\n");
        printf("  3. Relatorio por Procedimento\n");
        printf("  4. Indicadores Gerais\n");
        printf("  0. Voltar ao Menu Principal\n\n");

        op = ler_inteiro("Escolha uma opcao: ", 0, 4);
        switch (op) {
            case 1: relatorio_por_periodo(sys); pausar_tela(); break;
            case 2: relatorio_por_medico(sys); pausar_tela(); break;
            case 3: relatorio_por_procedimento(sys); pausar_tela(); break;
            case 4: indicadores_gerais(sys); pausar_tela(); break;
            case 0: break;
        }
    } while (op != 0);
}
