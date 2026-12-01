#include "../include/conjuntoIds.h"

struct rep_conjuntoIds{
    nat cantMax;
    bool *presente;
    nat card;
};

TConjuntoIds crearTConjuntoIds(nat cantMax){
    TConjuntoIds c = new rep_conjuntoIds;
    c->cantMax = cantMax;
    c->presente = new bool[cantMax + 1];
    for (nat i = 0; i <= cantMax; i++) c->presente[i] = false;
    c->card = 0;
    return c;
};

bool esVacioTConjuntoIds(TConjuntoIds c){
    return c->card == 0;
};

void insertarTConjuntoIds(nat id, TConjuntoIds &c){
    if (id >= 1 && id <= c->cantMax && !c->presente[id]) {
        c->presente[id] = true;
        c->card++;
    }
};

void borrarTConjuntoIds(nat id, TConjuntoIds &c){
    if (id >= 1 && id <= c->cantMax && c->presente[id]) {
        c->presente[id] = false;
        c->card--;
    }
};

bool perteneceTConjuntoIds(nat id, TConjuntoIds c){
    if (id >= 1 && id <= c->cantMax) return c->presente[id];
    return false;
};

nat cardinalTConjuntoIds(TConjuntoIds c){
    return c->card;
};

nat cantMaxTConjuntoIds(TConjuntoIds c){
    return c->cantMax;
};

void imprimirTConjuntoIds(TConjuntoIds c){
    for (nat i = 1; i <= c->cantMax; i++) {
        if (c->presente[i]) printf("%d ", i);
    }
    printf("\n");
};

void liberarTConjuntoIds(TConjuntoIds &c){
    delete[] c->presente;
    delete c;
    c = NULL;
};

TConjuntoIds unionTConjuntoIds(TConjuntoIds c1, TConjuntoIds c2){
    TConjuntoIds res = crearTConjuntoIds(c1->cantMax);
    for (nat i = 1; i <= c1->cantMax; i++) {
        if (c1->presente[i] || c2->presente[i]) {
            res->presente[i] = true;
            res->card++;
        }
    }
    return res;
};

TConjuntoIds interseccionTConjuntoIds(TConjuntoIds c1, TConjuntoIds c2){
    TConjuntoIds res = crearTConjuntoIds(c1->cantMax);
    for (nat i = 1; i <= c1->cantMax; i++) {
        if (c1->presente[i] && c2->presente[i]) {
            res->presente[i] = true;
            res->card++;
        }
    }
    return res;
};

TConjuntoIds diferenciaTConjuntoIds(TConjuntoIds c1, TConjuntoIds c2){
    TConjuntoIds res = crearTConjuntoIds(c1->cantMax);
    for (nat i = 1; i <= c1->cantMax; i++) {
        if (c1->presente[i] && !c2->presente[i]) {
            res->presente[i] = true;
            res->card++;
        }
    }
    return res;
};
