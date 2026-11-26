#include "utilitarios.h"
#include "tipos.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void limpar_tela(void) {
    printf("\033[2J\033[H");
}

void pausar_tela(void) {
    char buffer[16];
    printf("\nPressione ENTER para continuar...");
    ler_linha(buffer, (int)sizeof(buffer));
}

void exibir_cabecalho(const char *modulo) {
    printf("%s======================================================================%s\n", COR_TITULO, COR_RESET);
    printf("%s  CHAMA GESTAO - HOSPITAL CHAMA (ARAPIRACA/AL)%s\n", COR_DESTAQUE, COR_RESET);
    printf("%s  Modulo: %s%s\n", COR_TITULO, modulo, COR_RESET);
    printf("%s======================================================================%s\n\n", COR_TITULO, COR_RESET);
}

void exibir_sucesso(const char *mensagem) {
    printf("%s[OK] %s%s\n", COR_SUCESSO, mensagem, COR_RESET);
}

void exibir_erro(const char *mensagem) {
    printf("%s[ERRO] %s%s\n", COR_ERRO, mensagem, COR_RESET);
}

void exibir_alerta(const char *mensagem) {
    printf("%s[AVISO] %s%s\n", COR_ALERTA, mensagem, COR_RESET);
}

int confirmar_acao(const char *pergunta) {
    char resp[16];
    while (1) {
        printf("%s (S/N): ", pergunta);
        if (!ler_linha(resp, (int)sizeof(resp))) {
            return 0;
        }
        trim_string(resp);
        if (strlen(resp) == 1) {
            char c = (char)toupper((unsigned char)resp[0]);
            if (c == 'S') return 1;
            if (c == 'N') return 0;
        }
        exibir_erro("Responda com S para confirmar ou N para cancelar.");
    }
}

void trim_string(char *str) {
    if (!str) return;
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }
    size_t inicio = 0;
    while (str[inicio] != '\0' && isspace((unsigned char)str[inicio])) {
        inicio++;
    }
    if (inicio > 0) {
        memmove(str, str + inicio, len - inicio + 1);
    }
}

int ler_linha(char *destino, int tamanho) {
    if (!destino || tamanho <= 0) return 0;
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return 0;
    }
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
        if (len > 1 && destino[len - 2] == '\r') {
            destino[len - 2] = '\0';
        }
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    return 1;
}

void ler_texto_obrigatorio(const char *prompt, char *destino, int tamanho) {
    while (1) {
        printf("%s", prompt);
        if (!ler_linha(destino, tamanho)) {
            exibir_erro("Fim da entrada (EOF). Encerrando.");
            exit(EXIT_FAILURE);
        }
        trim_string(destino);
        if (destino[0] == '\0') {
            exibir_erro("Este campo e obrigatorio e nao pode ficar vazio.");
            continue;
        }
        return;
    }
}

void ler_texto_opcional(const char *prompt, char *destino, int tamanho) {
    printf("%s", prompt);
    if (!ler_linha(destino, tamanho)) {
        destino[0] = '\0';
        return;
    }
    trim_string(destino);
}

int ler_inteiro(const char *prompt, int min, int max) {
    char buffer[64];
    while (1) {
        printf("%s", prompt);
        if (!ler_linha(buffer, (int)sizeof(buffer))) {
            exibir_erro("Fim da entrada (EOF). Encerrando.");
            exit(EXIT_FAILURE);
        }
        trim_string(buffer);
        if (buffer[0] == '\0') {
            exibir_erro("Informe um numero inteiro valido.");
            continue;
        }
        char *fim = NULL;
        errno = 0;
        long valor = strtol(buffer, &fim, 10);
        if (errno == ERANGE || fim == buffer || *fim != '\0' || valor < INT_MIN || valor > INT_MAX) {
            exibir_erro("Entrada invalida. Digite apenas numeros inteiros.");
            continue;
        }
        if (valor < min || valor > max) {
            printf("%s[ERRO] O valor deve estar entre %d e %d.%s\n", COR_ERRO, min, max, COR_RESET);
            continue;
        }
        return (int)valor;
    }
}

int contem_substring_ci(const char *texto, const char *busca) {
    if (!texto || !busca) return 0;
    if (busca[0] == '\0') return 1;

    size_t len_texto = strlen(texto);
    size_t len_busca = strlen(busca);
    if (len_busca > len_texto) return 0;

    for (size_t i = 0; i <= len_texto - len_busca; i++) {
        size_t j = 0;
        while (j < len_busca &&
               tolower((unsigned char)texto[i + j]) == tolower((unsigned char)busca[j])) {
            j++;
        }
        if (j == len_busca) return 1;
    }
    return 0;
}

int normalizar_cpf(const char *entrada, char *saida_11) {
    if (!entrada || !saida_11) return 0;
    int idx = 0;
    for (int i = 0; entrada[i] != '\0'; i++) {
        if (isdigit((unsigned char)entrada[i])) {
            if (idx >= 11) return 0;
            saida_11[idx++] = entrada[i];
        } else if (entrada[i] != '.' && entrada[i] != '-' && !isspace((unsigned char)entrada[i])) {
            return 0;
        }
    }
    saida_11[idx] = '\0';
    return idx == 11;
}

