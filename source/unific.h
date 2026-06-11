/************************* UNIFICACION  SINTACTICA *************************
* FICHERO unific.h : Definicion de los prototipos de funcion; puntos de 
* entrada del fichero unific.c . 
****************************************************************************/

extern void  aplicar(struct arbol **ecu, struct subs *alfa) ;

extern struct subs *componer  (struct subs *alfa, struct subs *beta);

extern int unificador (struct arbol *a, struct arbol *b, struct subs **mgu);

