/************************************************************************
FICHERO estruc.h: Este fichero de cabecera contiene las declaraciones de
las estructuras que se emplearan en la aplicacion.
Son de uso comun en todos los ficheros de la aplicacion.
************************************************************************/

/* Estructura de datos asociada a un termino, ecuacion o regla.

Ejemplo de termino: f(g(a,X))

			       f 
			       |   
			       g    
			       |    
			       a - X

Ejemplo de ecuacion: f(g(a,X))=g(a,f(X))

			       f - g
			       |   |
			       g   a - f
			       |       |
			       a - X   X


Ejemplo de regla: f(g(a,X))=g(a,f(X)) <= X=f(g(Y,b)), g(a,f(b))=Y

			       f - g - X - f - g - Y
			       |   |       |   |    
			       g   a - f   g   a - f
			       |       |   |       |
			       a - X   X   Y - b   b 		*/
#include "time.h"

/* incluye capos para determinados criterios*/

PUBLIC struct arbol {char oc[10];float tam;int nejp;int nejn; struct arbol *herm, *hijo;}; 


/* Estructura de datos asociada a una teoria (conjunto de reglas) */

PUBLIC struct lista {struct arbol *ecu; struct lista *sig;};

/* Estructura de datos asociada a unas ocurrencias (conjunto de posiciones) */

PUBLIC struct ocus {struct oc_pos *posicion; struct ocus *sig;};
 
/* Estructura de datos asociada a una posición */

PUBLIC struct oc_pos {int valor; struct oc_pos *sig;};

/* Estructura de datos asociada a unas ocurrencias (conjunto de posiciones) repetidas*/

PUBLIC struct ocus_rep {struct arbol *ocu; struct ocus *posis;struct ocus_rep *sig;};

/* Estructura de datos asociada a un programa (conjunto de reglas) */

PUBLIC struct prog {struct lista *prg; int nejp; int nejn; struct cobert *cob;
					float tam;double opt;int bkg;};

PUBLIC struct cobert {unsigned int mapa; struct cobert *sig;};
/* Estructura de datos asociada a un lista de programas (conjunto de programas) */ 

PUBLIC struct lprog {struct prog *pro; struct lprog *sig ;};

/* Estructura de datos asociada al conjunto de todos los 
nombres y aridades de las funciones que aparecen en la teoria :
Signatura. */

PUBLIC struct funcs {char nombre[10]; unsigned int aridad ; struct funcs *sig;};


/* Estructura de datos asociada a una substitucion (conjunto de
pares <variable, termino> */

PUBLIC struct subs {char var[10]; struct arbol *term; struct subs *sig;};

/* estrcutura para normalizar ecuaciones*/
struct list_var {char vell[10];char nou[10];struct list_var *sig;};

/* Estructura de datos asociada a un estado de Basic Narrowing
Calculus (conjunto de pares <ecuacion, sustitucion>, junto con
la ecuacion plana original de la que se ha derivado  */

PUBLIC struct stat { struct lista *ecus, *raiz; struct subs *alfa; struct stat *sig;};


/* Estructura de datos asociada a una lista de unificadores. Sera
utilizada en el calculo de la semantica de punto fijo  */

PUBLIC struct lisub { struct subs *alfa; struct lisub *sig;};


/* La siguiente estructura se usar  en la realizaci›n de 
estadøsticas sobre la eficiencia de los dos m€todos implementados
para la resoluci›n de objetivos, y los dos tipos de sem nticas. */

PUBLIC  struct estadis {
char metodo;  /* C lculo efectuado por el M€todo CLASICO (C) o SEMANTICO (S) */
unsigned instan;  /* Nœmero de instanciaciones de una expresi›n por una sustituci›n */
unsigned compos;  /* Nœmero de composiciones de sustituciones. */
unsigned unifict;  /* Nœmero total de operaciones de unificaci›n. */
unsigned unifice;  /* Nœmero de operaciones de unificaci›n con exito . */
unsigned BN_RU1_TECAt; /* Nœmero de operaciones BN1(), RU1() o TECA() totales. */
unsigned BN_RU1_TECAe; /* Nœmero de operaciones BN1(), RU1() o TECA() con €xito. */
unsigned BN_RU2t; /* Nœmero de operaciones BN2() o RU2() totales. */
unsigned BN_RU2e; /* Nœmero de operaciones BN2() o RU2() con €xito. */
time_t time; /* Tiempo de ejecuci›n, en pulsos de reloj */
};


/* Esta estructura se emplea para referenciar mediante punteros los argumentos 
no variables de un termino funcion no plano */

struct tocur { 
	struct arbol *term, /* puntero a argumento no var. */
	*ant; /* puntero a arg. anterior a uno no var. */ 
	struct tocur *sig; 
	};
