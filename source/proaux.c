/************************ PROCESOS AUXILIARES ***************************
* FICHERO proaux.c: Este fichero contiene todos los procedimientos
* auxiliares empleados en mas de uno de los ficheros de la aplicacion.
* Casi todas las funciones en el definidas, son puntos de entrada a este
* fichero.
**************************************************************************/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#include "const.h"
#include "estruc.h"
#include "glovar.h"



/*********************  GESTION DE LA MEMORIA  *********************/

/* Deteccion de un error de memoria */

PUBLIC void memerror()
 { printf("\nError. No queda memoria libre disponible. \n"); exit(1); }



/******************** Creación de estructuras.  ******************/
/* crea una posicion nueva */
PUBLIC struct oc_pos *nouoc_pos()
{
	struct oc_pos *aux=NULL;
   if ((aux=(struct oc_pos *)malloc(sizeof(struct oc_pos)))==NULL)
				memerror();
   aux->sig=NULL;
   return aux;
}

/* Crea una lista nueva*/
PUBLIC struct lista *noulista()
{
	struct lista *aux=NULL;
   if ((aux=(struct lista *)malloc(sizeof(struct lista)))==NULL)
				memerror();
   aux->sig=NULL;
   aux->ecu=NULL;
   return aux;
}

/* Crea un arbol nuevo*/
#define ARB_BLOCK 4096
PRIVATE struct arbol *arb_freelist = NULL;

PUBLIC struct arbol *nouarbol()
{
   struct arbol *aux;
   int k;
   if (arb_freelist==NULL)
     { /* reserva un bloque entero para amortizar el coste de malloc */
       aux=(struct arbol *)malloc(ARB_BLOCK*sizeof(struct arbol));
       if (aux==NULL) memerror();
       for (k=0;k<ARB_BLOCK;k++)
	 { aux[k].herm=arb_freelist; arb_freelist=&aux[k]; }
     }
   aux=arb_freelist; arb_freelist=aux->herm;
   aux->nejp=0;aux->oc[0]='\0';
   aux->nejn=0;aux->herm=NULL;
   aux->tam=0;aux->hijo=NULL;
   return aux;
}


/* Crea un programa nuevo*/
PUBLIC struct prog *nouprog()
{
   struct prog *aux=NULL;
   if ((aux=(struct prog *)malloc(sizeof(struct prog)))==NULL)
				memerror();
   aux->nejp=0;aux->opt=0;
   aux->nejn=0;aux->cob=NULL;
   aux->tam=0;aux->prg=NULL;
   aux->bkg=0;
   return aux;
}
/* crea una lista de programas nueva */
PUBLIC struct lprog *noulprog()
{
	struct lprog *aux=NULL;
   if ((aux=(struct lprog *)malloc(sizeof(struct lprog)))==NULL)
				memerror();
   aux->sig=NULL;
   return aux;
}
/******************** Borrado de estructuras.  ******************/

/*elimina toda la memoria asociada a un arbol (ecuacion o termino) */

PUBLIC void borraecu(struct arbol *ecu)
{ /* iterativo sobre hermanos (evita recursion profunda) y devuelve
     los nodos a la free-list en lugar de free() */
  struct arbol *sig;
  while (ecu)
    { borraecu(ecu->hijo);
      sig=ecu->herm;
      ecu->hijo=NULL;
      ecu->herm=arb_freelist; arb_freelist=ecu;
      ecu=sig; }
}


/*elimina toda la memoria asociada a una lista de ecuaciones. */

PUBLIC void borralis(struct lista *lisini)
{
	struct lista *lsaux;
	while (lisini) { 
		lsaux=lisini; lisini=lisini->sig;
		borraecu(lsaux->ecu);
		lsaux->sig=NULL;
		free(lsaux);
	}
}

/*elimina toda la memoria asociada a una lista de simbolos.
Ahora solamente se utiliza en el procedimiento sintax.c, por lo
que podria ser un procedimiento pivado a ese modulo. Lo situamos
aqui por coherencia y si en el futuro pudiese requerirse en otros
modulos. */

PUBLIC void borrafun (struct funcs *simbini)
{ struct funcs *sig;
  while (simbini) { sig=simbini->sig; simbini->sig=NULL;
    free(simbini); simbini=sig; } }


/*elimina toda la memoria asociada a una lista de ocurrencias.
En una lista de ocurrencias los terminos estan apuntados, por lo
que hay que tener cuidado a la hora de borrar sus elementos. Si
damos la orden de borrar el termino apuntado por el campo "ecu",
realmente estamos borrando un termino que forma parte de otra
estructura. */

PUBLIC void borraprog (struct prog *pg)
{ 
	struct cobert *aux,*aux1;
	if (pg)
		{	borralis(pg->prg);
			aux=pg->cob;
			while(aux){aux1=aux;aux=aux->sig;free(aux1);}
			free (pg);
		}
}
PUBLIC void borraocu (struct lista *ocuini)
{ struct lista *sig;
  while (ocuini) { sig=ocuini->sig; ocuini->sig=NULL;
    free(ocuini); ocuini=sig; } }

PUBLIC void borraocus (struct ocus *ocuini)
{ struct ocus *sig;
  while (ocuini) { sig=ocuini->sig; ocuini->sig=NULL;
    free(ocuini); ocuini=sig; } }

PUBLIC void borraocus_rep(struct ocus_rep *ocuini)
{ struct ocus_rep *sig;
  while (ocuini) { sig=ocuini->sig; ocuini->sig=NULL;
    borraecu(ocuini->ocu); borraocus(ocuini->posis);
    free(ocuini); ocuini=sig; } }

/*elimina toda la memoria asociada a una sustitucion */

PUBLIC void borrasub (struct subs *alfa)
{ struct subs *sig;
  while (alfa) {
    sig=alfa->sig; alfa->sig=NULL;
    borraecu(alfa->term); alfa->term=NULL;
    free(alfa); alfa=sig;
  }
}


