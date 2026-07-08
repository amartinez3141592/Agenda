#include "../include/personasLDE.h"

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 3 //////
///////////////////////////////////

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 2 //////
///////////////////////////////////

typedef struct nodo *TNodoLDE;
struct nodo {
    TPersona persona;
    TNodoLDE anterior;
    TNodoLDE siguiente;
};

struct rep_personasLDE {
    TNodoLDE cabeza;
    nat cantidad;
    TNodoLDE cola;
};

// inserta un nodo antes del nodo persona
TNodoLDE agregarNodoAuxiliarAntesDeNodoEnPersonas(TNodoLDE &persona, TPersonasLDE &personas) {
    TNodoLDE dummy = new nodo;
    personas->cantidad++;

    dummy->persona = NULL;

    if (personas->cabeza == persona) {
        dummy->anterior = NULL;
        dummy->siguiente = persona;
        if (personas->cabeza != NULL) {
            personas->cabeza->anterior =dummy;
            personas->cabeza = dummy;
        } else {
            personas->cabeza = dummy;
            personas->cola = dummy;
        }
    } else {
        dummy->siguiente = persona;
        dummy->anterior = persona->anterior;

        if(dummy->anterior) dummy->anterior->siguiente = dummy;
        if(dummy->siguiente) dummy->siguiente->anterior = dummy;
    }

    return dummy;
}

TPersonasLDE crearTPersonasLDE(){
    TPersonasLDE p = new rep_personasLDE;

    p->cabeza = NULL;
    p->cantidad = 0;
    p->cola = NULL;

    return p;
}

void liberarNodo(TNodoLDE persona, TPersonasLDE personas) {
    // evita el nodo vacio y casos borde
    if(persona == NULL || personas->cabeza == NULL ||
        personas->cola == NULL) return;

    personas->cantidad--;

    if (personas->cabeza == personas->cola) {
        personas->cabeza = NULL;
        personas->cola = NULL;
    } else if (personas->cabeza == persona) {
        personas->cabeza = persona->siguiente;
        if (persona->siguiente != NULL) {
            persona->siguiente->anterior = NULL;
        }
    } else if (personas->cola == persona) {
        personas->cola = persona->anterior;
        if(persona->anterior != NULL)
            persona->anterior->siguiente = NULL;
    } else { // situacion no borde
        if (persona->anterior != NULL) {
            persona->anterior->siguiente = persona->siguiente;
        }
        if (persona->siguiente != NULL) {
            persona->siguiente->anterior = persona->anterior;
        }
    }

    if (persona->persona != NULL) {
        liberarTPersona(persona->persona);
    }

    delete persona;

}

void insertarTPersonasLDE(TPersonasLDE &personas, TPersona persona, nat pos){
    agregarNodoAuxiliarAntesDeNodoEnPersonas(personas->cabeza, personas);


    TNodoLDE actual = personas->cabeza;
    // termina en cero porque hay un nod
    while(actual->siguiente != NULL && pos > 1) {
        actual = actual->siguiente;
        pos--;
    }

    if (actual->siguiente != NULL) {
        TNodoLDE nuevoNodo = agregarNodoAuxiliarAntesDeNodoEnPersonas(
            actual->siguiente,
            personas); // creo el nodo
        nuevoNodo->persona = persona; // guardo a la persona en ese nodo

    } else {
        personas->cantidad++;

        // estoy en el ulitmo nodo
        actual->siguiente = new nodo; // creo la memoria para ese nodo en la lista
        actual->siguiente->anterior = actual; // le asigno el anterior al ultimo nodo
        actual->siguiente->siguiente = NULL; // le asigno el NULL al siguiente del ultimo nodo
        actual->siguiente->persona = persona;
        personas->cola = actual->siguiente;
    }

    // me libero del nodo dummy que use para evitar listas vacias al principio del procedimiento

    liberarNodo(personas->cabeza, personas);
    //    actual = NULL;
}

void liberarTPersonasLDE(TPersonasLDE &personasLDE){
    if(personasLDE == NULL) return;
    TNodoLDE persona = personasLDE->cabeza;
    while (persona != NULL) {
        TNodoLDE anterior = persona;
        persona = persona->siguiente;
        liberarNodo(anterior, personasLDE);
    }

    personasLDE->cabeza = NULL;
    personasLDE->cola= NULL;
    delete personasLDE;
    personasLDE=NULL;
}

void imprimirTPersonasLDE(TPersonasLDE personas){
    TNodoLDE nodo = personas->cabeza;
    while(nodo != NULL) {
        imprimirTPersona(nodo->persona);
        nodo = nodo->siguiente;
    }
}

