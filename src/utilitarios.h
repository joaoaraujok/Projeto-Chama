#ifndef UTILITARIOS_H
#define UTILITARIOS_H

#define COR_RESET    "\033[0m"
#define COR_TITULO   "\033[1;36m"
#define COR_SUCESSO  "\033[1;32m"
#define COR_ERRO     "\033[1;31m"
#define COR_ALERTA   "\033[1;33m"
#define COR_DESTAQUE "\033[1;37m"

void limpar_tela(void);
void pausar_tela(void);
void exibir_cabecalho(const char *modulo);
void exibir_sucesso(const char *mensagem);
void exibir_erro(const char *mensagem);
void exibir_alerta(const char *mensagem);
int confirmar_acao(const char *pergunta);

void trim_string(char *str);
int ler_linha(char *destino, int tamanho);
void ler_texto_obrigatorio(const char *prompt, char *destino, int tamanho);
void ler_texto_opcional(const char *prompt, char *destino, int tamanho);
int ler_inteiro(const char *prompt, int min, int max);

int contem_substring_ci(const char *texto, const char *busca);

int normalizar_cpf(const char *entrada, char *saida_11);
int validar_cpf(const char *cpf_11);
void formatar_cpf(const char *cpf_11, char *saida_formatada);

int validar_data(const char *data);
int comparar_datas(const char *d1, const char *d2);
int validar_hora(const char *hora);
int validar_slot_atendimento(const char *hora);
int slot_para_indice(const char *hora);
void indice_para_slot(int indice, char *saida_hora);
int data_hora_passada(const char *data, const char *hora);
void obter_data_atual(char *saida_11);

#endif
