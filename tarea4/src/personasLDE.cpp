#include "../include/personasLDE.h"
#include <string.h>

struct rep_persona_aux{
    TPersona persona;
    rep_persona_aux * sig;
    rep_persona_aux *  ant;
};

struct rep_personasLDE {
    rep_persona_aux * inicio;
    rep_persona_aux * final;
};


TPersonasLDE crearTPersonasLDE(){
    TPersonasLDE nueva = new rep_personasLDE;
    nueva->inicio = NULL;
    nueva->final = NULL;
    return nueva;
}

void insertarTPersonasLDE(TPersonasLDE &personas, TPersona persona, nat pos){
    if (personas->inicio == NULL) {
        rep_persona_aux * nuevo = new rep_persona_aux;
        nuevo->persona = persona;
        nuevo->sig = NULL;
        nuevo->ant = NULL;
        personas->inicio = nuevo;
        personas->final = nuevo;
    } else if (pos == 1) {
        rep_persona_aux * nuevo = new rep_persona_aux;
        nuevo->persona = persona;
        nuevo->sig = personas->inicio;
        nuevo->ant = NULL;
        personas->inicio->ant = nuevo;
        personas->inicio = nuevo;
    } else {
        rep_persona_aux * p = personas->inicio;
        nat lugar = 1;
        while (p->sig != NULL && pos > lugar + 1) {
            p = p->sig;
            lugar++;
        }
        rep_persona_aux * nuevo = new rep_persona_aux;
        nuevo->persona = persona;
        nuevo->sig = p->sig;
        nuevo->ant = p;
        if (p->sig != NULL) {
            p->sig->ant = nuevo;
        } else {
            personas->final = nuevo;
        }
        p->sig = nuevo;
    }
}


void liberarTPersonasLDE(TPersonasLDE &personasLDE){
    if (personasLDE == NULL) return;
    
    rep_persona_aux * p = personasLDE->inicio;
    while (p != NULL) {
        rep_persona_aux * sig = p->sig;
        liberarTPersona(p->persona);
        delete p;
        p = sig;
    }
    delete personasLDE;
    personasLDE = NULL;
}

void imprimirTPersonasLDE(TPersonasLDE personas){
    rep_persona_aux * p = personas->inicio;
    while (p != NULL){
        imprimirTPersona(p->persona);
        p = p->sig;
    };
}

nat cantidadTPersonasLDE(TPersonasLDE personas){
    nat cont = 0;
    rep_persona_aux * p = personas->inicio;
    while (p != NULL){
        cont++;
        p = p->sig;
    }
    return cont;
}

void eliminarInicioTPersonasLDE(TPersonasLDE &personas){
    if (personas->inicio == NULL) return;
    rep_persona_aux * p = personas->inicio;
    personas->inicio = personas->inicio->sig;
    if (personas->inicio != NULL) {
        personas->inicio->ant = NULL;
    } else {
        personas->final = NULL;
    }
    liberarTPersona(p->persona);
    delete p;
}

void eliminarFinalTPersonasLDE(TPersonasLDE &personas){
    if (personas->final == NULL) return;
    rep_persona_aux * p = personas->final;
    personas->final = personas->final->ant;
    if (personas->final != NULL) {
        personas->final->sig = NULL;
    } else {
        personas->inicio = NULL;
    }
    liberarTPersona(p->persona);
    delete p;
}

bool estaEnTPersonasLDE(TPersonasLDE personas, nat id){
    if (personas == NULL || personas->inicio == NULL) return false;
    rep_persona_aux * p = personas->inicio;
    while (p != NULL && idTPersona(p->persona) != id)
        p = p->sig;
    return p != NULL;
}

TPersona obtenerDeTPersonasLDE(TPersonasLDE personas, nat id){
    if (personas == NULL || personas->inicio == NULL) return NULL;
    rep_persona_aux * p = personas->inicio;
    while (p != NULL && idTPersona(p->persona) != id)
        p = p->sig;
    return p != NULL ? p->persona : NULL;
}

TPersonasLDE concatenarTPersonasLDE(TPersonasLDE personas1, TPersonasLDE personas2){
    if (personas1 == NULL) {
        return personas2;
    }
    if (personas2 == NULL) {
        return personas1;
    }
    if (personas1->inicio == NULL && personas2->inicio == NULL) {
        delete personas1;
        delete personas2;
        TPersonasLDE res = new rep_personasLDE;
        res->inicio = NULL;
        res->final = NULL;
        return res;
    }
    if (personas1->inicio == NULL) {
        delete personas1;
        return personas2;
    }
    if (personas2->inicio == NULL) {
        delete personas2;
        return personas1;
    }
    
    personas1->final->sig = personas2->inicio;
    personas2->inicio->ant = personas1->final;
    
    TPersonasLDE res = new rep_personasLDE;
    res->inicio = personas1->inicio;
    res->final = personas2->final;
    
    delete personas1;
    delete personas2;
    
    return res;
}


void insertarInicioDeTPersonasLDE(TPersonasLDE &personas, TPersona persona){
    insertarTPersonasLDE(personas, persona, 1);
}

void insertarFinalDeTPersonasLDE(TPersonasLDE &personas, TPersona persona){
    insertarTPersonasLDE(personas, persona, cantidadTPersonasLDE(personas) + 1);
}

TPersona obtenerInicioDeTPersonasLDE(TPersonasLDE personas){
    return personas->inicio->persona;
}

TPersona obtenerFinalDeTPersonasLDE(TPersonasLDE personas){
    return personas->final->persona;
}

void eliminarPersonaConNombreTPersonasLDE(TPersonasLDE &personas, const char nombre[100]){
    rep_persona_aux * p = personas->inicio;
    while (p != NULL && strcmp(nombreTPersona(p->persona), nombre) != 0)
        p = p->sig;
    if (p == NULL) return;
    if (p->ant != NULL)
        p->ant->sig = p->sig;
    else
        personas->inicio = p->sig;
    if (p->sig != NULL)
        p->sig->ant = p->ant;
    else
        personas->final = p->ant;
    liberarTPersona(p->persona);
    delete p;
}

bool estaPersonaConNombreEnTPersonasLDE(TPersonasLDE personas, const char nombre[100]){
    rep_persona_aux * p = personas->inicio;
    while (p != NULL && strcmp(nombreTPersona(p->persona), nombre) != 0)
        p = p->sig;
    return p != NULL;
}

TPersona obtenerPersonaConNombreTPersonasLDE(TPersonasLDE personas, const char nombre[100]){
    rep_persona_aux * p = personas->inicio;
    while (p != NULL && strcmp(nombreTPersona(p->persona), nombre) != 0)
        p = p->sig;
    return p->persona;
}