int validar_cpf(const char *cpf_11) {
    if (!cpf_11 || strlen(cpf_11) != 11) return 0;

    int todos_iguais = 1;
    for (int i = 0; i < 11; i++) {
        if (!isdigit((unsigned char)cpf_11[i])) return 0;
        if (i > 0 && cpf_11[i] != cpf_11[0]) todos_iguais = 0;
    }
    if (todos_iguais) return 0;

    int soma = 0;
    for (int i = 0; i < 9; i++) {
        soma += (cpf_11[i] - '0') * (10 - i);
    }
    int dv1 = (soma * 10) % 11;
    if (dv1 == 10) dv1 = 0;
    if (dv1 != (cpf_11[9] - '0')) return 0;

    soma = 0;
    for (int i = 0; i < 10; i++) {
        soma += (cpf_11[i] - '0') * (11 - i);
    }
    int dv2 = (soma * 10) % 11;
    if (dv2 == 10) dv2 = 0;
    return dv2 == (cpf_11[10] - '0');
}

void formatar_cpf(const char *cpf_11, char *saida_formatada) {
    if (!cpf_11 || strlen(cpf_11) != 11) {
        strcpy(saida_formatada, "CPF_INVALIDO");
        return;
    }
    snprintf(saida_formatada, 15, "%.3s.%.3s.%.3s-%.2s",
             cpf_11, cpf_11 + 3, cpf_11 + 6, cpf_11 + 9);
}

static int eh_bissexto(int ano) {
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

static int parse_data(const char *data, int *dia, int *mes, int *ano) {
    if (!data || strlen(data) != 10) return 0;
    if (data[2] != '/' || data[5] != '/') return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)data[i])) return 0;
    }
    *dia = (data[0] - '0') * 10 + (data[1] - '0');
    *mes = (data[3] - '0') * 10 + (data[4] - '0');
    *ano = (data[6] - '0') * 1000 + (data[7] - '0') * 100 +
           (data[8] - '0') * 10 + (data[9] - '0');
    return 1;
}

int validar_data(const char *data) {
    int dia, mes, ano;
    if (!parse_data(data, &dia, &mes, &ano)) return 0;
    if (ano < 1900 || ano > 2100) return 0;
    if (mes < 1 || mes > 12) return 0;

    int dias_mes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && eh_bissexto(ano)) {
        dias_mes[2] = 29;
    }
    return dia >= 1 && dia <= dias_mes[mes];
}

int comparar_datas(const char *d1, const char *d2) {
    int dia1, mes1, ano1, dia2, mes2, ano2;
    if (!parse_data(d1, &dia1, &mes1, &ano1) || !parse_data(d2, &dia2, &mes2, &ano2)) {
        return 0;
    }
    if (ano1 != ano2) return (ano1 < ano2) ? -1 : 1;
    if (mes1 != mes2) return (mes1 < mes2) ? -1 : 1;
    if (dia1 != dia2) return (dia1 < dia2) ? -1 : 1;
    return 0;
}

int validar_hora(const char *hora) {
    if (!hora || strlen(hora) != 5 || hora[2] != ':') return 0;
    if (!isdigit((unsigned char)hora[0]) || !isdigit((unsigned char)hora[1]) ||
        !isdigit((unsigned char)hora[3]) || !isdigit((unsigned char)hora[4])) {
        return 0;
    }
    int hh = (hora[0] - '0') * 10 + (hora[1] - '0');
    int mm = (hora[3] - '0') * 10 + (hora[4] - '0');
    return hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59;
}

int validar_slot_atendimento(const char *hora) {
    if (!validar_hora(hora)) return 0;
    int hh = (hora[0] - '0') * 10 + (hora[1] - '0');
    int mm = (hora[3] - '0') * 10 + (hora[4] - '0');
    if (hh < HORA_INICIO_ATENDIMENTO || hh >= HORA_FIM_ATENDIMENTO) return 0;
    return mm == 0 || mm == 30;
}

int slot_para_indice(const char *hora) {
    if (!validar_slot_atendimento(hora)) return -1;
    int hh = (hora[0] - '0') * 10 + (hora[1] - '0');
    int mm = (hora[3] - '0') * 10 + (hora[4] - '0');
    return (hh - HORA_INICIO_ATENDIMENTO) * 2 + (mm == 30 ? 1 : 0);
}

void indice_para_slot(int indice, char *saida_hora) {
    if (indice < 0 || indice >= TOTAL_SLOTS_DIA) {
        strcpy(saida_hora, "--:--");
        return;
    }
    int hh = HORA_INICIO_ATENDIMENTO + (indice / 2);
    int mm = (indice % 2) * 30;
    snprintf(saida_hora, MAX_HORA, "%02d:%02d", hh, mm);
}

int data_hora_passada(const char *data, const char *hora) {
    int dia, mes, ano;
    if (!parse_data(data, &dia, &mes, &ano) || !validar_hora(hora)) return 1;

    int hh = (hora[0] - '0') * 10 + (hora[1] - '0');
    int mm = (hora[3] - '0') * 10 + (hora[4] - '0');

    time_t agora = time(NULL);
    struct tm *tm_agora = localtime(&agora);
    if (!tm_agora) return 0;

    int ano_atual = tm_agora->tm_year + 1900;
    int mes_atual = tm_agora->tm_mon + 1;
    int dia_atual = tm_agora->tm_mday;

    if (ano != ano_atual) return ano < ano_atual;
    if (mes != mes_atual) return mes < mes_atual;
    if (dia != dia_atual) return dia < dia_atual;
    if (hh != tm_agora->tm_hour) return hh < tm_agora->tm_hour;
    return mm < tm_agora->tm_min;
}

void obter_data_atual(char *saida_11) {
    time_t agora = time(NULL);
    struct tm *tm_agora = localtime(&agora);
    if (!tm_agora) {
        strcpy(saida_11, "01/01/2026");
        return;
    }
    if (strftime(saida_11, MAX_DATA, "%d/%m/%Y", tm_agora) == 0) {
        strcpy(saida_11, "01/01/2026");
    }
}