/*elimina toda la memoria asociada a una lista de estados (de narrowing) */

PUBLIC void borrastat (struct stat *est)
{ struct stat *sig;
  while (est) {
    sig=est->sig; est->sig=NULL;
    if (est->ecus!=est->raiz) { borralis(est->raiz); est->raiz=NULL;}
    borralis(est->ecus); est->ecus=NULL;
    borrasub(est->alfa); est->alfa=NULL;
    free(est); est=sig;
  }
}
				     
/*elimina toda la memoria asociada a una T-interpretacion. */

PUBLIC void borraTinter (struct stat *est)
{ struct stat *sig;
  while (est) {
    sig=est->sig; est->sig=NULL;
    borralis(est->ecus); est->ecus=NULL;
    borrasub(est->alfa); est->alfa=NULL;
    free(est); est=sig;
  }
}
				     

/*Elimina toda la memoria asociada a una lista de ocurrencias. En una lista de
ocurrencias los terminos estan apuntados, por lo que hay que tener cuidado a la
hora de borrar sus elementos. Si damos la orden de borrar el termino apuntado 
por el campo "term", realmente estamos borrando un termino que forma parte de 
otra estructura. */

PUBLIC void borratocu (struct tocur *ocuini)
{ if (ocuini) {borratocu(ocuini->sig);free(ocuini);};}


/*Elimina toda la memoria asociada a una lista de substituciones o
unificadores. */

PUBLIC void borralisub (struct lisub *listasub)
{ if (listasub) 
    { borralisub(listasub->sig); listasub->sig=NULL;
      borrasub(listasub->alfa); listasub->alfa=NULL;
      free(listasub); listasub=NULL;};
}


 
/***************** Copia de estructuras.  *********************/

/* Obtencion de una copia exacta de una ecuacion 
(teniendo en cuenta todos los hermanos ) */

PUBLIC struct arbol *copiecu (struct arbol *term)
 {
 /* iterativo sobre hermanos (evita recursion profunda en listas largas) */
 struct arbol *ini=NULL, **dest=&ini, *ecuaux;
 while (term)
   {
    ecuaux=nouarbol();
    strcpy(ecuaux->oc, term->oc);
    ecuaux->tam=term->tam;
    ecuaux->nejp=term->nejp;
    ecuaux->nejn=term->nejn;
    ecuaux->hijo=copiecu(term->hijo);
    *dest=ecuaux; dest=&(ecuaux->herm);
    term=term->herm;
   }
 return ini;
}


/* Obtencion de una copia exacta de un termino
 (por tanto, sin tener en cuenta sus hermanos)*/

PUBLIC struct arbol *copiterm (struct arbol *term)
{
 struct arbol *termaux;
 if (term==NULL) return NULL;
 else
   {
    termaux=nouarbol();
    strcpy(termaux->oc, term->oc);
	termaux->tam=term->tam;
    termaux->nejp=term->nejp;
    termaux->nejn=term->nejn;
    termaux->hijo=copiecu(term->hijo); termaux->herm=NULL;
    return termaux;
   }
}


/* Obtencion de una copia exacta de una lista de ecuaciones. */

PUBLIC struct lista *copilis(struct lista *lis)
{
   struct lista *listaux=NULL, *listaux1=NULL, *listaux2=NULL,
   		*listaux3=NULL;
   for (listaux1=lis; listaux1; listaux1=listaux1->sig) {
	listaux2=noulista();
	listaux2->ecu=copiecu(listaux1->ecu);

	if (listaux==NULL) listaux=listaux2;
	else listaux3->sig=listaux2;
	listaux3=listaux2;
    }
    return listaux;
}


/* Obtencion de una copia exacta de una lista de substituciones. */

PUBLIC struct subs *copisub(struct subs *sub)
{
   struct subs  *listaux=NULL, *listaux1=NULL, *listaux2=NULL,
   		*listaux3=NULL;
   for (listaux1=sub; listaux1; listaux1=listaux1->sig) {
	if ((listaux2=(struct subs *) malloc(sizeof(struct subs))) == NULL) 
			memerror();
	strcpy(listaux2->var, listaux1->var);
	listaux2->term=copiterm(listaux1->term);
	listaux2->sig=NULL;
	if (listaux==NULL) listaux=listaux2;
	else listaux3->sig=listaux2;
	listaux3=listaux2;
    }
    return listaux;
}


/* Obtencion de una copia exacta de una lista de estados. */

PUBLIC struct stat *copistat(struct stat *est)
{
   struct stat  *listaux=NULL, *listaux1=NULL, *listaux2=NULL,
   		*listaux3=NULL;
   for (listaux1=est; listaux1; listaux1=listaux1->sig) {
	if ((listaux2=(struct stat *) malloc(sizeof(struct stat))) == NULL) 
			memerror();
	listaux2->ecus=copilis(listaux1->ecus);
	listaux2->raiz=copilis(listaux1->raiz);
	listaux2->alfa=copisub(listaux1->alfa);
	listaux2->sig=NULL;
	if (listaux==NULL) listaux=listaux2;
	else listaux3->sig=listaux2;
	listaux3=listaux2;
    }
    return listaux;
}


PUBLIC struct oc_pos *copioc_pos(struct oc_pos *pos)
{
	struct oc_pos *aux,*aux1;
	if (!pos) return NULL;
	else
	{   aux1=copioc_pos(pos->sig);
		aux=nouoc_pos();
		aux->valor=pos->valor;
		aux->sig=aux1;
		return aux;
	}
}
/***************************  VISUALIZACION **************************/

/* Impresion de un termino */

PUBLIC void verterm(struct arbol *term)
{
 if (term)
  {
   if (term->oc[0]!='_') fprintf(out,"%s",term->oc);
   else fprintf(out,"%c%s",'X',&(term->oc[1]));
   if (term->hijo!=NULL) { fprintf(out,"("); verterm(term->hijo); fprintf(out,")");}
   if (term->herm!=NULL) { fprintf(out,","); verterm(term->herm); }
  }
}


