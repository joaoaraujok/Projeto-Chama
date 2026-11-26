#include "agendamentos.h"
#include "arquivos.h"
#include "medicos.h"
#include "pacientes.h"
#include "procedimentos.h"
#include "relatorios.h"
#include "tipos.h"
#include "utilitarios.h"

#include <stdio.h>

int main(void) {
    Sistema sistema;

    if (!carregar_sistema(&sistema)) {
        exibir_alerta("Alguns arquivos nao puderam ser carregados integralmente.");
        pausar_tela();
    }

    int opcao = -1;
    do {
        limpar_tela();
        exibir_cabecalho("Menu Principal");
        printf("  1. Pacientes (%d)\n", sistema.total_pacientes);
        printf("  2. Medicos e Especialidades (%d)\n", sistema.total_medicos);
        printf("  3. Procedimentos e Exames (%d)\n", sistema.total_procedimentos);
        printf("  4. Agendamentos e Atendimentos (%d)\n", sistema.total_agendamentos);
        printf("  5. Relatorios Administrativos\n");
        printf("  0. Salvar e Sair\n\n");

        opcao = ler_inteiro("Escolha uma opcao: ", 0, 5);
        switch (opcao) {
            case 1:
                menu_pacientes(&sistema);
                break;
            case 2:
                menu_medicos(&sistema);
                break;
            case 3:
                menu_procedimentos(&sistema);
                break;
            case 4:
                menu_agendamentos(&sistema);
                break;
            case 5:
                menu_relatorios(&sistema);
                break;
            case 0:
                if (salvar_sistema(&sistema)) {
                    exibir_sucesso("Dados salvos com sucesso. Encerrando CHAMA Gestao.");
                } else {
                    exibir_erro("Houve falha ao salvar os dados.");
                }
                break;
        }
    } while (opcao != 0);

    return 0;
}
