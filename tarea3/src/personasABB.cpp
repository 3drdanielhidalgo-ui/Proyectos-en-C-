#include "../include/personasABB.h"

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 2 //////
///////////////////////////////////

struct rep_personasAbb {
    nat key;
    TPersona info;
    rep_personasAbb * left;
    rep_personasAbb * right;
};

TPersonasABB crearTPersonasABB() {
    return NULL;
}

bool esVacioTPersonasABB(TPersonasABB personasABB) {
    return personasABB == NULL;
}

void insertarTPersonasABB(TPersonasABB &personasABB, TPersona p) {
    if (personasABB == NULL){
        personasABB = new rep_personasAbb;
        personasABB->key = idTPersona(p);
        personasABB->info = p;
        personasABB->left = NULL;
        personasABB->right = NULL;
    }
    else if (idTPersona(p) < personasABB->key){
        insertarTPersonasABB(personasABB->left, p); 
    }
    else {
        insertarTPersonasABB(personasABB->right, p);
    }
}

void liberarTPersonasABB(TPersonasABB &personasABB) {
    if (personasABB == NULL) return;
    liberarTPersonasABB(personasABB->left);
    liberarTPersonasABB(personasABB->right);
    liberarTPersona(personasABB->info);
    delete personasABB;
    personasABB = NULL;
}

void imprimirTPersonasABB(TPersonasABB personasABB) {
    if (personasABB == NULL) return;
    imprimirTPersonasABB(personasABB->left);
    imprimirTPersona(personasABB->info);
    imprimirTPersonasABB(personasABB->right);
}

nat cantidadTPersonasABB(TPersonasABB personasABB) {
    if (personasABB == NULL) return 0;
    return 1 + cantidadTPersonasABB(personasABB->left) + cantidadTPersonasABB(personasABB->right);
}

TPersona maxIdPersona(TPersonasABB personasABB) {
    if (personasABB == NULL) return NULL;
    if (personasABB->right == NULL) return personasABB->info;
    return maxIdPersona(personasABB->right);
}

void removerTPersonasABB(TPersonasABB &personasABB, nat id) {
    if (personasABB == NULL) return;
    if (id < personasABB->key) {
        removerTPersonasABB(personasABB->left, id);
    } else if (id > personasABB->key) {
        removerTPersonasABB(personasABB->right, id);
    } else {/*estoy con el puntero al nodo que con key es igual al id pasado y con sus 2 subarboles nulos*/
        if (personasABB->left == NULL && personasABB->right == NULL) {
            liberarTPersona(personasABB->info);
            delete personasABB;
            personasABB = NULL;
        } else if (personasABB->left == NULL) {
            rep_personasAbb * temp = personasABB;
            personasABB = personasABB->right;
            liberarTPersona(temp->info);
            delete temp;
        } else if (personasABB->right == NULL) {
            rep_personasAbb * temp = personasABB;
            personasABB = personasABB->left;
            liberarTPersona(temp->info);
            delete temp;
        } else {
            rep_personasAbb * maxNode = personasABB->left;
            while (maxNode->right != NULL) {/*salgo de este bucle apuntando con maxNode al nodo que en su campo key tiene el valor mas grande de todo el subarbol izq del nodo a eliminar*/
                maxNode = maxNode->right;/*y lo sustituyo en el lugar donde estaba el nodo que elimine*/
            }
            liberarTPersona(personasABB->info);
            personasABB->info = copiarTPersona(maxNode->info);
            personasABB->key = idTPersona(personasABB->info);
            removerTPersonasABB(personasABB->left, idTPersona(maxNode->info));/*elimino a maxNode*/
        }
    }
}

bool estaTPersonasABB(TPersonasABB personasABB, nat id) {
    if (personasABB == NULL) return false;
    if (idTPersona(personasABB->info) == id) return true;
    if (id < personasABB->key) 
        return estaTPersonasABB(personasABB->left, id);
    else 
        return estaTPersonasABB(personasABB->right, id);
}

TPersona obtenerDeTPersonasABB(TPersonasABB personasABB, nat id) {
    if (personasABB == NULL) return NULL;
    if (idTPersona(personasABB->info) == id) return personasABB->info;
    if (id < personasABB->key) 
        return obtenerDeTPersonasABB(personasABB->left, id);
    else 
        return obtenerDeTPersonasABB(personasABB->right, id);
}

nat alturaTPersonasABB(TPersonasABB personasABB) {
    if (personasABB == NULL) return 0;
    nat altIzq = alturaTPersonasABB(personasABB->left);
    nat altDer = alturaTPersonasABB(personasABB->right);
    return 1 + (altIzq > altDer ? altIzq : altDer);
}

bool esPerfectoTPersonasABB(TPersonasABB personasABB) {
    if (personasABB == NULL) return true;
    nat alt = alturaTPersonasABB(personasABB);
    nat cant = cantidadTPersonasABB(personasABB);
    nat expected = 1;
    for (nat i = 0; i < alt - 1; i++) {
        expected = expected * 2 + 1;
    }
    return cant == expected;
}

