#ifndef PROCEDIMENTOS_H
#define PROCEDIMENTOS_H

#include "tipos.h"

void menu_procedimentos(Sistema *sys);
int buscar_procedimento_por_id(const Sistema *sys, int id);
void listar_procedimentos_ativos(const Sistema *sys);
const char *nome_tipo_procedimento(TipoProcedimento tipo);

#endif
