#include "../include/colaPersonasABB.h"

struct nodoCola {
    TPersonasABB arbol;
    nodoCola *sig;
};

struct rep_colaPersonasABB {
    nodoCola *frente;
    nodoCola *final;
    nat cantidad;
};

TColaPersonasABB crearTColaPersonasABB() {
    TColaPersonasABB c = new rep_colaPersonasABB;
    c->frente = NULL;
    c->final = NULL;
    c->cantidad = 0;
    return c;
}

void liberarTColaPersonasABB(TColaPersonasABB &c) {
    nodoCola *actual = c->frente;
    while (actual != NULL) {
        nodoCola *sig = actual->sig;
        delete actual;
        actual = sig;
    }
    delete c;
    c = NULL;
}

nat cantidadEnTColaPersonasABB(TColaPersonasABB c) {
    return c->cantidad;
}

void encolarEnTColaPersonasABB(TPersonasABB t, TColaPersonasABB &c) {
    nodoCola *nuevo = new nodoCola;
    nuevo->arbol = t;
    nuevo->sig = NULL;
    if (c->final == NULL) {
        c->frente = nuevo;
        c->final = nuevo;
    } else {
        c->final->sig = nuevo;
        c->final = nuevo;
    }
    c->cantidad++;
}

TPersonasABB frenteDeTColaPersonasABB(TColaPersonasABB c) {
    return c->frente->arbol;
}

void desencolarDeTColaPersonasABB(TColaPersonasABB &c) {
    nodoCola *temp = c->frente;
    c->frente = c->frente->sig;
    if (c->frente == NULL) {
        c->final = NULL;
    }
    delete temp;
    c->cantidad--;
}
