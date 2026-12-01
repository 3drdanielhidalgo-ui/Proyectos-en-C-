#include "../include/persona.h"

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 2 //////
///////////////////////////////////

struct rep_persona {
nat id,edad;
char nombre[MAX_NOMBRE]; 
TAgendaLS agenda;
};

TPersona crearTPersona(nat id, nat edad, const char nombre[MAX_NOMBRE], TAgendaLS agenda) {
        TPersona crearpersona = new rep_persona;
        crearpersona->id = id;
        crearpersona->edad = edad;
        strcpy(crearpersona->nombre, nombre);
        crearpersona->agenda = agenda;
    return crearpersona;
}

void liberarTPersona(TPersona &persona) {
    liberarAgendaLS(persona->agenda);
    delete persona;
}

//Imprime a la persona utilizando printf e imprimeAgendaLS
void imprimirTPersona(TPersona persona) {
    printf("Persona %d: %s, %d años\n",persona->id,persona->nombre,persona->edad);
    imprimirAgendaLS(persona->agenda);
}

nat idTPersona(TPersona persona) {
    nat res = persona->id;
    return res;
}

nat edadTPersona(TPersona persona) {
    nat res = persona->edad; 
    return res;
}

char* nombreTPersona(TPersona persona) {
    char * res = persona->nombre;
    return res;
}

TAgendaLS agendaTPersona(TPersona persona) {
    TAgendaLS res = persona->agenda;
    return res;
}

void agregarEventoATPersona(TPersona &persona, TEvento evento) {
    agregarEnAgendaLS(persona->agenda,evento);
}

void posponerEventoEnTPersona(TPersona &persona, int id, nat n) {
    posponerEnAgendaLS(persona->agenda,id,n);
}

void removerEventoDeTPersona(TPersona &persona, int id) {
    removerDeAgendaLS(persona->agenda,id);
}

bool estaEnAgendaDeTPersona(TPersona persona, int id) {
    return estaEnAgendaLS(persona->agenda,id);
}

TEvento obtenerDeAgendaDeTPersona(TPersona persona, int id) {
    return obtenerDeAgendaLS(persona->agenda,id);
}

TPersona copiarTPersona(TPersona persona) {
    TPersona res = new rep_persona;
    res->id = persona->id;
    res->edad = persona->edad;
    strcpy(res->nombre,persona->nombre);
    res->agenda = copiarAgendaLS(persona->agenda);
    return res;
}

///////////////////////////////////
////// FIN CÓDIGO TAREA 2 //////
///////////////////////////////////
