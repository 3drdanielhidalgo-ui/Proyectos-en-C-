#include "../include/aplicaciones.h"
#include "../include/colaDePrioridadPersona.h"

void listarEnOrden(TTablaPersonas t, char** nombres, nat n){
  TColaDePrioridadPersona cp = crearCP(MAX_ID + 1);
  for (nat i = 0; i < n; i++) {
    if (perteneceATTablaPersonas(t, nombres[i])) {
      TPersona original = obtenerPersonaDeTTablaPersonas(t, nombres[i]);
      TPersona copia = copiarTPersona(original);
      if (!esVaciaAgendaLS(agendaTPersona(copia)))
        insertarEnCP(copia, cp);
      else
        liberarTPersona(copia);
    }
  }
  while (!estaVaciaCP(cp)) {
    TPersona p = prioritaria(cp);
    imprimirTPersona(p);
    eliminarPrioritaria(cp);
  }
  liberarCP(cp);
}