/*Impresion de una ecuacion, sin mostrar mensajes */

PUBLIC void verecu1(struct arbol *ecu)
{
  if (ecu)
    {

      if (ecu->oc[0]!='_') fprintf(out,"%s",ecu->oc);
      else fprintf(out,"%c%s",'X',&(ecu->oc[1]));
      if (ecu->hijo!=NULL){ fprintf(out,"("); verterm(ecu->hijo); fprintf(out,")");  }
      fprintf (out," = "); verterm(ecu->herm);
    }
}


/*Impresion de una ecuacion */

PUBLIC void verecu(struct arbol *ecu)
{
  if (ecu)
    {
      /*  fprintf(out,"\nEcuacion:      ");*/
      verecu1(ecu);
      fprintf(out,"\n");
    }
}


/* Impresion de un conjunto de ecuaciones por pantalla. Toma como
argumentos un puntero al inicio de la lista y un mensaje que se mostrara
al principio. Por ejemplo si queremos visualizar las ecuaciones de la
semantica operacional escribiriamos : verlis("\n\nO(E): \n", oeini); */

PUBLIC void verlis(char *mensa, struct lista *ini)
{  
  int i=0;
   struct lista *laux;
   fprintf(out,mensa);
   for (laux=ini;laux;laux=laux->sig) 
     {
       printf ("%d ",i);
       verecu(laux->ecu);
       i++;
     }
}

/* Impresion de un conjunto de ecuaciones por pantalla. Toma como
   argumentos un puntero al inicio de la lista*/
PUBLIC void printlis(struct lista *ini)
{  
  int i=0;
   struct lista *laux;
   for (laux=ini;laux;laux=laux->sig) 
     {
       verecu(laux->ecu);
       i++;
     }
}

/* Impresion del conjunto de reglas que forman una teoria por pantalla.*/ 

PUBLIC void verteo()
{  
   struct lista *laux;
   struct arbol *ecuaux, *resto;
   fprintf(out,"\n\nTEORIA: \n");
   for (laux=listaini;laux;laux=laux->sig) 
	{ ecuaux=laux->ecu; 
	  resto=ecuaux->herm->herm;
	  ecuaux->herm->herm=NULL;
	  fprintf(out,"\nRegla:         ");
	  verecu1(ecuaux);
	  fprintf(out,"   <=   ");
	  if (resto)
	    { ecuaux->herm->herm=resto;
	      ecuaux=resto;
	      resto=ecuaux->herm->herm;
	      ecuaux->herm->herm=NULL;
	      verecu1(ecuaux);
	      while (resto)
		{ fprintf(out,",  ");
		  ecuaux->herm->herm=resto;
		  ecuaux=resto;
		  resto=ecuaux->herm->herm;
		  ecuaux->herm->herm=NULL;
		  verecu1(ecuaux);
		}
	    }
	}
   fprintf(out,"\n\n\n");
}	    	  

/* Impresion de una lista de simbolos de una teoria*/


PUBLIC void verfuncs(struct funcs *sub)
{
   struct funcs  *listaux=NULL;
   fprintf(out,"\nLista de simbolos:");
   for (listaux=sub;listaux;listaux=listaux->sig) {
     fprintf(out,"\n simbolo: %s,aridad: %d ",listaux->nombre,listaux->aridad);
   }
}


/* Impresion de una lista de ocurrencias no variables por pantalla. Toma como
argumentos un puntero al inicio de la lista y un mensaje que se mostrara
al principio. Se empleo con fines de depuracion. */

PUBLIC void verocu(char *mensa, struct lista *ini)
{  
   FILE *aux;
   struct lista *laux;
   aux=out; out=stdout;
   fprintf(out,mensa);
   for (laux=ini;laux;laux=laux->sig) {
		fprintf(out,"\n ocurencia: ");
		verterm(laux->ecu);};
   out=aux;
}


/* Visualiza todas las sustituciones de variables de un unificador */

PUBLIC void verunif(struct subs *alfa)
{ struct subs *subaux;
  if (alfa==NULL) fprintf(out," E ");
  else
    for ( fprintf(out," { "), subaux=alfa;;)
      {
	 if (subaux->var[0]!='_') fprintf(out,"%s/",subaux->var);
	 else fprintf(out,"%c%s/",'X',&(subaux->var[1]));
	 verterm(subaux->term);
	 if (subaux->sig) { fprintf(out,", "); subaux=subaux->sig; }
	 else { fprintf(out," }"); break;}
      }
}


/* Visualiza todos los pares <listaecuaciones,sustitucion>
de una lista de estados */

PUBLIC void verestado(struct stat *estado)
{
  for (;estado;estado=estado->sig)
   { printf("\nESTADO: ");
     verlis("\nEcuaciones:   ", estado->ecus);
     verlis("\nRaiz:         ", estado->raiz);
     printf("\nsubstitucion: "); verunif(estado->alfa);
   }
  printf("\nPulse RETURN para continuar ... "); getchar();
}


/**************************   OCURRENCIAS   *****************************/
/* Devuelve la posicion donde se encuentra una ocurrencia, se limita a 
profundidad tamanyo de unsig int y a 9  argumentos al representar 
con unsigned int
la posicion 21 seria la b en f(a,b)=g(x), o sea se guarda al reves*/

