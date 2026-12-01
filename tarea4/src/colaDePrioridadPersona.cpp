#include "../include/colaDePrioridadPersona.h"

struct rep_colaDePrioridadPersona {
  TPersona *heap;
  nat *posiciones;
  nat tope;
  nat N;
  bool invertido;
};

static bool mayorPrioridad(TPersona a, TPersona b, bool invertido) {
  int comp = compararTFechas(fechaTEvento(primerEventoDeTPersona(a)),
                             fechaTEvento(primerEventoDeTPersona(b)));
  if (invertido)
    return comp > 0;
  else
    return comp < 0;
}

static void intercambiar(TColaDePrioridadPersona &cp, nat i, nat j) {
  TPersona temp = cp->heap[i];
  cp->heap[i] = cp->heap[j];
  cp->heap[j] = temp;
  cp->posiciones[idTPersona(cp->heap[i])] = i;
  cp->posiciones[idTPersona(cp->heap[j])] = j;
}

static void flotar(TColaDePrioridadPersona &cp, nat i) {
  while (i > 1 && mayorPrioridad(cp->heap[i], cp->heap[i / 2], cp->invertido)) {
    intercambiar(cp, i, i / 2);
    i = i / 2;
  }
}

static void hundir(TColaDePrioridadPersona &cp, nat i) {
  while (true) {
    nat hijo = 2 * i;
    if (hijo > cp->tope) break;
    if (hijo + 1 <= cp->tope &&
        mayorPrioridad(cp->heap[hijo + 1], cp->heap[hijo], cp->invertido))
      hijo = hijo + 1;
    if (mayorPrioridad(cp->heap[hijo], cp->heap[i], cp->invertido)) {
      intercambiar(cp, i, hijo);
      i = hijo;
    } else
      break;
  }
}

TColaDePrioridadPersona crearCP(nat N) {
  TColaDePrioridadPersona cp = new rep_colaDePrioridadPersona;
  cp->heap = new TPersona[N + 1];
  cp->posiciones = new nat[N + 1];
  for (nat i = 0; i <= N; i++)
    cp->posiciones[i] = 0;
  cp->tope = 0;
  cp->N = N;
  cp->invertido = false;
  return cp;
}

void invertirPrioridad(TColaDePrioridadPersona &cp) {
  cp->invertido = !cp->invertido;
  if (cp->tope <= 1) return;
  nat i = cp->tope / 2;
  while (i >= 1) {
    hundir(cp, i);
    i--;
  }
}

void liberarCP(TColaDePrioridadPersona &cp) {
  for (nat i = 1; i <= cp->tope; i++)
    liberarTPersona(cp->heap[i]);
  delete[] cp->heap;
  delete[] cp->posiciones;
  delete cp;
  cp = NULL;
}

void insertarEnCP(TPersona persona, TColaDePrioridadPersona &cp) {
  cp->tope++;
  cp->heap[cp->tope] = persona;
  cp->posiciones[idTPersona(persona)] = cp->tope;
  flotar(cp, cp->tope);
}

bool estaVaciaCP(TColaDePrioridadPersona cp) { return cp->tope == 0; }

TPersona prioritaria(TColaDePrioridadPersona cp) { return cp->heap[1]; }

void eliminarPrioritaria(TColaDePrioridadPersona &cp) {
  if (cp->tope == 0) return;
  nat idElim = idTPersona(cp->heap[1]);
  cp->posiciones[idElim] = 0;
  liberarTPersona(cp->heap[1]);
  cp->heap[1] = cp->heap[cp->tope];
  cp->tope--;
  if (cp->tope > 0) {
    cp->posiciones[idTPersona(cp->heap[1])] = 1;
    hundir(cp, 1);
  }
}

bool estaEnCP(nat id, TColaDePrioridadPersona cp) {
  return cp->posiciones[id] != 0;
}

TFecha prioridad(nat id, TColaDePrioridadPersona cp) {
  return fechaTEvento(primerEventoDeTPersona(cp->heap[cp->posiciones[id]]));
}
