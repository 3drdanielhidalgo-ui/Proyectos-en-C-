#include "../include/pilaPersona.h"
#include "../include/personasLDE.h"

struct rep_pilaPersona {
    TPersonasLDE elementos;
    nat cantidad;
};

TPilaPersona crearTPilaPersona() {
    TPilaPersona p = new rep_pilaPersona;
    p->elementos = crearTPersonasLDE();
    p->cantidad = 0;
    return p;
}

void liberarTPilaPersona(TPilaPersona &p) {
    liberarTPersonasLDE(p->elementos);
    delete p;
    p = NULL;
}

nat cantidadEnTPilaPersona(TPilaPersona p) {
    return p->cantidad;
}

void apilarEnTPilaPersona(TPilaPersona &p, TPersona persona) {
    TPersona copia = copiarTPersona(persona);
    insertarInicioDeTPersonasLDE(p->elementos, copia);
    p->cantidad++;
}

TPersona cimaDeTPilaPersona(TPilaPersona p) {
    return obtenerInicioDeTPersonasLDE(p->elementos);
}

void desapilarDeTPilaPersona(TPilaPersona &p) {
    eliminarInicioTPersonasLDE(p->elementos);
    p->cantidad--;
}
