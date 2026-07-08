#include "../include/tablaPersonas.h"

struct rep_tablaPersonas {
    TPersonasLDE* h;
    int max;
    
};

nat funcionDeDispersion(const char nombre[100]){
    nat res = 0;
    int i = 0;
    while(i< 100 && nombre[i] != '\0'){
        res += int(nombre[i]);
        i++;
    }
    return res;
}

TTablaPersonas crearTTablaPersonas(int max){
    TTablaPersonas tabla = new rep_tablaPersonas;
    
    tabla->h = new TPersonasLDE[max];
    tabla->max = max;
    
    for(int i = 0; i < max ;i++) {
        tabla->h[i] = crearTPersonasLDE();
    }
    
    return tabla;
}

void insertarPersonaEnTTablaPersonas(TTablaPersonas &tabla, TPersona persona){
    int i = funcionDeDispersion(nombreTPersona(persona)) % tabla->max;
    TPersonasLDE l = tabla->h[i];
    insertarInicioDeTPersonasLDE(l, persona);
}


void eliminarPersonaDeTTablaPersonas(TTablaPersonas &tabla, const char nombre[100]){
    int i = funcionDeDispersion(nombre) % tabla->max;
    TPersonasLDE l = tabla->h[i];
    eliminarPersonaConNombreTPersonasLDE(l, nombre);        
}

bool perteneceATTablaPersonas(TTablaPersonas tabla, const char nombre[100]){
    int i = funcionDeDispersion(nombre) % tabla->max;
    TPersonasLDE l = tabla->h[i];
    return estaPersonaConNombreEnTPersonasLDE(l, nombre);
}

TPersona obtenerPersonaDeTTablaPersonas(TTablaPersonas tabla, const char nombre[100]){
    int i = funcionDeDispersion(nombre) % tabla->max;
    TPersonasLDE l = tabla->h[i];
    return obtenerPersonaConNombreTPersonasLDE(l, nombre);
}


void liberarTTablaPersonas(TTablaPersonas &tabla){
    if (tabla != NULL) {
        for(int i = 0; i<tabla->max ;i++) {
            liberarTPersonasLDE(tabla->h[i]);
        }
        delete[] tabla->h;
        tabla->h=NULL;
        delete tabla;
        tabla= NULL;
    }
}


void imprimirTTablaPersonas(TTablaPersonas tabla){
    for(int i = 0;i<tabla->max;i++) {
        imprimirTPersonasLDE(tabla->h[i]);
    }
}