nat cantidadTPersonasLDE(TPersonasLDE personas){
    return personas->cantidad;
}

void eliminarInicioTPersonasLDE(TPersonasLDE &personas){
    liberarNodo(personas->cabeza, personas);
}

void eliminarFinalTPersonasLDE(TPersonasLDE &personas){
    liberarNodo(personas->cola, personas);
}

bool estaEnTPersonasLDE(TPersonasLDE personas, nat id){
    bool esta = false;
    TNodoLDE nodo = personas->cabeza;

    while(!esta && nodo != NULL) {
        esta = idTPersona(nodo->persona) == id;
        nodo = nodo->siguiente;
    }
    return esta;
}

TPersona obtenerDeTPersonasLDE(TPersonasLDE personas, nat id){
    TPersona p = NULL;
    TNodoLDE nodo = personas->cabeza;

    while(p == NULL && nodo != NULL) {
        if(idTPersona(nodo->persona) == id) {
            p = nodo->persona;
        }
        nodo = nodo->siguiente;
    }
    return p;
}

TPersonasLDE concatenarTPersonasLDE(TPersonasLDE personas1, TPersonasLDE personas2){
    
    if(personas1->cola == NULL) {
        delete personas1;
	    personas1 = NULL;
        
        return personas2;
    } else {
        personas2->cantidad += personas1->cantidad;

        personas1->cola->siguiente = personas2->cabeza;
        if (personas2->cabeza != NULL) {
            personas2->cabeza->anterior = personas1->cola;
            personas1->cola = personas2->cola;
        }

        delete personas2;
        personas2 =NULL;

        return personas1;
    }
}

///////////////////////////////////
////// FIN CÓDIGO TAREA 2 //////
///////////////////////////////////

///////////////////////////////////////////////////////////////////////////
/////////////  NUEVAS FUNCIONES  //////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

void insertarInicioDeTPersonasLDE(TPersonasLDE &personas, TPersona persona){
    insertarTPersonasLDE(personas, persona, 1);
}

void insertarFinalDeTPersonasLDE(TPersonasLDE &personas, TPersona persona){
    personas->cantidad++;
    if(personas->cola == NULL) {        
        personas->cola = new nodo;
        personas->cola->persona = persona;
        personas->cola->siguiente = NULL;
        personas->cola->anterior = NULL;
        
        personas->cabeza = personas->cola;
    } else {
        personas->cola->siguiente = new nodo;
        personas->cola->siguiente->persona = persona;
        personas->cola->siguiente->siguiente = NULL;
        personas->cola->siguiente->anterior = personas->cola;
        personas->cola = personas->cola->siguiente;
        
    }
}

TPersona obtenerInicioDeTPersonasLDE(TPersonasLDE personas){
    return personas->cabeza->persona;
}

TPersona obtenerFinalDeTPersonasLDE(TPersonasLDE personas){
    return personas->cola->persona;
}

///////////////////////////////////////////////////////////////////////////
/////////////  FIN NUEVAS FUNCIONES  //////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

///////////////////////////////////
////// FIN CÓDIGO TAREA 3 //////
///////////////////////////////////

///////////////////////////////////////////////////////////////////////////
/////////////  NUEVAS FUNCIONES  //////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

void eliminarPersonaConNombreTPersonasLDE(TPersonasLDE &personas, const char nombre[100]) {
    TNodoLDE nodo = personas->cabeza;
    //    while(nodo != NULL && nombreTPersona(nodo->persona) != nombre)

    while(nodo != NULL && strncmp(nombreTPersona(nodo->persona),nombre,100) != 0)
        nodo = nodo->siguiente;


    if( nodo != NULL) liberarNodo(nodo, personas);
}

bool estaPersonaConNombreEnTPersonasLDE(TPersonasLDE personas, const char nombre[100]){
    TNodoLDE nodo = personas->cabeza;
     
    while(nodo != NULL && strncmp(nombreTPersona(nodo->persona),nombre, 100) != 0)
        nodo = nodo->siguiente;
    
    return nodo != NULL;
}

TPersona obtenerPersonaConNombreTPersonasLDE(TPersonasLDE personas, const char nombre[100]){
    if (personas->cabeza == NULL) return NULL;

    TNodoLDE nodo = personas->cabeza;

    //    while(nodo != NULL && nombreTPersona(nodo->persona) != nombre)

    while(nodo != NULL && strncmp(nombreTPersona(nodo->persona),nombre,100) != 0)
        nodo = nodo->siguiente;
    
    return nodo->persona;
}

///////////////////////////////////////////////////////////////////////////
/////////////  FIN NUEVAS FUNCIONES  //////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