PUBLIC struct oc_pos *ocu_pos(struct arbol *ecu,struct arbol *ocur)
{ 
	struct oc_pos *aux,*aux2,*aux1;
 if (ecu)
   { if(ecu==ocur)
	{
	 aux=nouoc_pos();
	 aux->valor=1;
	 return aux;
	}
    else
	{
	 aux=ocu_pos(ecu->hijo,ocur);
	 aux2=ocu_pos(ecu->herm,ocur);
	 if ((!aux)&&(!aux2)) return NULL;
	 else if (aux)
		 {
		 aux1=nouoc_pos();
		 aux1->valor=1;
		 aux1->sig=aux;
		 return aux1;
		 }
		else 
			{aux2->valor++;
			return aux2;}
	}
   }
   
 return NULL;
	
 /*unsigned int aux,aux2;

 if (ecu)
   { if(ecu==ocur)
	{
	 return 1;
	}
     else
	{
	 aux=ocu_pos(ecu->hijo,ocur);
	 aux2=ocu_pos(ecu->herm,ocur);
	 if ((aux+aux2)==0) return 0;
	 else return (10*aux)+(1+aux2);
	 	
	}
   }
   
 return 0;*/
}

/* Devuelve la ocurrencia que se encuentra en una posicion*/


PUBLIC struct arbol *ret_ocu_pos(struct oc_pos *pos,int val,struct arbol *ecu)
{ 
 if (!ecu) return NULL;
 if (!pos) return NULL;
 if (((pos->sig)==NULL)&&(val==1)) return ecu;
  else if (val==1) return ret_ocu_pos(pos->sig,pos->sig->valor,ecu->hijo);
	else return ret_ocu_pos(pos,--val,ecu->herm);
}

/* Devuelve una ecuacion identica a la de partida pero sustituyendo
el termino viejo por el nuevo */

PUBLIC struct arbol *modifica (struct arbol *ecu, 
			struct arbol *viejo, struct arbol *nuevo)
{ struct arbol *ecuaux=NULL;

 if (ecu)
   { if(ecu==viejo)
	{
	   ecuaux=copiterm(nuevo);
	   ecuaux->herm=copiecu(ecu->herm);
	}
     else
	{
	   ecuaux=nouarbol();
	   strcpy(ecuaux->oc,ecu->oc);
	   ecuaux->hijo=modifica(ecu->hijo,viejo,nuevo);
	   ecuaux->herm=modifica(ecu->herm,viejo,nuevo);
	}
   }
 return ecuaux;
}


/* compara dos ecuaciones 1=iguales, 0 =distintas*/



PUBLIC int comp_arb(struct arbol *viejo, struct arbol *nuevo)
{
  /* iterativo sobre hermanos; rechazo rapido por primer caracter */
  while (viejo && nuevo)
    {
      if ((viejo->oc[0]!=nuevo->oc[0]) || strcmp(viejo->oc,nuevo->oc))
	return 0;
      if (!comp_arb(viejo->hijo,nuevo->hijo)) return 0;
      viejo=viejo->herm; nuevo=nuevo->herm;
    }
  return ((!viejo)&&(!nuevo));
}

  
/* Devuelve una ecuacion identica a la de partida pero sustituyendo
el termino viejo por el nuevo , pero no es necesario que sean
de la misma ecuacion(no compara punteros)*/

PUBLIC struct arbol *modifica2 (struct arbol *ecu, 
			struct arbol *viejo, struct arbol *nuevo)
{ struct arbol *ecuaux=NULL;

 if (ecu)
   { if(comp_arb(viejo,nuevo))
	{
	   ecuaux=copiterm(nuevo);
	   ecuaux->herm=copiecu(ecu->herm);
	}
     else
	{
	   ecuaux=nouarbol();
	   strcpy(ecuaux->oc,ecu->oc);
	   ecuaux->hijo=modifica(ecu->hijo,viejo,nuevo);
	   ecuaux->herm=modifica(ecu->herm,viejo,nuevo);
	}
   }
 return ecuaux;
}


/* busca una ocurrencia en una ecuacion (utilizando comparando las propias ecuaciones)*/
PUBLIC struct arbol *busca_ocu (struct arbol *ecu,struct arbol *ocur)
{ 
  struct arbol  *aux;
  if (!ecu) return NULL;
  if (strcmp(ocur->oc,ecu->oc)&&comp_arb(ocur->hijo,ecu->hijo))
    {   
      return ecu;
    }
  else
    {
      aux=busca_ocu(ecu->hijo,ocur);
      if (aux) return aux;
      else return busca_ocu(ecu->herm,ocur);
    }
}


/* Obtencion de una lista de las posiciones de las ocurrencias no variables

de una ecuacion */

PUBLIC struct ocus *list_ocu(struct lista *ocub,struct arbol *ecu)

{

	struct lista *uaux;

	struct ocus *locu=NULL,*ini=NULL,*oaux=NULL;

	struct oc_pos *tpos;

 	for (uaux=ocub; uaux; uaux= uaux->sig)

	{

	tpos=ocu_pos(ecu,uaux->ecu);

    if ((locu=(struct ocus*)malloc(sizeof(struct ocus)))==NULL)
			     memerror();
	if (ini==NULL) ini=locu;

	else oaux->sig=locu;

	locu->posicion=copioc_pos(tpos);

	oaux=locu;

	}

	locu->sig=NULL;

	return ini;

}



/* Obtencion de una lista de listas con todas repetidas de ocurrencias 
   de una ecuacion */



