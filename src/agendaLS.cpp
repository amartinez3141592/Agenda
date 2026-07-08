#include "../include/agendaLS.h"

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 3 //////
///////////////////////////////////

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 2 //////
///////////////////////////////////

struct rep_agendaLS {
    TEvento evento;
    TAgendaLS sig;
};

TAgendaLS crearAgendaLS() {
    return NULL;
}


void agregarEnAgendaLS(TAgendaLS &agenda, TEvento evento) {
    TAgendaLS nodo = new rep_agendaLS;
    nodo->evento = evento;
    nodo->sig = NULL;

    // Caso: lista vacia o insertar al inicio
    if (agenda == NULL || compararTFechas(
        fechaTEvento(
            agenda->evento
        ), /* >= */
        fechaTEvento(
            evento
        )
    ) != -1) {

        nodo->sig = agenda;
        agenda = nodo;
        return;
    }

    // Insertar en el medio
    TAgendaLS i = agenda;
    while (i->sig != NULL && compararTFechas(
            fechaTEvento(
                i->sig->evento
            ), /* < */
            fechaTEvento(
                evento
            )
    ) == -1) {
        i = i->sig;
    }

    nodo->sig = i->sig;
    i->sig = nodo;
}


void imprimirAgendaLS(TAgendaLS agenda) {
    for(TAgendaLS i = agenda; i != NULL; i = i->sig) {
        imprimirTEvento(i->evento);
    }
}

void liberarAgendaLS(TAgendaLS &agenda) {
    while (agenda != NULL) {
        TAgendaLS aBorrar = agenda;
        agenda = agenda->sig;
        liberarTEvento(aBorrar->evento);

        delete aBorrar;
    }
}

bool esVaciaAgendaLS(TAgendaLS agenda){
    return agenda == NULL;
}

TAgendaLS copiarAgendaLS(TAgendaLS agenda){

    TAgendaLS inicio_dummy = new rep_agendaLS; // dummy
    inicio_dummy->evento = NULL;
    inicio_dummy->sig = NULL;

    TAgendaLS ref = inicio_dummy;
    TAgendaLS it_agenda = agenda;
    TAgendaLS it_copia = inicio_dummy;

    while(it_agenda != NULL) {
        it_copia->sig = new rep_agendaLS;
        it_copia->sig->evento = copiarTEvento(it_agenda->evento);
        it_copia = it_copia->sig;
        it_agenda = it_agenda->sig;
    }
    it_copia->sig = NULL;

    ref = ref->sig;
    delete inicio_dummy;
    inicio_dummy=NULL;
    return ref;

}


bool estaEnAgendaLS(TAgendaLS agenda, int id) {
    bool esta = false;
    TAgendaLS i = agenda;

    while(i != NULL && !esta) {
        if (idTEvento(i->evento) == id) {
            esta = true;
        }
        i = i->sig;
    }

    return esta;
}

TEvento obtenerDeAgendaLS(TAgendaLS agenda, int id) {
    TEvento e = NULL;
    TAgendaLS i = agenda;
    while(i != NULL && e == NULL) {
        if(idTEvento(i->evento) == id) {
            e = i->evento;
        }
        i = i->sig;
    }
    return e;
}

void insertarOrdenado(TAgendaLS &agenda, TAgendaLS nuevo) {
    if (agenda == NULL ||
        compararTFechas(
            fechaTEvento(
                nuevo->evento
            ),
            /* < */
            fechaTEvento(
                agenda->evento
            )
        ) == -1) {

        nuevo->sig = agenda;
        agenda = nuevo;
        return;
    }

    TAgendaLS actual = agenda;

    while (actual->sig != NULL &&
        compararTFechas(
            fechaTEvento(
                actual->sig->evento
            ),
            /* < */
            fechaTEvento(
                nuevo->evento
            )
        ) == -1
    ) {
        actual = actual->sig;
    }

    nuevo->sig = actual->sig;
    actual->sig = nuevo;
}

void posponerEnAgendaLS(TAgendaLS &agenda, int id, nat n) {
    if (agenda != NULL) {    
        TAgendaLS anterior = NULL;
        TAgendaLS actual = agenda;

        while (actual != NULL && idTEvento(actual->evento) != id) {
            anterior = actual;
            actual = actual->sig;
        }

        if (actual != NULL) {

            if (anterior == NULL) {
                agenda = actual->sig;
            } else {
                anterior->sig = actual->sig;
            }

            actual->sig = NULL;

            posponerTEvento(actual->evento, n);

            insertarOrdenado(agenda, actual);
        }
    }
}

void imprimirEventosFechaLS(TAgendaLS agenda, TFecha fecha) {
    for(TAgendaLS i = agenda; i!= NULL; i = i->sig) {
        if(
            compararTFechas(
                fechaTEvento(
                    i->evento
                ), /* == */
                fecha
            ) == 0
        ) {
            imprimirTEvento(i->evento);
        }
    }
}

bool hayEventosFechaLS(TAgendaLS agenda, TFecha fecha) {
    bool existe= false;
    for(TAgendaLS i = agenda; i!= NULL && !existe; i = i->sig) {
        if(
            compararTFechas(
                fechaTEvento(
                    i->evento
                ),
                /* == */
                fecha
            ) == 0
        ) {
            existe = true;
        }
    }
    return existe;
}

void removerDeAgendaLS(TAgendaLS &agenda, int id) {
    TAgendaLS anterior = NULL;
    TAgendaLS actual = agenda;

    while (actual != NULL && idTEvento(actual->evento) != id) {
        anterior = actual;
        actual = actual->sig;
    }
    
    if (actual != NULL) {
        if (anterior == NULL) {
            agenda = agenda->sig;
        } else {
            anterior->sig = actual->sig;
        }
        actual->sig = NULL;
        liberarAgendaLS(actual);
    }
}

///////////////////////////////////
////// FIN CÓDIGO TAREA 2 //////
///////////////////////////////////

///////////////////////////////////
////// FIN CÓDIGO TAREA 3 //////
///////////////////////////////////

///////////////////////////////////////////////////////////////////////////
/////////////  NUEVAS FUNCIONES  //////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////

TEvento primerEventoAgendaLS(TAgendaLS agenda){
    return agenda->evento;
}

///////////////////////////////////////////////////////////////////////////
/////////////  FIN NUEVAS FUNCIONES  //////////////////////////////////////
///////////////////////////////////////////////////////////////////////////