static void insertarTodos(TPersonasABB origen, TPersonasABB &dest, nat edad) {
    if (origen == NULL) return;
    if (edadTPersona(origen->info) > edad) {
        insertarTPersonasABB(dest, copiarTPersona(origen->info));
    }
    insertarTodos(origen->left, dest, edad);
    insertarTodos(origen->right, dest, edad);
}

TPersonasABB mayoresTPersonasABB(TPersonasABB personasABB, nat edad) {
    TPersonasABB res = crearTPersonasABB();
    insertarTodos(personasABB, res, edad);
    return res;
}

static void aTPersonasLDERec(TPersonasABB personasABB, TPersonasLDE lista) {
    if (personasABB == NULL) return;
    aTPersonasLDERec(personasABB->left, lista);
    insertarTPersonasLDE(lista, copiarTPersona(personasABB->info), cantidadTPersonasLDE(lista) + 1);
    aTPersonasLDERec(personasABB->right, lista);
}

TPersonasLDE aTPersonasLDE(TPersonasABB personasABB) {
    TPersonasLDE lista = crearTPersonasLDE();
    aTPersonasLDERec(personasABB, lista);
    return lista;
}

///////////////////////////////////
////// FIN CÓDIGO TAREA 2 //////
///////////////////////////////////

///////////////////////////////////////////////////////////////////////////
/////////////  NUEVAS FUNCIONES  //////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

nat amplitudTPersonasABB(TPersonasABB t) {
    if (t == NULL) return 0;

    nat count = cantidadTPersonasABB(t);
    TPersonasABB *queue = new TPersonasABB[count];
    nat front = 0, rear = 0;
    queue[rear++] = t;

    nat maxAmplitud = 0;
    while (front < rear) {
        nat levelSize = rear - front;
        if (levelSize > maxAmplitud) maxAmplitud = levelSize;

        for (nat i = 0; i < levelSize; i++) {
            TPersonasABB curr = queue[front++];
            if (curr->left != NULL) queue[rear++] = curr->left;
            if (curr->right != NULL) queue[rear++] = curr->right;
        }
    }

    delete[] queue;
    return maxAmplitud;
}

TPilaPersona serializarTPersonasABB(TPersonasABB t) {
    TPilaPersona result = crearTPilaPersona();
    if (t == NULL) return result;

    nat count = cantidadTPersonasABB(t);
    TPersonasABB *queue = new TPersonasABB[count];
    nat front = 0, rear = 0;
    queue[rear++] = t;

    TPersona *persons = new TPersona[count];
    nat idx = 0;
    while (front < rear) {
        TPersonasABB curr = queue[front++];
        persons[idx++] = curr->info;
        if (curr->left != NULL) queue[rear++] = curr->left;
        if (curr->right != NULL) queue[rear++] = curr->right;
    }

    for (nat i = count; i > 0; i--) {
        apilarEnTPilaPersona(result, persons[i - 1]);
    }

    delete[] persons;
    delete[] queue;
    return result;
}

TPersonasABB deserializarTPersonasABB(TPilaPersona &t) {
    if (cantidadEnTPilaPersona(t) == 0) {
        liberarTPilaPersona(t);
        return NULL;
    }

    TPersona p = copiarTPersona(cimaDeTPilaPersona(t));
    desapilarDeTPilaPersona(t);
    TPersonasABB root = new rep_personasAbb;
    root->key = idTPersona(p);
    root->info = p;
    root->left = NULL;
    root->right = NULL;

    nat total = cantidadEnTPilaPersona(t) + 1;
    TPersonasABB *queue = new TPersonasABB[total];
    nat front = 0, rear = 0;
    queue[rear++] = root;

    while (cantidadEnTPilaPersona(t) > 0) {
        TPersonasABB parent = queue[front++];

        p = copiarTPersona(cimaDeTPilaPersona(t));
        desapilarDeTPilaPersona(t);
        TPersonasABB leftNode = new rep_personasAbb;
        leftNode->key = idTPersona(p);
        leftNode->info = p;
        leftNode->left = NULL;
        leftNode->right = NULL;
        parent->left = leftNode;
        queue[rear++] = leftNode;

        if (cantidadEnTPilaPersona(t) > 0) {
            p = copiarTPersona(cimaDeTPilaPersona(t));
            desapilarDeTPilaPersona(t);
            TPersonasABB rightNode = new rep_personasAbb;
            rightNode->key = idTPersona(p);
            rightNode->info = p;
            rightNode->left = NULL;
            rightNode->right = NULL;
            parent->right = rightNode;
            queue[rear++] = rightNode;
        }
    }

    delete[] queue;
    liberarTPilaPersona(t);
    return root;
}

///////////////////////////////////////////////////////////////////////////
/////////////  FIN NUEVAS FUNCIONES  //////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

