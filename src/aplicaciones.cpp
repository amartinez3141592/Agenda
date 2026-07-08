#include "../include/aplicaciones.h"
#include "../include/tablaPersonas.h"
#include "../include/colaDePrioridadPersona.h"
#include "../include/persona.h"

void listarEnOrden(TTablaPersonas t, char** nombres, nat n){
    //creo cola en n
    TColaDePrioridadPersona cp  = crearCP(MAX_ID);

    // inserto n elemento y cada insercion en log (n) + m 
    // total O(n*logn +n*m)
    for(nat i = 0; i < n; i++) {
        // pertence orden 1
        if (perteneceATTablaPersonas(t, nombres[i])) {
            // orden m
            TPersona p = copiarTPersona(obtenerPersonaDeTTablaPersonas(t, nombres[i])); 
            // hay que ir por cada evento para ver la fecha o no?? 
            // orden log n
            insertarEnCP(p, cp);
        }
    }
    // O(n)
    // ahora imprimir los eventos o personas???
    while(!estaVaciaCP(cp)) {
        TPersona p = prioritaria(cp);
        imprimirTPersona(p);
        eliminarPrioritaria(cp);
    }
    // O(n*m)
    liberarCP(cp);
    
    // total O(n*log(n)+n*m)

}