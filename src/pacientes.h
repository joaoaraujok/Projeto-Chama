#ifndef PACIENTES_H
#define PACIENTES_H

#include "tipos.h"

void menu_pacientes(Sistema *sys);
int buscar_paciente_por_id(const Sistema *sys, int id);
int buscar_paciente_por_cpf(const Sistema *sys, const char *cpf_11);
void listar_pacientes_ativos(const Sistema *sys);

#endif
