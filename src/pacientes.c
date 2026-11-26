#include "pacientes.h"
#include "arquivos.h"
#include "utilitarios.h"

#include <stdio.h>
#include <string.h>

int buscar_paciente_por_id(const Sistema *sys, int id) {
    for (int i = 0; i < sys->total_pacientes; i++) {
        if (sys->pacientes[i].id == id) {
            return i;
        }
    }
    return -1;
}

int buscar_paciente_por_cpf(const Sistema *sys, const char *cpf_11) {
    for (int i = 0; i < sys->total_pacientes; i++) {
        if (strcmp(sys->pacientes[i].cpf, cpf_11) == 0) {
            return i;
        }
    }
    return -1;
}

static void ler_cpf_valido(const Sistema *sys, char *cpf_out, int ignorar_indice) {
    char entrada[32];
    while (1) {
        ler_texto_obrigatorio("CPF (somente numeros ou XXX.XXX.XXX-XX): ", entrada, (int)sizeof(entrada));
        if (!normalizar_cpf(entrada, cpf_out) || !validar_cpf(cpf_out)) {
            exibir_erro("CPF invalido. Verifique os 11 digitos e os digitos verificadores.");
            continue;
        }
        int idx = buscar_paciente_por_cpf(sys, cpf_out);
        if (idx >= 0 && idx != ignorar_indice) {
            exibir_erro("Ja existe um paciente cadastrado com este CPF.");
            continue;
        }
        return;
    }
}

static void ler_data_valida(const char *prompt, char *data_out) {
    while (1) {
        ler_texto_obrigatorio(prompt, data_out, MAX_DATA);
        if (!validar_data(data_out)) {
            exibir_erro("Data invalida. Use o formato DD/MM/AAAA.");
            continue;
        }
        return;
    }
}

static void imprimir_linha_paciente(const Paciente *p) {
    char cpf_fmt[15];
    formatar_cpf(p->cpf, cpf_fmt);
    printf("  %-4d | %-28.28s | %-14s | %-15.15s | %-10s\n",
           p->id, p->nome, cpf_fmt, p->telefone, p->data_nascimento);
}

