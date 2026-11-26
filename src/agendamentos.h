#ifndef AGENDAMENTOS_H
#define AGENDAMENTOS_H

#include "tipos.h"

void menu_agendamentos(Sistema *sys);
const char *nome_status_agendamento(StatusAgendamento status);
int buscar_agendamento_por_id(const Sistema *sys, int id);
int verificar_conflito_horario(const Sistema *sys, int id_medico,
                               const char *data, const char *hora,
                               int ignorar_agendamento_id);
void imprimir_agendamento_linha(const Sistema *sys, const Agendamento *ag);

#endif
