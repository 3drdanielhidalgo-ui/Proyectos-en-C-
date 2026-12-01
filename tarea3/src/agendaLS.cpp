#include "../include/agendaLS.h"

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 2 //////
///////////////////////////////////

struct rep_agendaLS {
      TEvento evento;
      rep_agendaLS * sig;  
};

TAgendaLS crearAgendaLS() {
    return NULL;
}

void agregarEnAgendaLS(TAgendaLS &agenda, TEvento evento) {
    if (agenda == NULL) {
        agenda = new rep_agendaLS;
        agenda->evento = evento;
        agenda->sig = NULL;
    } else {
        TAgendaLS p = agenda;
        while ((compararTFechas(fechaTEvento(evento), fechaTEvento(p->evento)) == 1) && p->sig != NULL)
            p = p->sig;
        
        TAgendaLS nuevo = new rep_agendaLS;
        if (compararTFechas(fechaTEvento(evento), fechaTEvento(p->evento)) == 1) {
            nuevo->evento = evento;
            nuevo->sig = p->sig;
            p->sig = nuevo;
        } else {
            nuevo->evento = p->evento;
            nuevo->sig = p->sig;
            p->evento = evento;
            p->sig = nuevo;
        }
    }
}


void imprimirAgendaLS(TAgendaLS agenda) {
     while (agenda != NULL){
        imprimirTEvento(agenda->evento);
        agenda = agenda->sig;
    };  
}

void liberarAgendaLS(TAgendaLS &agenda) {
     while (agenda != NULL){
        TAgendaLS p = agenda;
        liberarTEvento(agenda->evento);
        agenda = agenda->sig;
        delete p;
        p = NULL;
        /*p = agenda;*/
    };        
}

bool esVaciaAgendaLS(TAgendaLS agenda){
    bool res = false; 
    if (agenda == NULL){
        res = true;
    } 
    return res;
}

TAgendaLS copiarAgendaLS(TAgendaLS agenda){
    TAgendaLS copia = NULL;
    TAgendaLS p = NULL;
    if (agenda != NULL){
        copia = new rep_agendaLS;
        copia->evento = copiarTEvento(agenda->evento);
        p = copia;
        agenda = agenda->sig;
    }
    while (agenda != NULL){
        p->sig = new rep_agendaLS;
        p = p->sig;
        p->evento = copiarTEvento(agenda->evento);
        agenda = agenda->sig; 
    }
    if (p != NULL)
        p->sig = NULL;
    return copia;
}


bool estaEnAgendaLS(TAgendaLS agenda, int id) {
    while (agenda != NULL && idTEvento(agenda->evento) != id)  
        agenda = agenda->sig;
    return agenda != NULL;
}

TEvento obtenerDeAgendaLS(TAgendaLS agenda, int id) {
    while (agenda != NULL && idTEvento(agenda->evento) != id) 
        agenda = agenda->sig;
    return agenda->evento;
}

void posponerEnAgendaLS(TAgendaLS &agenda, int id, nat n) {
    TAgendaLS p = agenda;
    /*Encuentro el nodo con el identificador*/
    while (id != idTEvento(p->evento))
        p = p->sig;
    posponerTEvento(p->evento,n);
    TEvento ev = p->evento;/*Guardo la informacion del evento en ev*/
    /*bucle para correr los eventos y organizar la lista */
    while (p->sig != NULL && (compararTFechas(fechaTEvento(ev),fechaTEvento(p->sig->evento)) == 1)){
        p->evento = p->sig->evento;
        p = p->sig;
    };
    p->evento = ev;    

}

void imprimirEventosFechaLS(TAgendaLS agenda, TFecha fecha) {
        while (agenda != NULL && compararTFechas(fecha,fechaTEvento(agenda->evento)) != 0)
            agenda = agenda->sig;
        while (agenda != NULL && compararTFechas(fecha,fechaTEvento(agenda->evento)) == 0) {
            imprimirTEvento(agenda->evento);
            agenda = agenda->sig;
        };
}

bool hayEventosFechaLS(TAgendaLS agenda, TFecha fecha) {
    while (agenda != NULL && compararTFechas(fecha,fechaTEvento(agenda->evento)) != 0)
        agenda = agenda->sig;
    return agenda != NULL;
}

void removerDeAgendaLS(TAgendaLS &agenda, int id) {
    if (agenda == NULL) return;

    if (idTEvento(agenda->evento) == id) {
        TAgendaLS aBorrar = agenda;
        agenda = agenda->sig;
        liberarTEvento(aBorrar->evento);
        delete aBorrar;
        aBorrar = NULL;
        return;
    };

    TAgendaLS p = agenda;
    while (p->sig != NULL && idTEvento(p->sig->evento) != id) {
        p = p->sig;
    };

    if (p->sig != NULL) {
        TAgendaLS aBorrar = p->sig;
        p->sig = aBorrar->sig;
        liberarTEvento(aBorrar->evento);
        delete aBorrar;
        aBorrar = NULL;
    };
}

///////////////////////////////////
////// FIN CÓDIGO TAREA 2 //////
///////////////////////////////////