PUBLIC void repet_ocu(struct ocus *inicial, struct ocus_rep **final, 
		      struct arbol *ec)
{
struct ocus *uaux,*aux2,*locu;
struct arbol *arb;
struct ocus_rep *oaux=NULL,*fin=NULL,*locur;
struct arbol *temp_ocu;

for(uaux=inicial; uaux; uaux=uaux->sig)
{
	/* si esta ya lo añades en la lista, si no lo creas*/
	arb=ret_ocu_pos(uaux->posicion,uaux->posicion->valor,ec);
	if (!arb) exit(0);
	/* evita que diferencie dos ocus por tener hermanos diferentes (recordar que no forman 
	parte de la ocurrencia*/
	temp_ocu=copiecu(arb);
	temp_ocu->herm=NULL;

	for (oaux=*final;oaux;oaux=oaux->sig)
	{
		if (comp_arb(oaux->ocu,temp_ocu))
		{
			/* existe, añades a su lista de posiciones*/
			for(aux2=oaux->posis;aux2->sig;aux2=aux2->sig);
			if ((locu=(struct ocus*)malloc(sizeof(struct ocus)))==NULL)
			     memerror();
			locu->posicion=uaux->posicion;
			locu->sig=NULL;
			aux2->sig=locu;
			break;/* sales del bucle no tienes que buscar mas*/
		}
		fin=oaux;
	}
	if (!oaux)
	{
	     /* no existe añades a su lista de posiciones*/
		if ((locur=(struct ocus_rep*)malloc(sizeof(struct ocus_rep)))==NULL)
				     memerror();
		if ((locur->posis=(struct ocus*)malloc(sizeof(struct ocus)))==NULL)
				     memerror();
		locur->posis->posicion=copioc_pos(uaux->posicion);
		locur->posis->sig=NULL;
		locur->ocu=temp_ocu;
		locur->sig=NULL;
		if (!*final) *final=locur;
	    else fin->sig=locur;
	}
	else borraecu(temp_ocu);
}
}





/* Obtencion de una lista con todas las ocurrencias no variables
de una ecuacion */

PUBLIC struct lista *ocubas(struct arbol **ecu, struct lista **final)
{
 struct lista *listaux1=NULL, *listaux2=NULL,
	      *listaux3=NULL, *listaux4=NULL; 
 if ((*ecu))
  {
    if (((*ecu)->oc[0]!='_') && (!isupper((*ecu)->oc[0]))) /* Es una funcion */
       {  listaux1=noulista();
	  listaux1->ecu=(*ecu); listaux2=listaux1;
	  listaux2->sig=ocubas(&((*ecu)->hijo), &listaux3);
	  if (listaux2->sig) listaux2=listaux3;
       }
    listaux3=ocubas(&((*ecu)->herm), &listaux4);
    if (listaux3)
      {
	if (listaux1)  { listaux2->sig=listaux3; listaux2=listaux4; }
	else {listaux1=listaux3;listaux2=listaux4;}
      }
  }
 (*final)=listaux2;
 return listaux1;
}

/* Obtencion de una lista con todas las ocurrencias variables
de una ecuacion */

PUBLIC struct lista *ocubas_solo_var(struct arbol **ecu, struct lista **final)
{
 struct lista *listaux1=NULL, *listaux2=NULL,
	      *listaux3=NULL, *listaux4=NULL; 
 if ((*ecu))
  {
    if ((isupper((*ecu)->oc[0])) || ((*ecu)->oc[0]=='_'))
       {  listaux1=noulista();
	  listaux1->ecu=(*ecu); 
	  listaux1->sig=NULL;
	  listaux2=listaux1;
       }
	else{ listaux1=ocubas_solo_var(&((*ecu)->hijo), &listaux2);
		}
     listaux3=ocubas_solo_var(&((*ecu)->herm), &listaux4);
    if (listaux3)
      {
	if (listaux1)  { listaux2->sig=listaux3; listaux2=listaux4; }
	else {listaux1=listaux3;listaux2=listaux4;}
      }
       
  }
 (*final)=listaux2;
 return listaux1;
}



/* Obtencion de una lista con todas las ocurrencias variables y no variables
de una ecuacion */

PUBLIC struct lista *ocubas_var(struct arbol **ecu, struct lista **final)
{
 struct lista *listaux1=NULL, *listaux2=NULL,
	      *listaux3=NULL, *listaux4=NULL; 
 if ((*ecu))
  {
    
    listaux1=noulista();
    listaux1->ecu=(*ecu); listaux2=listaux1;
    listaux2->sig=ocubas_var(&((*ecu)->hijo), &listaux3);
    if (listaux2->sig) listaux2=listaux3;
       
    listaux3=ocubas_var(&((*ecu)->herm), &listaux4);
    if (listaux3)
      {
	if (listaux1)  { listaux2->sig=listaux3; listaux2=listaux4; }
	else {listaux1=listaux3;listaux2=listaux4;}
      }
  }
 (*final)=listaux2;
 return listaux1;
}


/*************************   ESTANDARIZACION   **************************/

/*Devuelve un nombre de  variable "fresca" (no utilizada hasta ahora) */

PUBLIC void fresh(char *var)
{ char varaux[16];
  int n;
  if (semilla > 99999999U) {
	fprintf(out, "WARNING: valor semilla demasiado grande (%u), reiniciando\n",
		semilla);
	semilla=0;
  }
  strcpy(var,"_");
  n= (int) sprintf(varaux,"%-i",semilla);
  (void) n;
  strcat(var,varaux); semilla++;
}



/* Cambia las apariciones de una variable "antigua" por otra "nueva"
dentro de una ecuacion */

PUBLIC void cambiar(struct arbol *ecu, char *antigua, char *nueva)
{
  if (ecu)
   {
    if (!strcmp(ecu->oc,antigua)) strcpy(ecu->oc,nueva);
    cambiar(ecu->hijo,antigua,nueva);
    cambiar(ecu->herm,antigua,nueva);
   }
}


/* Indica si el nombre de una variable es mayor (ha
aparecido mas tarde) que el de otra */

PRIVATE int  mayor(char *a, char *b)
{ int l1,l2;
  if (b[0]!='_') return 1;
  else { l1=strlen(a); l2=strlen(b);
	 if (l1>l2) return 1;
	 else if (l1<l2) return 0;
	      else return (strcmp(a,b)>0);
	}
}


/* Refresca las variables (pone variables nuevas) en una ecuacion */

