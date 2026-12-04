#ifndef ENTREGAS_H
#define ENTREGAS_H
#include "estructuras.h"
int cargarEntregas(struct Entrega v[]);
long long totalDonaciones(void);
long long totalEntregas(void);
long long saldoDisponible(void);
int entidadTieneEntregas(char nit[]);
int municipioTieneEntregas(char codigo[]);
void registrarEntrega(void);
void consultarEntregas(int publico);
void consultarSaldo(void);
#endif
