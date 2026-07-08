#include "../include/fecha.h"

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 3 //////
///////////////////////////////////

///////////////////////////////////
////// PEGAR CÓDIGO TAREA 2 //////
///////////////////////////////////

struct rep_fecha {
    /************ Parte 2.1 ************/
    /*Escriba el código a continuación */
	nat dia, mes, anio;
    /****** Fin de parte Parte 2.1 *****/
};

TFecha crearTFecha(nat dia, nat mes, nat anio) {
    TFecha nuevaFecha = NULL;
    /************ Parte 3.1 ************/
    /*Escriba el código a continuación */
	nuevaFecha = new rep_fecha;
	nuevaFecha->dia = dia;
	nuevaFecha->mes = mes;
	nuevaFecha->anio = anio;

    /****** Fin de parte Parte 3.1 *****/
    return nuevaFecha;
}

void liberarTFecha(TFecha &fecha) {
    /************ Parte 3.3 ************/
    /*Escriba el código a continuación */
    if (fecha == NULL) return;
	delete fecha;
	fecha = NULL;

}

void imprimirTFecha(TFecha fecha) {
    /************ Parte 3.5 ************/
    /*Escriba el código a continuación */

	printf("%d/%d/%d\n", fecha->dia, fecha->mes, fecha->anio);
    /****** Fin de parte Parte 3.5 *****/
}

bool anioEsBisiesto(nat anio) {
	if (anio % 4 == 0) { // anio bisiesto
		if (anio % 100 == 0) { // anio secular
			return anio % 400 == 0;
		} else {
			return true;
		}
	} else {
		return false;
	}
}

nat diasMes(nat mes, nat anio) {
	if ((mes == 1)
		|| (mes == 3)
		|| (mes == 5)
		|| (mes == 7)
		|| (mes == 8)
		|| (mes == 10)
		|| (mes == 12)
	) {
		return 31;
	} else if (mes == 2) {
		if(anioEsBisiesto(anio)) {
			return 29;
		} else {
			return 28;
		}
	} else {
		return 30;
	}
}

void aumentarTFecha(TFecha &fecha, nat dias) {
    /************ Parte 3.9 ************/
    /*Escriba el código a continuación */
    /*Recuerde que las funciones auxiliares
      deben declararse antes de ser utilizadas*/
	fecha->dia += dias;
	while(fecha->dia > diasMes(fecha->mes, fecha->anio)) {
		fecha->dia -= diasMes(fecha->mes, fecha->anio);
		fecha->mes++;
		if(fecha->mes > 12) {
			fecha->mes = 1;
			fecha->anio++;
		}
	}
	/****** Fin de parte Parte 3.9 *****/
}

int compararTFechas(TFecha fecha1, TFecha fecha2) {
    int res = 0;
    /************ Parte 3.10 ************/
    /*Escriba el código a continuación */
	if( fecha1->anio > fecha2->anio) {
		res = 1;
	} else if(fecha1->anio < fecha2->anio) {
		res = -1;
	} else {
		// anios iguales
		if( fecha1->mes > fecha2->mes) {
			res = 1;
		} else if(fecha1->mes < fecha2->mes) {
			res = -1;
		} else {
			// meses iguales
			if( fecha1->dia > fecha2->dia) {
				res = 1;
			} else if(fecha1->dia < fecha2->dia) {
				res = -1;
			} else {
				// fechas iguales
				res = 0;
			}
		}

	}

    /****** Fin de parte Parte 3.10 *****/
    return res;
}

TFecha copiarTFecha(TFecha fecha) {
    TFecha n_fecha = new rep_fecha;
    n_fecha->dia = fecha->dia;
    n_fecha->mes = fecha->mes;
    n_fecha->anio = fecha->anio;
    return n_fecha;
}

/////////////////////////////////
////// FIN CÓDIGO TAREA 2 //////
/////////////////////////////////

/////////////////////////////////
////// FIN CÓDIGO TAREA 3 //////
/////////////////////////////////