PRIVATE void refrescar(struct arbol *term, char *primera,
		       struct list_var **mapa)
{
 /* una sola pasada: renombra cada variable consultando un mapa
    viejo->nuevo, en lugar de re-recorrer la ecuacion entera con
    cambiar() por cada variable (era cuadratico) */
 struct list_var *aux;
 while (term)
  {
    if ((isupper((unsigned char)term->oc[0])) || ((term->oc[0]=='_') &&
	(mayor(primera,term->oc)))) /* variable aun no refrescada */
	  {
	    for (aux=*mapa;aux;aux=aux->sig)
	      if (!strcmp(aux->vell,term->oc)) break;
	    if (!aux)
	      {
		if ((aux=(struct list_var*)malloc(sizeof(struct list_var)))
		    ==NULL) memerror();
		strcpy(aux->vell,term->oc);
		fresh(aux->nou);
		aux->sig=*mapa; *mapa=aux;
	      }
	    strcpy(term->oc,aux->nou);
	  }
    refrescar(term->hijo,primera,mapa);
    term=term->herm;
  }
}


/* Devuelve una ecuacion identica a la original, pero con variables
 frescas (standardised apart). */

PUBLIC struct arbol *estandar(struct arbol *ecu)
{
  struct arbol *ecuaux;
  struct list_var *mapa=NULL,*m1;
  char nueva[10];

  ecuaux=copiecu(ecu); fresh(nueva); semilla--;
  refrescar(ecuaux,nueva,&mapa);
  while (mapa) { m1=mapa; mapa=mapa->sig; free(m1); }
  return ecuaux;
}

/* normaliza una ecuacion, es decir la primera variable X0, la segunda X1..,
esto permite la comparacion entre ecuaciones*/

PUBLIC void norm_ecu(struct arbol *ecu,struct list_var **lvar)
{
	
	struct list_var *aux,*aux1=NULL;
	char vb[10];
if (ecu)
   {
   if(ecu->oc[0]=='_')
   {
	for (aux=*lvar;aux;aux=aux->sig)
		{
		if (strcmp(aux->vell,ecu->oc)==0) break;
		aux1=aux;
		}
	if (aux) strcpy(ecu->oc,aux->nou);
	else
	{
		fresh(vb);
		if ((aux=(struct list_var*)malloc(sizeof(struct list_var)))==NULL)
				     memerror();
		aux->sig=NULL;
		strcpy(aux->vell,ecu->oc);
		strcpy(aux->nou,vb);
		strcpy(ecu->oc,aux->nou);
		if (!aux1) {*lvar=aux;}
		else aux1->sig=aux;
	}
   }
    norm_ecu(ecu->hijo,lvar);
    norm_ecu(ecu->herm,lvar);
   }
}

/**************** CALCULO DE ECUACIONES PLANAS ******************************
*
*  Una ecuacion esta aplanada cuando tiene la forma f(x1, x2, ..., xN) = xN+1. 
* El objetivo de este apartado es conseguir que una expresion "s", que en el 
* caso mas general estara contituido por una lista de ecuaciones del objetivo 
* se tranforme en una lista de ecuaciones planas. El algoritmo de la funcion, 
* flat(s), que permite el aplanamiento de una expresion queda definido 
* inductivamente como:
*
* flat(s) =
*
*	1) flat(e1),..., flat(en)	Si s<= e1, ..., en;
*
*	2) flat(f(t1,...,tn)=z),
*		flat(g(tt1,...,ttn)=z)	Si s<= f(t1,...,tn)=g(tt1,...,ttn);
*					donde z es una variable fresca.
*
*	3) flat(f(t1,...,tn)=z)		Si s<= z=f(t1,...,tn);
*
*	4) flat(ti1=z1),...,flat(tik=zk),
*		flat(f(x1,...,xn)=z	Si s<= f(t1,...,tn)=z && ti1,...,tik 
*					son los argumentos no vatiables de 
*					f(t1,...,tn);
*					donde z1,...,zk son variables frescas.
*					(xi=zk si ti=tik) && (xi=ti si ti es 
*					variable)
*
*	5) f(x1,..., xn)=z, xn+1=z	Si s<= f(x1,..., xn)=xn+1 && Existe xi,
*					xi=xn+1;
*					donde z es una variable fresca.
*
*	6) xn=z, xn+1=z		Si s<= xn=xn+1 && xi es identica a xn+1;
*					donde z es una variable fresca.
*
*	7) s				En cualquier otro caso.
*
* Resolveremos el algoritmo mediante dos funciones: una flat(), que se encargara
* de tomar una lista de ecuaciones, e implementa el el caso (1); otra flatec(),
* que toma una sola ecuacion, e implementa los casos restantes.
*
**************************************************************************/

/* Comprueba si un subtermino es una variable. Toma como argumento un termino.
Devuelve un 1 si el termino es una variable, 0 en caso contrario. */

PUBLIC int esvar(struct arbol *term)
{
	if (term == NULL) return 0;
	return ( (isupper(term->oc[0])) || (term->oc[0] == '_') );
}


/* Comprueba si todos los argumentos, ti, de un termino f(t1, t2, ..., tN), o 
de la parte "izq" de una ecuacion, son o no variables. El argumento puede ser 
un termino funcion o una ecuacion. Retorna 2 si todos los ti son variables y 
alguno de ellos es igual al termino variable "der"  de la ecuaciÛn que se pasa 
como argumento. Retorna 1 si todos los ti son variables y ninguno de ellos es 
igual al termino "der" de la ecuacion. 
Retorna 0 en cualquier otro caso. Una ecuacion esta aplanada cuando tiene la 
forma f(x1, x2, ..., xN) = xN+1. Asi pues, esta funcion puede utilizarse para 
comprobar si una parte de la ecuacion ya esta en forma plana (retorna 2) o la 
ecuacion ya es plana (retorna 1).
La funcion se limita a recorrer los argumentos (Hermanos del hijo del termino 
apuntado) comprobando que son variables */

