#include "medicos.h"
#include "arquivos.h"
#include "utilitarios.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int strings_iguais_ci(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

int buscar_medico_por_id(const Sistema *sys, int id) {
    for (int i = 0; i < sys->total_medicos; i++) {
        if (sys->medicos[i].id == id) {
            return i;
        }
    }
    return -1;
}

int buscar_medico_por_crm(const Sistema *sys, const char *crm) {
    for (int i = 0; i < sys->total_medicos; i++) {
        if (strings_iguais_ci(sys->medicos[i].crm, crm)) {
            return i;
        }
    }
    return -1;
}

static void imprimir_linha_medico(const Medico *m) {
    printf("  %-4d | %-28.28s | %-14.14s | %-22.22s\n",
           m->id, m->nome, m->crm, m->especialidade);
}

void listar_medicos_ativos(const Sistema *sys) {
    int encontrados = 0;
    printf("  %-4s | %-28s | %-14s | %-22s\n",
           "ID", "Nome", "CRM", "Especialidade");
    printf("  -----+------------------------------+----------------+-----------------------\n");
    for (int i = 0; i < sys->total_medicos; i++) {
        if (sys->medicos[i].ativo) {
            imprimir_linha_medico(&sys->medicos[i]);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        exibir_alerta("Nenhum medico ativo cadastrado.");
    }
}

static void cadastrar_medico(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Medicos - Novo Cadastro");

    if (sys->total_medicos >= MAX_MEDICOS) {
        exibir_erro("Capacidade maxima de medicos atingida.");
        return;
    }

    Medico novo;
    memset(&novo, 0, sizeof(Medico));
    novo.id = sys->prox_id_medico;
    novo.ativo = 1;

    ler_texto_obrigatorio("Nome do medico: ", novo.nome, MAX_NOME);

    while (1) {
        ler_texto_obrigatorio("CRM (ex: CRM-AL 1234): ", novo.crm, MAX_CRM);
        if (buscar_medico_por_crm(sys, novo.crm) >= 0) {
            exibir_erro("Ja existe um medico cadastrado com este CRM.");
            continue;
        }
        break;
    }

    ler_texto_obrigatorio("Especialidade: ", novo.especialidade, MAX_ESPECIALIDADE);

    sys->medicos[sys->total_medicos++] = novo;
    sys->prox_id_medico++;

    if (salvar_medicos(sys)) {
        printf("\n");
        exibir_sucesso("Medico cadastrado com sucesso.");
        printf("  ID atribuido: %d\n", novo.id);
    }
}

static void consultar_medico(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Medicos - Consulta");

    if (sys->total_medicos == 0) {
        exibir_alerta("Nao ha medicos cadastrados.");
        return;
    }

    printf("  1. Buscar por ID\n");
    printf("  2. Buscar por Nome\n");
    printf("  3. Buscar por Especialidade\n");
    printf("  0. Voltar\n\n");

    int op = ler_inteiro("Opcao: ", 0, 3);
    if (op == 0) return;

    int encontrados = 0;
    if (op == 1) {
        int id = ler_inteiro("Informe o ID do medico: ", 1, 999999);
        int idx = buscar_medico_por_id(sys, id);
        if (idx >= 0 && sys->medicos[idx].ativo) {
            printf("\n");
            imprimir_linha_medico(&sys->medicos[idx]);
            encontrados = 1;
        }
    } else if (op == 2 || op == 3) {
        char termo[MAX_NOME];
        ler_texto_obrigatorio(op == 2 ? "Parte do nome: " : "Especialidade: ", termo, MAX_NOME);
        printf("\n");
        for (int i = 0; i < sys->total_medicos; i++) {
            if (!sys->medicos[i].ativo) continue;
            const char *campo = (op == 2) ? sys->medicos[i].nome : sys->medicos[i].especialidade;
            if (contem_substring_ci(campo, termo)) {
                imprimir_linha_medico(&sys->medicos[i]);
                encontrados++;
            }
        }
    }

    if (encontrados == 0) {
        exibir_alerta("Nenhum medico ativo encontrado para o criterio informado.");
    }
}

static void editar_medico(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Medicos - Editar Cadastro");
    listar_medicos_ativos(sys);
    printf("\n");

    int id = ler_inteiro("ID do medico para editar (0 para cancelar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_medico_por_id(sys, id);
    if (idx < 0 || !sys->medicos[idx].ativo) {
        exibir_erro("Medico nao encontrado ou inativo.");
        return;
    }

    Medico *m = &sys->medicos[idx];
    char buffer[MAX_NOME];

    printf("\nDeixe em branco e pressione ENTER para manter o valor atual.\n");

    printf("Nome atual [%s]: ", m->nome);
    ler_texto_opcional("", buffer, MAX_NOME);
    if (buffer[0] != '\0') {
        strcpy(m->nome, buffer);
    }

    while (1) {
        printf("CRM atual [%s]: ", m->crm);
        ler_texto_opcional("", buffer, MAX_CRM);
        if (buffer[0] == '\0') break;
        int dup = buscar_medico_por_crm(sys, buffer);
        if (dup >= 0 && dup != idx) {
            exibir_erro("Outro medico ja possui este CRM.");
            continue;
        }
        strcpy(m->crm, buffer);
        break;
    }

    printf("Especialidade atual [%s]: ", m->especialidade);
    ler_texto_opcional("", buffer, MAX_ESPECIALIDADE);
    if (buffer[0] != '\0') {
        strcpy(m->especialidade, buffer);
    }

    if (salvar_medicos(sys)) {
        exibir_sucesso("Cadastro de medico atualizado.");
    }
}

static void excluir_medico(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Medicos - Exclusao Logica");
    listar_medicos_ativos(sys);
    printf("\n");

    int id = ler_inteiro("ID do medico para excluir (0 para cancelar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_medico_por_id(sys, id);
    if (idx < 0 || !sys->medicos[idx].ativo) {
        exibir_erro("Medico nao encontrado ou ja inativo.");
        return;
    }

    printf("\nMedico selecionado:\n");
    imprimir_linha_medico(&sys->medicos[idx]);
    printf("\n");

    if (confirmar_acao("Confirma a exclusao (inativacao) deste medico?")) {
        sys->medicos[idx].ativo = 0;
        if (salvar_medicos(sys)) {
            exibir_sucesso("Medico inativado com sucesso.");
        }
    } else {
        exibir_alerta("Operacao cancelada.");
    }
}

void menu_medicos(Sistema *sys) {
    int op = -1;
    do {
        limpar_tela();
        exibir_cabecalho("Medicos e Especialidades");
        printf("  1. Cadastrar Medico\n");
        printf("  2. Listar Medicos Ativos\n");
        printf("  3. Consultar Medico\n");
        printf("  4. Editar Medico\n");
        printf("  5. Excluir Medico\n");
        printf("  0. Voltar ao Menu Principal\n\n");

        op = ler_inteiro("Escolha uma opcao: ", 0, 5);
        switch (op) {
            case 1: cadastrar_medico(sys); pausar_tela(); break;
            case 2: limpar_tela(); exibir_cabecalho("Medicos - Listagem"); listar_medicos_ativos(sys); pausar_tela(); break;
            case 3: consultar_medico(sys); pausar_tela(); break;
            case 4: editar_medico(sys); pausar_tela(); break;
            case 5: excluir_medico(sys); pausar_tela(); break;
            case 0: break;
        }
    } while (op != 0);
}
