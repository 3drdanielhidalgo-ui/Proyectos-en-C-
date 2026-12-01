#include "../include/aplicaciones.h"

TPilaPersona menoresQueElResto(TPersonasLDE lista) {
    TPilaPersona temp = crearTPilaPersona();
    nat minEdad;
    bool primero = true;
    nat count = cantidadTPersonasLDE(lista);
    while (count > 0) {
        TPersona p = obtenerFinalDeTPersonasLDE(lista);
        if (primero || edadTPersona(p) < minEdad) {
            apilarEnTPilaPersona(temp, p);
            minEdad = edadTPersona(p);
            primero = false;
        }
        eliminarFinalTPersonasLDE(lista);
        count--;
    }
    TPilaPersona res = crearTPilaPersona();
    while (cantidadEnTPilaPersona(temp) > 0) {
        TPersona p = cimaDeTPilaPersona(temp);
        apilarEnTPilaPersona(res, p);
        desapilarDeTPilaPersona(temp);
    }
    liberarTPilaPersona(temp);
    return res;
}

bool sumaPares(nat k, TConjuntoIds c){
    nat max = cantMaxTConjuntoIds(c);
    for (nat i = 1; i <= max; i++) {
        if (perteneceTConjuntoIds(i, c)) {
            nat j = k - i;
            if (j >= 1 && j <= max && j != i && perteneceTConjuntoIds(j, c))
                return true;
        }
    }
    return false;
}