PRIVATE int esflat(struct arbol *term)
{
	int retorna=1;
	struct arbol *t;

	if (term == NULL) return 0;
	/* Esta linea se comenta por eficiencia:
	if (!esvar(term->herm)) return 0;
	Si no lo hacemos asi esvar(), se ejecuraria dos veces con el mismo 
	termino. Ver documentación */
	for (t=term->hijo; t; t=t->herm) {
		if (!esvar(t)) return 0;
		else if (strcmp(t->oc, term->herm->oc) == 0) retorna=2;
	}
	return retorna;
}


/* Toma un termino funcion no plano y genera una lista con las ocurrencias de 
argumentos no variables. Para faciliar posteriores operaciones de sustitucion 
de esos terminos por variables frescas se toma nota del termino que le precede 
en el campo "ant" de la estructura "tocur". */

PRIVATE struct tocur *term_novar(struct arbol *term)
{
	struct arbol *anterior, *t;
	struct tocur *l=NULL, *lfin=NULL, *l2;

	for (anterior=term, t=term->hijo; t; anterior=t, t=t->herm) {
	  if (!esvar(t)) {
		if ((l2=(struct tocur *) malloc(sizeof(struct tocur))) == NULL)
					memerror();
		l2->term=t; l2->ant=anterior; l2->sig=NULL;
		if (l==NULL) l=l2;
		else lfin->sig=l2;
		lfin=l2;
	  }
	}
	return(l);
}

/* Toma dos argumentos, el primero el puntero a una ecuacion a aplanar, el 
segundo un doble puntero al final de la lista de ecuaciones flat que obtenemos 
como resultado. Devuelve un puntero al inicio de la lista de ecuaciones flat. */

PRIVATE struct lista *flatec(struct arbol *ecu, struct lista **final)
{
	struct arbol *izq=NULL, *der=NULL, *z=NULL, *z2=NULL;
	struct lista *lfaux1=NULL, *lfaux2; /* Principio y fin lista ecus. 
					       flat intermedia */
	struct lista *lfaux3=NULL; /* auxiliar para concatenar listas ecus. 
				flat intermedias */
	struct tocur *l=NULL, *larg=NULL;
	izq=ecu; der=ecu->herm;
	
	if (!esvar(izq) && !esvar(der))
	{ /* CASO 2) Si f(t1,...,tn)=g(tt1,...,ttn) */

		/* crear la variable fresca z */
		z=nouarbol();
		fresh(z->oc);

		/* crear las ecuaciones f(t1,...,tn)=z && g(tt1,...,ttn)=z */
		izq->herm = z;
		der->herm = copiterm(z);

		/*  crear lista de ecuaciones [flat(f(t1,...,tn)=z) && 
		flat(g(tt1,...,ttn)=z)] */
		lfaux1= flatec(izq, &lfaux2);
		lfaux3=lfaux2;
		lfaux3->sig= flatec(der, &lfaux2);
		(*final)=lfaux2;
		return lfaux1;
	}
	else if (esvar(izq) && !esvar(der))
	{/* CASO 3)	Si s<= z=f(t1,...,tn) */
		/* Crear la ecuacion f(t1,...,tn)=z cambiando posicion 
		izq por der */
		der->herm= izq; izq->herm=NULL;

		/* retornar la lista  flat(f(t1,...,tn)=z) */
		lfaux1=flatec(der, &lfaux2);
		(*final)=lfaux2;
		return (lfaux1);
	 }
	 else if (!esvar(izq) && esvar(der) && !esflat(izq))
	 { /*	CASO 4) Si s<= f(t1,...,tn)=z && ti1,...,tik son
	    los argumentos no vatiables de f(t1,...,tn) */
		/* lista de argumentos no variables */
		larg= term_novar(izq);
		for (l=larg; l; l=l->sig) {
		  /* crear la variable fresca zk */
		  z=nouarbol();
		  fresh(z->oc);
		  z2=copiterm(z);
		  /* Aprovechamos para sustituir el termino tik de f(t1,...,tn)
		     por la variable zk */
		  if (ecu == l->ant)  /*  el arg. t1 es no variable */
			ecu->hijo=z; 
		  else /* el arg. es un ti intermedio o el ultimo arg. */
			l->ant->herm=z;
		  z->herm=l->term->herm; 
		  /* crear cada una de las ecuaciones tik=zk */
		  l->term->herm=z2;
		  /* anyadirlo a la lista de ecuaciones flat */
		  if (lfaux1==NULL) {
			lfaux1=flatec(l->term, &lfaux2); lfaux3=lfaux2;
		  }
		  else {
			lfaux3->sig=flatec(l->term, &lfaux2);lfaux3=lfaux2;
		  }
		}
		/* despues de este trabajo "ecu" referencia f(x1,...xn)=z
		hay que anyadirlo a la lista de ecuaciones flat */
		lfaux3->sig=flatec(ecu, &lfaux2);
		(*final)=lfaux2;
		borratocu(larg);
		return(lfaux1);
	  }
	  else if (!esvar(izq) && esvar(der) && (esflat(ecu)==2))
	  { /*	CASO 5) f(x1,..., xn)=xn+1 && Existe xi, xi=xn+1*/
		/* crear la variable fresca z */
		z=nouarbol();
		fresh(z->oc); 
		/* crear lista ecuaciones f(x1,..., xn)=z && xn+1=z . Estas
		ecuaciones ya son flat. */
		izq->herm=z; der->herm=copiterm(z);
		lfaux1=noulista();
		lfaux1->ecu=izq;
		lfaux2=noulista();
		lfaux2->ecu=der; 
		lfaux1->sig=lfaux2;
		(*final)=lfaux2;
		return lfaux1;
	   }
	   else if (esvar(izq) && esvar(der) && !strcmp(izq->oc, der->oc))
	   { /*	CASO 6) xn=xn+1 && xi es identica a xn+1 */	
		/* crear la variable fresca z */
		z=nouarbol();
		fresh(z->oc); 
		/* crear  ecuaciones xn=z && xn+1=z . Estas ecuaciones 
		ya son flat. */
		izq->herm=z; der->herm=copiterm(z);
		/* crear lista de ecuaciones flat */
		lfaux1=noulista();
		lfaux1->ecu=izq;
		lfaux2=noulista();
		lfaux2->ecu=der;  
		lfaux1->sig=lfaux2;
		(*final)=lfaux2;
		return lfaux1;
	}
	else { /* En cualquier otro caso, la ecu es flat */
		lfaux1=noulista();
		lfaux1->ecu=ecu; 
		(*final)=lfaux1;
		return lfaux1;
	 }
}

