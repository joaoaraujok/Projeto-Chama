#ifndef MEDICOS_H
#define MEDICOS_H

#include "tipos.h"

void menu_medicos(Sistema *sys);
int buscar_medico_por_id(const Sistema *sys, int id);
int buscar_medico_por_crm(const Sistema *sys, const char *crm);
void listar_medicos_ativos(const Sistema *sys);

#endif
