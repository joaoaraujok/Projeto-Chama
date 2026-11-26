#include "arquivos.h"
#include "utilitarios.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

static void garantir_diretorio_dados(void) {
#ifdef _WIN32
    _mkdir("dados");
#else
    mkdir("dados", 0755);
#endif
}

static int carregar_colecao(const char *caminho, void *destino, size_t tam_elem,
                            int capacidade, int *total_out) {
    FILE *fp = fopen(caminho, "rb");
    if (fp == NULL) {
        if (errno == ENOENT) {
            *total_out = 0;
            return 1;
        }
        exibir_erro("Nao foi possivel abrir o arquivo de dados para leitura.");
        *total_out = 0;
        return 0;
    }

    int quantidade = 0;
    if (fread(&quantidade, sizeof(int), 1, fp) != 1) {
        if (feof(fp)) {
            *total_out = 0;
            fclose(fp);
            return 1;
        }
        exibir_erro("Arquivo de dados corrompido ao ler cabecalho.");
        fclose(fp);
        *total_out = 0;
        return 0;
    }

    if (quantidade < 0 || quantidade > capacidade) {
        exibir_erro("Quantidade de registros no arquivo excede a capacidade ou e invalida.");
        fclose(fp);
        *total_out = 0;
        return 0;
    }

    if (quantidade > 0) {
        size_t lidos = fread(destino, tam_elem, (size_t)quantidade, fp);
        if (lidos != (size_t)quantidade) {
            exibir_erro("Falha ou truncamento ao ler registros do arquivo.");
            *total_out = (int)lidos;
            fclose(fp);
            return 0;
        }
    }

    *total_out = quantidade;
    fclose(fp);
    return 1;
}

static int salvar_colecao(const char *caminho, const void *origem, size_t tam_elem, int total) {
    garantir_diretorio_dados();
    FILE *fp = fopen(caminho, "wb");
    if (fp == NULL) {
        exibir_erro("Nao foi possivel abrir o arquivo de dados para gravacao.");
        return 0;
    }

    if (fwrite(&total, sizeof(int), 1, fp) != 1) {
        exibir_erro("Erro ao gravar cabecalho do arquivo.");
        fclose(fp);
        return 0;
    }

    if (total > 0) {
        if (fwrite(origem, tam_elem, (size_t)total, fp) != (size_t)total) {
            exibir_erro("Erro ao gravar registros no arquivo.");
            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        exibir_erro("Erro ao fechar o arquivo apos gravacao.");
        return 0;
    }
    return 1;
}

static void atualizar_proximos_ids(Sistema *sys) {
    int max_pac = 0;
    for (int i = 0; i < sys->total_pacientes; i++) {
        if (sys->pacientes[i].id > max_pac) max_pac = sys->pacientes[i].id;
    }
    sys->prox_id_paciente = max_pac + 1;

    int max_med = 0;
    for (int i = 0; i < sys->total_medicos; i++) {
        if (sys->medicos[i].id > max_med) max_med = sys->medicos[i].id;
    }
    sys->prox_id_medico = max_med + 1;

    int max_proc = 0;
    for (int i = 0; i < sys->total_procedimentos; i++) {
        if (sys->procedimentos[i].id > max_proc) max_proc = sys->procedimentos[i].id;
    }
    sys->prox_id_procedimento = max_proc + 1;

    int max_ag = 0;
    for (int i = 0; i < sys->total_agendamentos; i++) {
        if (sys->agendamentos[i].id > max_ag) max_ag = sys->agendamentos[i].id;
    }
    sys->prox_id_agendamento = max_ag + 1;
}

int carregar_sistema(Sistema *sys) {
    memset(sys, 0, sizeof(Sistema));

    int ok = 1;
    ok &= carregar_colecao(ARQ_PACIENTES, sys->pacientes, sizeof(Paciente),
                           MAX_PACIENTES, &sys->total_pacientes);
    ok &= carregar_colecao(ARQ_MEDICOS, sys->medicos, sizeof(Medico),
                           MAX_MEDICOS, &sys->total_medicos);
    ok &= carregar_colecao(ARQ_PROCEDIMENTOS, sys->procedimentos, sizeof(Procedimento),
                           MAX_PROCEDIMENTOS, &sys->total_procedimentos);
    ok &= carregar_colecao(ARQ_AGENDAMENTOS, sys->agendamentos, sizeof(Agendamento),
                           MAX_AGENDAMENTOS, &sys->total_agendamentos);

    atualizar_proximos_ids(sys);
    return ok;
}

int salvar_pacientes(const Sistema *sys) {
    return salvar_colecao(ARQ_PACIENTES, sys->pacientes, sizeof(Paciente), sys->total_pacientes);
}

int salvar_medicos(const Sistema *sys) {
    return salvar_colecao(ARQ_MEDICOS, sys->medicos, sizeof(Medico), sys->total_medicos);
}

int salvar_procedimentos(const Sistema *sys) {
    return salvar_colecao(ARQ_PROCEDIMENTOS, sys->procedimentos, sizeof(Procedimento), sys->total_procedimentos);
}

int salvar_agendamentos(const Sistema *sys) {
    return salvar_colecao(ARQ_AGENDAMENTOS, sys->agendamentos, sizeof(Agendamento), sys->total_agendamentos);
}

int salvar_sistema(const Sistema *sys) {
    int ok = 1;
    ok &= salvar_pacientes(sys);
    ok &= salvar_medicos(sys);
    ok &= salvar_procedimentos(sys);
    ok &= salvar_agendamentos(sys);
    return ok;
}
