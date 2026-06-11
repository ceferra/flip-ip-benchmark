/*************************   BASIC NARROWING   ******************************
* FICHERO narrow.h : Definicion de los prototipos de funcion; puntos de
* entrada del fichero narrow.c .
****************************************************************************/


extern struct stat *narrower(struct stat *nivel,struct lista *listeq,
				struct funcs *ocueq,int ret_exit);
extern struct stat *narrower1(struct stat *nivel);
