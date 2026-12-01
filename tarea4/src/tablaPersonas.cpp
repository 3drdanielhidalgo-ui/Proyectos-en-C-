#include "../include/tablaPersonas.h"

struct rep_tablaPersonas {
  TPersonasLDE *buckets;
  int tamanio;
};

nat funcionDeDispersion(const char nombre[100]){
    nat res = 0;
    int i = 0;
    while(i< 100 && nombre[i] != '\0'){
        res += int(nombre[i]);
        i++;
    }
    return res;
}

TTablaPersonas crearTTablaPersonas(int max){
  TTablaPersonas t = new rep_tablaPersonas;
  t->tamanio = max;
  t->buckets = new TPersonasLDE[max];
  for (int i = 0; i < max; i++)
    t->buckets[i] = crearTPersonasLDE();
  return t;
}

void insertarPersonaEnTTablaPersonas(TTablaPersonas &tabla, TPersona persona){
  int pos = funcionDeDispersion(nombreTPersona(persona)) % tabla->tamanio;
  insertarInicioDeTPersonasLDE(tabla->buckets[pos], persona);
}


void eliminarPersonaDeTTablaPersonas(TTablaPersonas &tabla, const char nombre[100]){
  if (!perteneceATTablaPersonas(tabla, nombre)) return;
  int pos = funcionDeDispersion(nombre) % tabla->tamanio;
  eliminarPersonaConNombreTPersonasLDE(tabla->buckets[pos], nombre);
}

bool perteneceATTablaPersonas(TTablaPersonas tabla, const char nombre[100]){
  int pos = funcionDeDispersion(nombre) % tabla->tamanio;
  return estaPersonaConNombreEnTPersonasLDE(tabla->buckets[pos], nombre);
}

TPersona obtenerPersonaDeTTablaPersonas(TTablaPersonas tabla, const char nombre[100]){
  int pos = funcionDeDispersion(nombre) % tabla->tamanio;
  return obtenerPersonaConNombreTPersonasLDE(tabla->buckets[pos], nombre);
}


void liberarTTablaPersonas(TTablaPersonas &tabla){
  for (int i = 0; i < tabla->tamanio; i++)
    liberarTPersonasLDE(tabla->buckets[i]);
  delete[] tabla->buckets;
  delete tabla;
  tabla = NULL;
}


void imprimirTTablaPersonas(TTablaPersonas tabla){
  for (int i = 0; i < tabla->tamanio; i++)
    imprimirTPersonasLDE(tabla->buckets[i]);
}
