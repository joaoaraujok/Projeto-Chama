#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "tipos.h"

#define ARQ_PACIENTES     "dados/pacientes.dat"
#define ARQ_MEDICOS       "dados/medicos.dat"
#define ARQ_PROCEDIMENTOS "dados/procedimentos.dat"
#define ARQ_AGENDAMENTOS  "dados/agendamentos.dat"

int carregar_sistema(Sistema *sys);
int salvar_sistema(const Sistema *sys);

int salvar_pacientes(const Sistema *sys);
int salvar_medicos(const Sistema *sys);
int salvar_procedimentos(const Sistema *sys);
int salvar_agendamentos(const Sistema *sys);

#endif
