#include "../include/evento.h"

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 3 //////
///////////////////////////////////

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 2 //////
///////////////////////////////////

struct rep_evento {
    /************ Parte 4.1 ************/
    /*Escriba el código a continuación */
	int id;
	char descripcion[MAX_DESCRIPCION];
	TFecha fecha;
    /****** Fin de parte Parte 4.1 *****/
};

TEvento crearTEvento(int id, const char descripcion[MAX_DESCRIPCION], TFecha fecha) {
    TEvento nuevoEvento = NULL;
    /************ Parte 4.2 ************/
    /*Escriba el código a continuación */
	nuevoEvento = new rep_evento;
	nuevoEvento->id = id;
    strncpy(nuevoEvento->descripcion, descripcion, MAX_DESCRIPCION);
    nuevoEvento->fecha = fecha;
    /****** Fin de parte Parte 4.2 *****/
    return nuevoEvento;
}

void imprimirTEvento(TEvento evento) {
    /************ Parte 4.3 ************/
    /*Escriba el código a continuación */
	printf("Evento %d: %s\n", evento->id, evento->descripcion);
	printf("Fecha: ");
    imprimirTFecha(evento->fecha);
    /****** Fin de parte Parte 4.3 *****/
}

void liberarTEvento(TEvento &evento) {
    /************ Parte 4.4 ************/
    /*Escriba el código a continuación */
    if (evento == NULL) return;
    liberarTFecha(evento->fecha);
	delete evento;
	evento = NULL;
    /****** Fin de parte Parte 4.4 *****/
}

int idTEvento(TEvento evento) {
    int res = 0;
    /************ Parte 4.4 ************/
    /*Escriba el código a continuación */
	res = evento->id;
    /****** Fin de parte Parte 4.4 *****/
    return res;
}

TFecha fechaTEvento(TEvento evento) {
    TFecha fecha = NULL;
    /************ Parte 4.4 ************/
    /*Escriba el código a continuación */
	fecha = evento->fecha;
    /****** Fin de parte Parte 4.4 *****/
    return fecha;
}

void posponerTEvento(TEvento &evento, int dias) {
    /************ Parte 4.5 ************/
    /*Escriba el código a continuación */
    TFecha f = fechaTEvento(evento);
    aumentarTFecha(f, (nat) dias);
    /****** Fin de parte Parte 4.5 *****/
}

TEvento copiarTEvento(TEvento evento) {
    TEvento n_evento = new rep_evento;
    n_evento->id = evento->id;
    strncpy(n_evento->descripcion, evento->descripcion, MAX_DESCRIPCION);
    n_evento->fecha = copiarTFecha(evento->fecha);
    return n_evento;
}

/////////////////////////////////
////// FIN CÓDIGO TAREA 2 //////
/////////////////////////////////


/////////////////////////////////
////// FIN CÓDIGO TAREA 3 //////
/////////////////////////////////
