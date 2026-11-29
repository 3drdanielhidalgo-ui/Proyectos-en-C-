#include "../include/agenda.h"

struct rep_agenda {
    /************ Parte 5.1 ************/
    /*Escriba el código a continuación */
    TEvento arr_agenda[MAX_EVENTOS]; 
    int tope;   
    /****** Fin de parte Parte 5.1 *****/
};

TAgenda crearTAgenda() {
    TAgenda nuevaAgenda = NULL;
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    nuevaAgenda = new rep_agenda;
    nuevaAgenda->tope = 0;
    /****** Fin de parte Parte 5.2 *****/
    return nuevaAgenda;
}

void agregarEnAgenda(TAgenda &agenda, TEvento evento) {
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    if (agenda == NULL || evento == NULL) {
        return; 
    }
    
    if(agenda->tope < MAX_EVENTOS){/*puedo insertar elementos*/
       int i=0;
       /*busco el lugar donde va a ser insertado el evento segun su fecha*/
       while(i <= agenda->tope - 1 && compararTFechas(fechaTEvento(agenda->arr_agenda[i]),fechaTEvento(evento)) == -1)
            /*if(compararTFechas(fechaTEvento(agenda->arr_agenda[i]),fechaTEvento(evento))==-1)*/
               i+=1;
        for(int j = agenda->tope;j>i;j--)
            agenda->arr_agenda[j] = agenda->arr_agenda[j-1];
        agenda->arr_agenda[i]= evento;
        agenda->tope += 1;
    }
    /****** Fin de parte Parte 5.2 *****/
}

void liberarTAgenda(TAgenda &agenda) {
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    if (agenda->tope > 0){
        for(int i = 0;i<agenda->tope;i++)
            liberarTEvento(agenda->arr_agenda[i]);
    };    
    delete agenda;
    agenda = NULL;
    /****** Fin de parte Parte 5.2 *****/
}

void imprimirTAgenda(TAgenda agenda) {
    /************ Parte 5.2 ************/
    /*Escriba el código a continuación */
    if (agenda->tope > 0){
        for(int i = 0;i<agenda->tope;i++)
            imprimirTEvento(agenda->arr_agenda[i]);
    }
    /****** Fin de parte Parte 5.2 *****/
}

bool estaEnAgenda(TAgenda agenda, int id) {
    bool res = false;
    /************ Parte 5.4 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while (i<agenda->tope && idTEvento(agenda->arr_agenda[i])!= id){
        i++;
    }
    res = i <= agenda->tope - 1;
    return res;
}

TEvento obtenerDeAgenda(TAgenda agenda, int id) {
    TEvento res = NULL;
    /************ Parte 5.5 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while ((idTEvento(agenda->arr_agenda[i]) != id))
       i++; 
    res = agenda->arr_agenda[i];
    /****** Fin de parte Parte 5.5 *****/
    return res;
}

void posponerEnAgenda(TAgenda &agenda, int id, nat n) {
    /************ Parte 5.5 ************/
    /*Escriba el código a continuación */
    int i = 0;
    while (i<agenda->tope && idTEvento(agenda->arr_agenda[i])!= id)
          i++;  
    TEvento aux = agenda->arr_agenda[i];
    posponerTEvento(agenda->arr_agenda[i],n);
    
    int k=i+1;/*variable k para moverme por las celdas del arr_agenda a partir de la posicion i+1 para comparar las fechas de los eventos q estaban despues de agenda->arr_agenda[i] y saber donde ubicar el evento q estaba en agenda->arr_agenda[i]*/
    int j=i;/* variable para saber en(q celda) donde es que debo ubicar el evento en el arreglo luego de posponerlo*/
    /* bucle que busca la nueva celda donde insertar el evento que estaba en agenda->arr_agenda[i] dicha celda sera igual a j*/
    while (k<= agenda->tope-1 && compararTFechas(fechaTEvento(agenda->arr_agenda[k]),fechaTEvento(agenda->arr_agenda[i]))== -1){
            k++;
            j++;
    };    
    
    while(i<=j){
          agenda->arr_agenda[i] = agenda->arr_agenda[i+1];
          i++;   
    };        
    agenda->arr_agenda[j]= aux;
}

void imprimirEventosFecha(TAgenda agenda, TFecha fecha) {
    /************ Parte 5.7 ************/
    /*Escriba el código a continuación */
    int i = 0;
    /*while para buscar un elemento si existe dentro del arreglo que coincide con fecha*/
    while (compararTFechas(fechaTEvento(agenda->arr_agenda[i]),fecha) != 0 && i<= agenda->tope-1)
           i++; 
    /*Verifico si hay elementos que coincidan con fecha y los imprimo*/
    if (i<=agenda->tope-1){
        while (compararTFechas(fechaTEvento(agenda->arr_agenda[i]),fecha)==0){
               imprimirTEvento(agenda->arr_agenda[i]);      
               i++; 
        };    
    };
};

bool hayEventosFecha(TAgenda agenda, TFecha fecha) {
    bool res = false;

    int inf,sup,medio;
    inf = 0;
    sup = agenda->tope - 1;
    medio = (sup + inf) / 2;
    while (compararTFechas(fechaTEvento(agenda->arr_agenda[medio]),fecha)!= 0 && inf <= sup){
           if (compararTFechas(fechaTEvento(agenda->arr_agenda[medio]),fecha) == -1){  
              inf = medio + 1;     
            }     
            else{
              sup = medio - 1;
            };
    medio = (sup + inf) / 2;
    };
    res = inf<= sup;
    return res;
}

void removerDeAgenda(TAgenda &agenda, int id) {
    if (agenda == NULL || agenda->tope == 0)
        return;
        
    int i = 0;
    while (i < agenda->tope && idTEvento(agenda->arr_agenda[i]) != id)
        i++;
    
    if (i == agenda->tope)
        return; // No se encontró el evento
    
    liberarTEvento(agenda->arr_agenda[i]);
    
    for (int j = i; j < agenda->tope - 1; j++)
        agenda->arr_agenda[j] = agenda->arr_agenda[j + 1];
    
    agenda->tope--;
}