void listar_pacientes_ativos(const Sistema *sys) {
    int encontrados = 0;
    printf("  %-4s | %-28s | %-14s | %-15s | %-10s\n",
           "ID", "Nome", "CPF", "Telefone", "Nascimento");
    printf("  -----+------------------------------+----------------+-----------------+-----------\n");
    for (int i = 0; i < sys->total_pacientes; i++) {
        if (sys->pacientes[i].ativo) {
            imprimir_linha_paciente(&sys->pacientes[i]);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        exibir_alerta("Nenhum paciente ativo cadastrado.");
    }
}

static void cadastrar_paciente(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Pacientes - Novo Cadastro");

    if (sys->total_pacientes >= MAX_PACIENTES) {
        exibir_erro("Capacidade maxima de pacientes atingida.");
        return;
    }

    Paciente novo;
    memset(&novo, 0, sizeof(Paciente));
    novo.id = sys->prox_id_paciente;
    novo.ativo = 1;

    ler_texto_obrigatorio("Nome completo: ", novo.nome, MAX_NOME);
    ler_cpf_valido(sys, novo.cpf, -1);
    ler_texto_obrigatorio("Telefone: ", novo.telefone, MAX_TELEFONE);
    ler_data_valida("Data de nascimento (DD/MM/AAAA): ", novo.data_nascimento);

    sys->pacientes[sys->total_pacientes++] = novo;
    sys->prox_id_paciente++;

    if (salvar_pacientes(sys)) {
        printf("\n");
        exibir_sucesso("Paciente cadastrado com sucesso.");
        printf("  ID atribuido: %d\n", novo.id);
    }
}

static void consultar_paciente(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Pacientes - Consulta");

    if (sys->total_pacientes == 0) {
        exibir_alerta("Nao ha pacientes cadastrados.");
        return;
    }

    printf("  1. Buscar por ID\n");
    printf("  2. Buscar por CPF\n");
    printf("  3. Buscar por Nome\n");
    printf("  0. Voltar\n\n");

    int op = ler_inteiro("Opcao: ", 0, 3);
    if (op == 0) return;

    int encontrados = 0;
    if (op == 1) {
        int id = ler_inteiro("Informe o ID do paciente: ", 1, 999999);
        int idx = buscar_paciente_por_id(sys, id);
        if (idx >= 0 && sys->pacientes[idx].ativo) {
            printf("\n");
            imprimir_linha_paciente(&sys->pacientes[idx]);
            encontrados = 1;
        }
    } else if (op == 2) {
        char entrada[32], cpf_11[MAX_CPF];
        ler_texto_obrigatorio("Informe o CPF: ", entrada, (int)sizeof(entrada));
        if (normalizar_cpf(entrada, cpf_11)) {
            int idx = buscar_paciente_por_cpf(sys, cpf_11);
            if (idx >= 0 && sys->pacientes[idx].ativo) {
                printf("\n");
                imprimir_linha_paciente(&sys->pacientes[idx]);
                encontrados = 1;
            }
        }
    } else if (op == 3) {
        char termo[MAX_NOME];
        ler_texto_obrigatorio("Informe parte do nome: ", termo, MAX_NOME);
        printf("\n");
        for (int i = 0; i < sys->total_pacientes; i++) {
            if (sys->pacientes[i].ativo && contem_substring_ci(sys->pacientes[i].nome, termo)) {
                imprimir_linha_paciente(&sys->pacientes[i]);
                encontrados++;
            }
        }
    }

    if (encontrados == 0) {
        exibir_alerta("Nenhum paciente ativo encontrado para o criterio informado.");
    }
}

static void editar_paciente(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Pacientes - Editar Cadastro");
    listar_pacientes_ativos(sys);
    printf("\n");

    int id = ler_inteiro("ID do paciente para editar (0 para cancelar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_paciente_por_id(sys, id);
    if (idx < 0 || !sys->pacientes[idx].ativo) {
        exibir_erro("Paciente nao encontrado ou inativo.");
        return;
    }

    Paciente *p = &sys->pacientes[idx];
    char buffer[MAX_NOME];

    printf("\nDeixe em branco e pressione ENTER para manter o valor atual.\n");

    printf("Nome atual [%s]: ", p->nome);
    ler_texto_opcional("", buffer, MAX_NOME);
    if (buffer[0] != '\0') {
        strcpy(p->nome, buffer);
    }

    printf("Telefone atual [%s]: ", p->telefone);
    ler_texto_opcional("", buffer, MAX_TELEFONE);
    if (buffer[0] != '\0') {
        strcpy(p->telefone, buffer);
    }

    while (1) {
        printf("Nascimento atual [%s]: ", p->data_nascimento);
        ler_texto_opcional("", buffer, MAX_DATA);
        if (buffer[0] == '\0') break;
        if (validar_data(buffer)) {
            strcpy(p->data_nascimento, buffer);
            break;
        }
        exibir_erro("Data invalida. Use DD/MM/AAAA.");
    }

    if (salvar_pacientes(sys)) {
        exibir_sucesso("Cadastro de paciente atualizado.");
    }
}

static void excluir_paciente(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Pacientes - Exclusao Logica");
    listar_pacientes_ativos(sys);
    printf("\n");

    int id = ler_inteiro("ID do paciente para excluir (0 para cancelar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_paciente_por_id(sys, id);
    if (idx < 0 || !sys->pacientes[idx].ativo) {
        exibir_erro("Paciente nao encontrado ou ja inativo.");
        return;
    }

    printf("\nPaciente selecionado:\n");
    imprimir_linha_paciente(&sys->pacientes[idx]);
    printf("\n");

    if (confirmar_acao("Confirma a exclusao (inativacao) deste paciente?")) {
        sys->pacientes[idx].ativo = 0;
        if (salvar_pacientes(sys)) {
            exibir_sucesso("Paciente inativado com sucesso (historico preservado).");
        }
    } else {
        exibir_alerta("Operacao cancelada.");
    }
}

void menu_pacientes(Sistema *sys) {
    int op = -1;
    do {
        limpar_tela();
        exibir_cabecalho("Pacientes");
        printf("  1. Cadastrar Paciente\n");
        printf("  2. Listar Pacientes Ativos\n");
        printf("  3. Consultar Paciente\n");
        printf("  4. Editar Paciente\n");
        printf("  5. Excluir Paciente\n");
        printf("  0. Voltar ao Menu Principal\n\n");

        op = ler_inteiro("Escolha uma opcao: ", 0, 5);
        switch (op) {
            case 1: cadastrar_paciente(sys); pausar_tela(); break;
            case 2: limpar_tela(); exibir_cabecalho("Pacientes - Listagem"); listar_pacientes_ativos(sys); pausar_tela(); break;
            case 3: consultar_paciente(sys); pausar_tela(); break;
            case 4: editar_paciente(sys); pausar_tela(); break;
            case 5: excluir_paciente(sys); pausar_tela(); break;
            case 0: break;
        }
    } while (op != 0);
}
