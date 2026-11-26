#include "procedimentos.h"
#include "arquivos.h"
#include "utilitarios.h"

#include <stdio.h>
#include <string.h>

const char *nome_tipo_procedimento(TipoProcedimento tipo) {
    switch (tipo) {
        case PROC_CONSULTA: return "Consulta";
        case PROC_EXAME:    return "Exame";
        default:            return "Desconhecido";
    }
}

int buscar_procedimento_por_id(const Sistema *sys, int id) {
    for (int i = 0; i < sys->total_procedimentos; i++) {
        if (sys->procedimentos[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void imprimir_linha_procedimento(const Procedimento *pr) {
    printf("  %-4d | %-32.32s | %-10s | %3d min\n",
           pr->id, pr->nome, nome_tipo_procedimento(pr->tipo), pr->duracao_min);
}

void listar_procedimentos_ativos(const Sistema *sys) {
    int encontrados = 0;
    printf("  %-4s | %-32s | %-10s | %-7s\n",
           "ID", "Nome", "Tipo", "Duracao");
    printf("  -----+----------------------------------+------------+--------\n");
    for (int i = 0; i < sys->total_procedimentos; i++) {
        if (sys->procedimentos[i].ativo) {
            imprimir_linha_procedimento(&sys->procedimentos[i]);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        exibir_alerta("Nenhum procedimento ou exame ativo cadastrado.");
    }
}

static void cadastrar_procedimento(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Procedimentos e Exames - Novo Cadastro");

    if (sys->total_procedimentos >= MAX_PROCEDIMENTOS) {
        exibir_erro("Capacidade maxima de procedimentos atingida.");
        return;
    }

    Procedimento novo;
    memset(&novo, 0, sizeof(Procedimento));
    novo.id = sys->prox_id_procedimento;
    novo.ativo = 1;

    ler_texto_obrigatorio("Nome do procedimento ou exame: ", novo.nome, MAX_NOME);
    int tipo = ler_inteiro("Tipo (1 - Consulta | 2 - Exame): ", 1, 2);
    novo.tipo = (TipoProcedimento)tipo;
    novo.duracao_min = ler_inteiro("Duracao estimada em minutos (10 a 240): ", 10, 240);

    sys->procedimentos[sys->total_procedimentos++] = novo;
    sys->prox_id_procedimento++;

    if (salvar_procedimentos(sys)) {
        printf("\n");
        exibir_sucesso("Procedimento cadastrado com sucesso.");
        printf("  ID atribuido: %d\n", novo.id);
    }
}

static void consultar_procedimento(const Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Procedimentos e Exames - Consulta");

    if (sys->total_procedimentos == 0) {
        exibir_alerta("Nao ha procedimentos cadastrados.");
        return;
    }

    printf("  1. Buscar por ID\n");
    printf("  2. Buscar por Nome\n");
    printf("  0. Voltar\n\n");

    int op = ler_inteiro("Opcao: ", 0, 2);
    if (op == 0) return;

    int encontrados = 0;
    if (op == 1) {
        int id = ler_inteiro("Informe o ID: ", 1, 999999);
        int idx = buscar_procedimento_por_id(sys, id);
        if (idx >= 0 && sys->procedimentos[idx].ativo) {
            printf("\n");
            imprimir_linha_procedimento(&sys->procedimentos[idx]);
            encontrados = 1;
        }
    } else if (op == 2) {
        char termo[MAX_NOME];
        ler_texto_obrigatorio("Parte do nome: ", termo, MAX_NOME);
        printf("\n");
        for (int i = 0; i < sys->total_procedimentos; i++) {
            if (sys->procedimentos[i].ativo &&
                contem_substring_ci(sys->procedimentos[i].nome, termo)) {
                imprimir_linha_procedimento(&sys->procedimentos[i]);
                encontrados++;
            }
        }
    }

    if (encontrados == 0) {
        exibir_alerta("Nenhum procedimento ativo encontrado.");
    }
}

static void editar_procedimento(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Procedimentos e Exames - Editar");
    listar_procedimentos_ativos(sys);
    printf("\n");

    int id = ler_inteiro("ID do procedimento para editar (0 para cancelar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_procedimento_por_id(sys, id);
    if (idx < 0 || !sys->procedimentos[idx].ativo) {
        exibir_erro("Procedimento nao encontrado ou inativo.");
        return;
    }

    Procedimento *pr = &sys->procedimentos[idx];
    char buffer[MAX_NOME];

    printf("\nDeixe em branco e pressione ENTER para manter o valor atual.\n");
    printf("Nome atual [%s]: ", pr->nome);
    ler_texto_opcional("", buffer, MAX_NOME);
    if (buffer[0] != '\0') {
        strcpy(pr->nome, buffer);
    }

    printf("Tipo atual [%s]. Alterar? (1-Consulta, 2-Exame, 0-Manter): ",
           nome_tipo_procedimento(pr->tipo));
    int tipo = ler_inteiro("", 0, 2);
    if (tipo != 0) {
        pr->tipo = (TipoProcedimento)tipo;
    }

    printf("Duracao atual [%d min]. Nova duracao (10-240, ou 0 para manter): ", pr->duracao_min);
    int dur = ler_inteiro("", 0, 240);
    if (dur >= 10) {
        pr->duracao_min = dur;
    } else if (dur > 0) {
        exibir_alerta("Duracao inferior a 10 min ignorada; valor anterior mantido.");
    }

    if (salvar_procedimentos(sys)) {
        exibir_sucesso("Procedimento atualizado.");
    }
}

static void excluir_procedimento(Sistema *sys) {
    limpar_tela();
    exibir_cabecalho("Procedimentos e Exames - Exclusao Logica");
    listar_procedimentos_ativos(sys);
    printf("\n");

    int id = ler_inteiro("ID do procedimento para excluir (0 para cancelar): ", 0, 999999);
    if (id == 0) return;

    int idx = buscar_procedimento_por_id(sys, id);
    if (idx < 0 || !sys->procedimentos[idx].ativo) {
        exibir_erro("Procedimento nao encontrado ou ja inativo.");
        return;
    }

    printf("\nProcedimento selecionado:\n");
    imprimir_linha_procedimento(&sys->procedimentos[idx]);
    printf("\n");

    if (confirmar_acao("Confirma a exclusao (inativacao) deste procedimento?")) {
        sys->procedimentos[idx].ativo = 0;
        if (salvar_procedimentos(sys)) {
            exibir_sucesso("Procedimento inativado com sucesso.");
        }
    } else {
        exibir_alerta("Operacao cancelada.");
    }
}

void menu_procedimentos(Sistema *sys) {
    int op = -1;
    do {
        limpar_tela();
        exibir_cabecalho("Procedimentos e Exames");
        printf("  1. Cadastrar Procedimento/Exame\n");
        printf("  2. Listar Procedimentos Ativos\n");
        printf("  3. Consultar Procedimento\n");
        printf("  4. Editar Procedimento\n");
        printf("  5. Excluir Procedimento\n");
        printf("  0. Voltar ao Menu Principal\n\n");

        op = ler_inteiro("Escolha uma opcao: ", 0, 5);
        switch (op) {
            case 1: cadastrar_procedimento(sys); pausar_tela(); break;
            case 2: limpar_tela(); exibir_cabecalho("Procedimentos - Listagem"); listar_procedimentos_ativos(sys); pausar_tela(); break;
            case 3: consultar_procedimento(sys); pausar_tela(); break;
            case 4: editar_procedimento(sys); pausar_tela(); break;
            case 5: excluir_procedimento(sys); pausar_tela(); break;
            case 0: break;
        }
    } while (op != 0);
}