/* Toma una lista de ecuaciones y devuelve la lista de ecuaciones planas. Hace
uso de flatec(). Implementa el caso (1) del algoritmo de aplanamiento 
anteriormente descrito. */

PUBLIC struct lista *flat(struct lista *obj, struct lista **final)
{
	struct lista *l=NULL, *lfinaux=NULL, *lflatini=NULL, *lflatfin=NULL;
	l=copilis(obj);
	for (; l; l=l->sig) {
	  if (lflatini == NULL) lflatini=flatec(l->ecu, &lfinaux);
	  else lflatfin->sig=flatec(l->ecu, &lfinaux);
	  lflatfin=lfinaux; lfinaux=NULL;
	}
	(*final)=lflatfin; 
	return (lflatini);
}




/*************** ESTADISTICAS Y CALCULOS DE EFICIENCIA ****************/

PUBLIC void start_st(char metodo)
{ 	/* Inicializar la variable st. */
	st.metodo=metodo;
	st.instan=0;
	st.compos=0;
	st.unifict=0;
	st.unifice=0;
	st.BN_RU1_TECAt=0;
	st.BN_RU1_TECAe=0;
	st.BN_RU2t=0;
	st.BN_RU2e=0;
	st.time=clock();
}


PUBLIC void stop_st()
{
	st.time=clock()-st.time;
}


PRIVATE float pulsos_a_segs(time_t pulsos)
{ /* Pasa los pulsos a segundos; maximo dos decimales.
	Como C solo tiene division entera hay que hallar los
	decimales a "mano". */
	
	float segs; /* Segundos que se retornaran */
	int c0, c1, c2; /* Cocientes */
	int r1, r2; /* Restos */
	c0 = pulsos / CLOCKS_PER_SEC; /* parte entera */
	r1 = pulsos % (long)CLOCKS_PER_SEC;
	c1 = (r1 * 10) / CLOCKS_PER_SEC; /* Primer decimal */
	r2 = (r1 * 10) % (long)CLOCKS_PER_SEC;
	c2 = (r2 * 10) / CLOCKS_PER_SEC; /* Segundo decimal */
	segs = c0 + (0.1 * c1) + (0.01 * c2);
	return (segs);
}

PUBLIC void ver_st()
{
/*Chapuza para pasar pulsos a segundos.*/
float segs;

/*fprintf(out,"\n\n\n\n\n\n\n\n\n");
fprintf(out,"Ultimo calculo recogido en la estad¡stica:                          \n");
 fprintf (out,"RESOLUCION DE UN OBJETIVO POR EL METODO CLASICO           \n\n");
 fprintf (out,"N£mero total de operaciones BN1:  \t\t\t%d\n", st.BN_RU1_TECAt);
 fprintf (out,"N£mero de operaciones BN1 con ‚xito:  \t\t\t%d\n", st.BN_RU1_TECAe);
 fprintf (out,"N£mero total de operaciones BN2:  \t\t\t%d\n", st.BN_RU2t);
 fprintf (out,"N£mero de operaciones BN2 con ‚xito:  \t\t\t%d\n", st.BN_RU2e);

fprintf (out,"N£mero total de operaciones de instanciaci›n:  \t\t%d\n", st.instan);
fprintf (out,"N£mero total de operaciones de composici›n  :  \t\t%d\n", st.compos);
fprintf (out,"N£mero total de operaciones de unificaci¢n  :  \t\t%d\n", st.unifict);
fprintf (out,"N£mero de operaciones de unificaci¢n con ‚xito :  \t%d\n", st.unifice);*/
/*Chapuza para pasar pulsos a segundos.*/
   st.time=clock()-st.time;

segs = pulsos_a_segs(st.time);

fprintf (out,"\n====> Time used: (%-7.2f seg.)\n", segs);
/*fprintf (out,"Time used:  \t\t\t%-7lu (%-7.2f seg.)\n\n", st.time, segs);
fprintf(out,"\n\n\n\n\n\n");*/
}




/*************** ESTADISTICAS Y CALCULOS DE EFICIENCIA ****************/

/*inserta un programa en una lista ordenada por cobertura y optimalidad*/
void insl_ord(struct lprog **first,struct lprog **last,struct lprog *cprog)
{
 struct lprog *lpaux,*ant=NULL;
 /* struct lprog *lpg,*lpaux,*lpini=NULL,*ant=NULL*/
 /* struct prog *paux;*/

 for (lpaux=*first;lpaux;lpaux=lpaux->sig)
   {
     if ((lpaux->pro->nejp)>=(cprog->pro->nejp)) 
	  {	
	    if ((lpaux->pro->nejp)>(cprog->pro->nejp)) 
	      {
		if(lpaux==*first)
		  {
		    *first=cprog;
		    cprog->sig=lpaux;;
		  }
		else
		  {
		    ant->sig=cprog;
		    cprog->sig=lpaux;
		  }
		return;
	      }
	    else 
	      { 
		if (lpaux->pro->opt>cprog->pro->opt) 
		  {
		    if(lpaux==*first)
		      {
			*first=cprog;
			cprog->sig=lpaux;
		      }
		    else
		      {
			ant->sig=cprog;
			cprog->sig=lpaux;
		      }
		    return;
		  }
	      }
	  }			
     ant=lpaux;      
   }     
 ant->sig=cprog;
 *last=cprog;
 cprog->sig=NULL;
 /*anyadimos al final*/
 lpaux=*last;

 
 return;
}
