#include "../include/colaDePrioridadPersona.h"
#include "../include/utils.h"
#include "../include/evento.h"

struct rep_colaDePrioridadPersona {
  TPersona* heap;
  nat tope;
  nat cota;
  nat* id_a_posicion;
  bool prioritarioFechaMenor;

};

void filtradoDescendente(nat pos, TColaDePrioridadPersona &cp);
void filtradoAscendente(nat pos, TColaDePrioridadPersona &cp);
TFecha obtenerFechaPrioridad(TPersona persona);


TColaDePrioridadPersona crearCP(nat N) {
  TColaDePrioridadPersona c = new rep_colaDePrioridadPersona;
  c->heap = new TPersona[N+1];
  c->id_a_posicion = new nat[N+1];
  c->cota = N;
  c->tope = 0;
  c->prioritarioFechaMenor = true;
  
  for(nat i = 0; i<= N; i++) {
    c->heap[i] = NULL;
    c->id_a_posicion[i] = 0;
  }
  return c;
}

void invertirPrioridad(TColaDePrioridadPersona &cp) {
  nat pos = cp->tope;
  cp->prioritarioFechaMenor = !cp->prioritarioFechaMenor;
  while (pos > 1) {
    filtradoAscendente(pos, cp);
    pos--;
  }
}

void liberarCP(TColaDePrioridadPersona &cp) {
  for(nat i =0; i <= cp->cota; i++){
    if (cp->heap[i] != NULL) {
      liberarTPersona(cp->heap[i]);
    }

    cp->id_a_posicion[i] = 0;
  }
  delete[] cp->id_a_posicion;
  cp->id_a_posicion = NULL;
  
  delete[] cp->heap;
  cp->heap = NULL;
  
  delete cp;
  cp=NULL;

}

void insertarEnCP(TPersona persona, TColaDePrioridadPersona &cp) {
  if (cp->tope < cp->cota) {
    cp->tope ++;
    cp->heap[cp->tope] = persona;
    cp->id_a_posicion[idTPersona(persona)] = cp->tope;
    filtradoAscendente(cp->tope, cp);
  }
}

bool estaVaciaCP(TColaDePrioridadPersona cp) {
  return cp->tope == 0;
}

TPersona prioritaria(TColaDePrioridadPersona cp) {
  return cp->heap[1];
} 

void eliminarPrioritaria(TColaDePrioridadPersona &cp) {
  if (cp->tope > 0) {
    
      // reseteo mapeo de la cabeza
      cp->id_a_posicion[idTPersona(cp->heap[1])] = 0;

      // libero la persona del array
      liberarTPersona(cp->heap[1]);

      // si hay mas de un elemento, elevo el maximo
      if (cp->tope > 1) {

        // actualizo la posicion del tope si hay mas de un elemento en el heap
        cp->id_a_posicion[idTPersona(cp->heap[cp->tope])] = 1;
        cp->heap[1] = cp->heap[cp->tope];
        cp->heap[cp->tope] = NULL;
      }

      // bajo el tope
      cp->tope--;

      // hago filtrado descendente del elemnto del tope del heap si hay mas de un elemento
      filtradoDescendente(1, cp);
  }
}

bool estaEnCP(nat id, TColaDePrioridadPersona cp) {
  return 1 <= id && id <= cp->cota && cp->id_a_posicion[id] != 0 && cp->heap[cp->id_a_posicion[id]] != NULL;
}

TFecha prioridad(nat id, TColaDePrioridadPersona cp){
  return obtenerFechaPrioridad(cp->heap[cp->id_a_posicion[id]]);
}

void filtradoDescendente(nat pos, TColaDePrioridadPersona &cp) {
  nat posMin = 0;

  if (2*pos <= cp->tope) {
    posMin = 2*pos;
  }  

  if (2*pos +1 <= cp->tope && posMin != 0) {
      if ((
        cp->prioritarioFechaMenor &&
          compararTFechas(
            obtenerFechaPrioridad(cp->heap[posMin]),
            /* > */
            obtenerFechaPrioridad(cp->heap[2*pos+1])
          ) == 1 /* padre > hijo */
        ) || (
        !cp->prioritarioFechaMenor && compararTFechas(
            obtenerFechaPrioridad(cp->heap[posMin]),
            /* <= */
            obtenerFechaPrioridad(cp->heap[2*pos+1])
          ) != 1 /* padre <= hijo*/
      )) {
        posMin = 2* pos + 1;
      }
    }


  if (posMin > 0) {
    if ((
      cp->prioritarioFechaMenor && compararTFechas(
        obtenerFechaPrioridad(cp->heap[posMin]),
        /* < */
        obtenerFechaPrioridad(cp->heap[pos])
      ) == -1
    ) || (
      !cp->prioritarioFechaMenor && compararTFechas(
        obtenerFechaPrioridad(cp->heap[posMin]),
        /* >= */
        obtenerFechaPrioridad(cp->heap[pos])
      ) != -1
    )) {

      // intercambio posiciones
      TPersona aux = cp->heap[pos];
      cp->heap[pos] = cp->heap[posMin];
      cp->heap[posMin] = aux;
      
      // actualizo mapeo 
      cp->id_a_posicion[idTPersona(cp->heap[posMin])] = posMin;
      cp->id_a_posicion[idTPersona(cp->heap[pos])] = pos;
    
      filtradoDescendente(posMin, cp);
    }
  }  
}

void filtradoAscendente(nat pos, TColaDePrioridadPersona &cp) {
  if (pos > 1 && (
    (
      cp->prioritarioFechaMenor && compararTFechas(
        obtenerFechaPrioridad(cp->heap[pos]),
        /* < */
        obtenerFechaPrioridad(cp->heap[pos/2])
      ) == -1
    ) || (
      !(cp->prioritarioFechaMenor) && compararTFechas(
        obtenerFechaPrioridad(cp->heap[pos]),
        /* >= */
        obtenerFechaPrioridad(cp->heap[pos/2])
      ) != -1
    ))) {

    // intercambio de posicion
    TPersona aux = cp->heap[pos];
    cp->heap[pos] = cp->heap[pos/2];
    cp->heap[pos/2] = aux;
    
    // actualizo la posicion
    cp->id_a_posicion[idTPersona(cp->heap[pos/2])] = pos/2;
    cp->id_a_posicion[idTPersona(cp->heap[pos])] = pos;
    
    filtradoAscendente(pos/2, cp);
  }

}

TFecha obtenerFechaPrioridad(TPersona persona) {
  if (primerEventoDeTPersona(persona) == NULL) return NULL;
  return fechaTEvento(primerEventoDeTPersona(persona));
}
