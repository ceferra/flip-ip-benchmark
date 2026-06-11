/**************************************************************************
**************************  ANALISIS SINTACTICO **************************
***************************************************************************
* FICHERO sintax.c: En este fichero se realizan todas las labores sintacticas.
* Analiza los terminos, ecuaciones, reglas, teorias, y objetivos. Genera tres
* estructuras estables: La lista de reglas que forman la teoria; la lista de
* simbolos de la teoria (signatura); la lista de ecuaciones que forman un
* objetivo. Los unicos puntos de entrada para este fichero son:
*
*		parser_teo();  Permite introducir las reglas que
*			      forman la teoria.
*		parser_goal(); Desempe¤a el mismo papel respecto a los
*			      objetivos.
*
**************************************************************************/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "const.h"
#include "estruc.h"
#include "glovar.h"

#define	LCAD	80001 /* Longitud buffer intermedio cad[]. */

/* Buffer interno para almacenar la entrada que se pretende analizar
e indices para recorrerlo. */
PRIVATE unsigned char cad[LCAD];
PRIVATE int i;

/* Prototipos de funciones externas, definidas en Procesos auxiliares. No
todas estas funciones son empleadas en "sintax.c". */
#include "proaux.h"

PRIVATE struct arbol *subterm();
PRIVATE struct funcs *ecufuncs(struct arbol *ecu, struct funcs **final);

/* Deteccion de un error sintactico */

PRIVATE void sintaxerror()
 { printf("\nError sintactico en la posicion %d (%c) \n",i,cad[i]);
   exit(1); }


/* Saltar blancos y \n*/

PRIVATE void sb()
{	for(;(cad[i]==' '||cad[i]=='\n'||cad[i]==10); i++);}


/* Analisis sintactico de un termino */

PRIVATE  struct arbol *term ()
{
 struct arbol *termaux; int j;
 sb();
 if(cad[i]=='(')
   {
     i++;
     termaux=term();
     sb();
     if (cad[i]!=')') sintaxerror();
     i++;
   }
  else if (isalnum(cad[i]))
	{
	  	termaux=nouarbol();
	   for(j=0,termaux->oc[j]=cad[i],j++,i++; (isalnum(cad[i]))&&(j<9);
		   termaux->oc[j]=cad[i],j++,i++);
	   for(termaux->oc[j]=0;isalnum(cad[i]); i++);
	  
	   sb();
	   if (cad[i]=='(')
		{
		  i++;
		  termaux->hijo=subterm();
		  sb();
		  if (cad[i]!=')') sintaxerror();
		  i++;
		}
	}
      else sintaxerror();
  return termaux;
}


/* Analisis sintactico de una lista de subterminos */

PRIVATE struct arbol *subterm()
{
 struct arbol *ecuaux;
 sb();
 ecuaux=term();
 sb();
 if(cad[i]==',')
   {
     i++;
     ecuaux->herm=subterm();
   };
 return ecuaux;
}


/* Analisis sintactico de una ecuacion: TERM = TERM */

PRIVATE struct arbol *ecuacion()
{
 struct arbol *termaux;
 sb();
 termaux=term();
 sb();
 if (cad[i]!='=') sintaxerror();
 i++;
 termaux->herm=term();
 return termaux;
}


/* Analisis sintactico de una secuencia de ecuaciones separadas por comas. */

PRIVATE struct arbol *body()
{
 struct arbol *ecuaux1, *ecuaux2;
 sb();
 ecuaux1=ecuacion();
 sb();
 ecuaux2=ecuaux1;
 while (cad[i]==',')
   {
     i++;
     ecuaux2->herm->herm=ecuacion();
     ecuaux2=ecuaux2->herm->herm;
   };
 return ecuaux1;
}

/* Analisis sintactico de una regla. Una regla tiene el siguiente
formato: CABEZA <= CUERPO, donde CABEZA es una ecuaci¢n, y CUERPO
es una secuencia posiblemente vac¡a de ecuaciones separadas por 
comas.  La funci¢n analiza la cadena cad[]. Los terminadores de una 
regla son los caracteres: '\0' , '\n'. */

PRIVATE struct arbol *regla()
{
 struct arbol *reglaux;
 sb();
 if ((cad[i]==0)||(cad[i]=='\n')) return NULL;
 reglaux=ecuacion();
 sb();
 if (cad[i]!='<') sintaxerror();
 i++;
 sb();
 if (cad[i]!='=') sintaxerror();
 i++;
 sb();
 if ((cad[i]!=0)&&(cad[i]!='\n')) reglaux->herm->herm=body();
 sb();
 if ((cad[i]!=0)&&(cad[i]!='\n')) sintaxerror();
 return reglaux;
}


/* Analiza la ultima regla leida y la inserta en la
lista global que enlaza todas las reglas de la teoria. */

PRIVATE void tratarteo(struct lista **ini, struct lista **fin)
{
  struct arbol *reglaux=NULL;

  if ((reglaux=regla())!=NULL)
     {
       if ((*ini)==NULL)
	{
	 if (((*ini)=(struct lista *)malloc(sizeof(struct lista)))==NULL)
				memerror();
	 (*fin)=(*ini);
	}
       else
	{
	 if (((*fin)->sig=(struct lista *)malloc(sizeof(struct lista)))==NULL)
				memerror();
	 (*fin)=(*fin)->sig;
	};
       (*fin)->ecu=reglaux;(*fin)->ecu->nejp=-1;(*fin)->sig=NULL;
      }
}


/* Analiza el £ltimo objetivo leido y lo inserta en la
lista global que enlaza todas las ecuaciones del objetivo. 
Los goal tiene que comenzar con "<=", despues de ese simbolo
sigue una sucesion de ecuaciones separadas por ",". */
  
PRIVATE void tratargoal(struct lista **ini, struct lista **fin)
{
   sb();
   /* if (cad[i]!='<') sintaxerror();
   i++;
   sb();
   if (cad[i]!='=') sintaxerror();
   i++;*/
   if (((*ini)=(struct lista *)malloc(sizeof(struct lista)))==NULL)
			memerror();
   (*fin)=(*ini);
   (*fin)->ecu=ecuacion();
   sb();
   while (cad[i]==',')
      { i++;
	if (((*fin)->sig=(struct lista *)malloc(sizeof(struct lista)))==NULL)
			memerror();
	(*fin)=(*fin)->sig;
	(*fin)->ecu=ecuacion();
	sb();
      };
   (*fin)->sig=NULL;
   if ((cad[i]!=0)&&(cad[i]!='\n')) sintaxerror();
}

/****************** GENERACION DE LA LISTA DE SIMBOLOS *****************
* Las funciones que se definen a continuacion tienen por objeto la
* generacion de la signatura asociada a la teoria. El principal papel que
* damos aqui a esta estructura es sintactico, pues nos servira para realizar
* un control de errores sintacticos adicionales.
**************************************************************************/


/* Devuelve 1 si un determinado simbolo de funcion se encuentra 
en una lista de simbolos (0 en otro caso). Dos simbolos se consideran
iguales si tienen el mismo nombre y aridad. Asi pues podran existir en la
lista de simbolos, que generemos, nodos con simbolos de igual nombre y
diferente aridad. Esto ultimo debera detectarse como error sintactico y
comunicarse al usuario. */

PRIVATE int esta(struct funcs *listsimb, struct funcs *simb)
{
 for (;listsimb!=NULL;listsimb=listsimb->sig)
     if (!strcmp(listsimb->nombre,simb->nombre) && 
	 (listsimb->aridad==simb->aridad)) break;
 if (listsimb!=NULL) return 1;
 else return 0;
}

/* Devuelve 1 si un determinado simbolo de funcion se encuentra 
en una lista de simbolos (0 en otro caso). Dos simbolos se consideran
iguales si tienen el mismo nombre. Asi pues, detectara las
apariciones de simbolos con igual nombre y diferente aridad. Esto 
ultimo debera detectarse como error sintactico y comunicarse al 
usuario. */

PRIVATE int esta1(struct funcs *listsimb, struct funcs *simb)
{
  if (simb==NULL) return 0;
  for (;listsimb!=NULL;listsimb=listsimb->sig)
    if (!strcmp(listsimb->nombre,simb->nombre)) break;
  if (listsimb!=NULL) return 1;
  else return 0;
}


/* Partiendo de un termino, devuelve una lista de todas las 
funciones con sus aridades, que aparecen en el mismo. Puede haber
nombres de simbolos repetidos con diferentes aridades. */

PRIVATE
struct funcs *termfuncs(struct arbol *term, struct funcs **final)
{
 struct arbol *termaux;
 struct funcs *simbaux1=NULL, *simbaux2=NULL, 
	      *simbaux3=NULL, *simbaux4=NULL;
 unsigned int i=0;

 if (term!=NULL)
  {
    if (!isupper(term->oc[0])) /*simbolo de funcion */
      {
	if ((simbaux1=(struct funcs *)malloc(sizeof(struct funcs)))==NULL)
				memerror();
	simbaux2=simbaux1;
	simbaux2->sig=NULL;
	strcpy(simbaux2->nombre,term->oc);
	for(i=0,termaux=term->hijo; termaux!=NULL; termaux=termaux->herm,i++);
	simbaux2->aridad=i;
	simbaux2->sig=termfuncs(term->hijo,&simbaux3);
	if (simbaux2->sig!=NULL) simbaux2=simbaux3;
      }

      simbaux3=termfuncs(term->herm,&simbaux4);

      if (simbaux3!=NULL)
			{
				if (simbaux1==NULL) simbaux1=simbaux3;
				else simbaux2->sig=simbaux3;
				simbaux2=simbaux4;
			}
  }
 (*final)=simbaux2;
 return simbaux1;
}				
   

/* Partiendo de una ecuacion, devuelve una lista de todas las 
funciones con sus aridades, que aparecen en la parte izquierda
y derecha de la ecuacion */

PRIVATE struct funcs *ecufuncs(struct arbol *ecu, struct funcs **final)
{ 
 struct arbol *derecha, *izquierda;
 struct funcs *simbaux1=NULL, *simbaux2=NULL, *simbaux3=NULL;
 
 if (ecu!=NULL)
   {
     izquierda=ecu; derecha=ecu->herm; ecu->herm=NULL;
     simbaux1=termfuncs(izquierda, &simbaux2);
     if (simbaux1==NULL) 
       { simbaux1=termfuncs(derecha, &simbaux2); (*final)=simbaux2;}
     else 
       { simbaux2->sig=termfuncs(derecha, &simbaux3); 
	 if (simbaux2->sig) (*final)=simbaux3; else (*final)=simbaux2;}
     ecu->herm=derecha;
   }
 return simbaux1;
}


/* Partiendo de una regla, devuelve una lista de todas las 
funciones con sus aridades, que aparecen en la ecuacion
cabeza y en las posibles ecuaciones del cuerpo de la misma. */

PRIVATE struct funcs *reglafuncs(struct arbol *regla, struct funcs **final)
{ 
 struct arbol *ecuaux, *resto;
 struct funcs *simbaux1=NULL, *simbaux2=NULL, *simbaux3=NULL;
 
 if (regla!=NULL)
   {
     ecuaux=regla; resto=regla->herm->herm; regla->herm->herm=NULL;
     simbaux1=ecufuncs(ecuaux, &simbaux2);
     if (resto)
	{ if (simbaux1==NULL) 
	   { simbaux1=reglafuncs(resto, &simbaux2); (*final)=simbaux2; }
	  else
	   { simbaux2->sig=reglafuncs(resto, &simbaux3); 
	     if (simbaux2->sig) (*final)=simbaux3; else (*final)=simbaux2;}
	  regla->herm->herm=resto;
	}
     else (*final)=simbaux2;
   }
 return simbaux1;
}


/* Genera la lista de simbolos (signatura) de la teoria. Toma como
argumento una lista de reglas y la direccion de un puntero que al
final del proceso guardara la direccion de la cola de la lista de
simbolos. Devuelve un puntero a la cabeza de la lista de simbolos. */

PRIVATE struct funcs *gensigna(struct lista *ini, struct funcs **sbfin)
{
	struct lista *listaux1=NULL;
	struct funcs *simbaux1=NULL, /* cabeza lista simbolos */
		     *simbaux2=NULL, /* cola lista simbolos */
		     *simbaux3=NULL, /* puntero a simbolo a insertar */
		     *simbaux4=NULL; /* auxiliar */

	for(listaux1=ini; listaux1!=NULL; listaux1=listaux1->sig)
	{
	    simbaux3=reglafuncs(listaux1->ecu, &simbaux4);
	    for (;simbaux3!=NULL;)
		if (esta(simbaux1,simbaux3))
		  { simbaux4=simbaux3; simbaux3=simbaux3->sig; free(simbaux4);}
		else
			if (simbaux1==NULL)
			   { simbaux1=simbaux3; simbaux2=simbaux1;
			     simbaux3=simbaux3->sig; simbaux1->sig=NULL; }
			else
		    	   { simbaux2->sig=simbaux3; simbaux3=simbaux3->sig;
			    simbaux2=simbaux2->sig; simbaux2->sig=NULL;}
	};
	(*sbfin)= simbaux2;
	return simbaux1;
}

/* Genera la lista de simbolos reescribibles de la teoria. Toma como
argumento una lista de reglas y la direccion de un puntero que al
final del proceso guardara la direccion de la cola de la lista de
simbolos. Devuelve un puntero a la cabeza de la lista de simbolos. */

PUBLIC struct funcs *gensimesc(struct lista *ini, struct funcs **sbfin)
{
  struct lista *listaux1=NULL;
  struct funcs *simbaux1=NULL,
    *simbaux2=NULL, 
    *simbaux3=NULL,
    *simbini=NULL;

  if ((simbaux1=(struct funcs *)malloc(sizeof(struct funcs)))==NULL)
    memerror();
  /* strcpy(simbaux1->nombre,"");*/
  simbaux1->aridad=0;
  simbaux1->sig=NULL;
  if (ini->ecu->oc[0]!='\0') simbaux3=simbaux1;
  else exit(0);
  for(listaux1=ini; listaux1!=NULL; listaux1=listaux1->sig)
    {
      strcpy(simbaux1->nombre,listaux1->ecu->oc);   
      if (!esta1(simbaux1,simbaux2))
	{
	  if (simbaux2==NULL)
	    {
	      simbaux2=simbaux1;
	      simbini=simbaux2;
	    }
	  else {
	    simbaux2->sig=simbaux1;
	    simbaux2=simbaux1;}
	  if ((simbaux1=(struct funcs *)malloc(sizeof(struct funcs)))==NULL)
	    memerror();
	  strcpy(simbaux1->nombre,"");
	  simbaux1->aridad=0;
	  simbaux1->sig=NULL;
	}

    }
     
  borrafun(simbaux1);
  (*sbfin)= simbini;
  return simbaux3;
}


/* Comprueba errores en una lista de simbolos. Si aparecen dos
simbolos con igual nombre en la lista generada, sera indicio de
que estos simbolos se han utilizado en diferentes puntos de la
teoria con distinta aridad. Esto se reporta como error
sintactico. Es el ultimo filtro que debe superar la teoria en su
analisis sintactico. 
Recibe como argumento la cabeza a una lista de simbolos. 
Retorna 1 si hay error, 0 en caso contrario.
Esta funcion tambien se utilizara en el analisis de objetivos. */

/* PRIVATE int errsigna(struct funcs *sbini) */
/* { */
/*    struct funcs *simbaux1; */
/*    for (simbaux1=sbini;simbaux1;simbaux1=simbaux1->sig) */
/* 	if (esta1(simbaux1->sig,simbaux1)) { */
/* 	  printf("El simbolo, [%s], se empleo con diferente aridad.\n", */
/* 							simbaux1->nombre); */
/* 	  return(1); */
/* 	}; */
/*    return(0); */
/* } */


/*  Detecta errores sintacticos en el objetivo introducido, no
achacables a la construccion de los terminos que lo componen.
Controla que una funcion se emplea con la aridad adecuada o, mas 
sencillamente, que el simbolo haya sido definido dentro de la teoria.
Genera una lista de simbolos asociados al objetivo y despues comprueba que
cada uno de estos simbolos esta en la lista de simbolos de la teoria
(funcini).
Se ha tomado la opcion de no ser tan riguroso en el tratamiento del
error. Simplemente se reporta. */

/* PRIVATE errgoal() */
/* { */
/* 	struct funcs *sbgoalini, *sbgoalfin, *simbaux; */

	/* generacion lista simbolos temporal asociada al objetivo
	actual. */
/* 	sbgoalini=gensigna(goalini, &sbgoalfin); */

	/* Primer filtro sintactico */
/* 	errsigna(sbgoalini); */

	/* Segundo filtro sintactico: Los simbolos deben estar definidos
	en la signatura introducida por la teoria. */
/* 	for (simbaux=sbgoalini;simbaux;simbaux=simbaux->sig)  */
/* 	  if (!esta(funcini,simbaux)) */
/* 	    printf("El simbolo [%s] no esta definido en la teoria.\n", */
/* 	    						simbaux->nombre); */
/* 	borrafun(sbgoalini); */
/* } */

/******************************************************************************
*
*		ANALISIS SINTACTICO DE TEORIAS Y OBJETIVOS.
*
*******************************************************************************/

/* Analisis sintactico de un conjunto de ecuaciones 
y generacion de la lista de simbolos */

PRIVATE void parser_gen(int caso,char *fitxer)
{
 FILE *in;
  char filein[800];

  /* Acciones para eliminar las estructuras relacionadas con la teoria anterior.  Se elimina la lista listaini, y la lista funcini. */
  i=0;
  cad[0]='\0'; semilla=0;
  switch (caso)
  {
  case  1:{
    if (listaini) { borralis(listaini); listaini=NULL; listafin=NULL;
    borrafun(funcini); funcini=NULL; funcfin=NULL;
    borrafun(funescini);funescini=NULL;funescfin=NULL;}
    break;}
  case 2:{
    if (ejempini) { borralis(ejempini); ejempini=NULL; ejempfin=NULL;};
    break;}
  case 3:{
    if (ejemnini) { borralis(ejemnini); ejemnini=NULL; ejemnfin=NULL;};
    break;}
  }


  /*  printf("\n\n\nENTRADA: Introduzca el nombre del fichero que contiene las ecuciones\n");*/
  /*  printf("(Pulse RETURN si desea introducirla por teclado)\n:");*/
  /* fgets(filein,sizeof(filein),stdin);*/
  /*gets(filein);*/
  strcpy(filein,fitxer);
  /*  printf("%s",filein);*/
  if (filein[0])
   {
    if ((in=fopen(filein,"rt"))==NULL)
	{ printf("Error al abrir el fichero %s", filein); exit(1); }
    switch (caso)
      {
      case 1:{
	for (fgets((char *) cad,(LCAD-1),in),i=0;!feof(in);fgets((char *) cad,(LCAD-1),in),i=0)
	  tratarteo(&listaini, &listafin);
	break;
      }
      case 2:
	{
	  i=0;
	  cad[i]=fgetc(in);
	  i++ ;
	  while (!feof(in))
	    {
	      if (i>=LCAD-1)
		{ printf("Error: fichero de ejemplos demasiado grande (limite %d bytes)\n",
			 LCAD-1); exit(1); }
	      cad[i]=fgetc(in);
	      i++ ;
	    }
	  cad[i-1]='\0';
	  i=0;
	  /*fgets((char *) cad, (LCAD-1), in);*/
	  
	  /* Analisis sintactico del objetivo y generacion de su lista de ecuaciones. */
	  tratargoal(&ejempini, &ejempfin);
	  /* Ultimo filtro para errores sintacticos */
	  /*	errgoal();*/
	  break;
	}
      case 3:
	{
	  i=0;
	  cad[i]=fgetc(in);
	  i++ ;
	  while (!feof(in))
	    {
	      if (i>=LCAD-1)
		{ printf("Error: fichero de ejemplos demasiado grande (limite %d bytes)\n",
			 LCAD-1); exit(1); }
	      cad[i]=fgetc(in);
	      i++ ;
	    }
	  cad[i-1]='\0';
	  i=0;
	  /*	fgets((char *) cad, (LCAD-1), in);*/
	  /* Analisis sintactico del objetivo y generacion de su lista de ecuaciones. */
	  tratargoal(&ejemnini, &ejemnfin);
	  /* Ultimo filtro para errores sintacticos */
	  /*	errgoal();*/
	  break;
	}
      }
    fclose(in);
   }
  else
    {
      if (caso==1){
	printf("\nIntroduzca cada regla de la teoria finalizando con un return\n");
	printf("cada una de ellas. La ultima regla sera la vacia.\n");
	printf("El formato de una regla es: CABEZA <= CUERPO , donde CABEZA es \n");
	printf("una ecuacion, y CUERPO una secuencia (posiblemente vacia) de \n");
	printf("ecuaciones separadas por comas. \n\n");
	for (i=0;fgets((char *) cad,(LCAD-1),stdin)!=NULL && cad[0]!='\n';
	     i=0) tratarteo(&listaini, &listafin);
      }
    }

  if (caso==1){
    /* Generacion de la lista de simbolos y ultimo filtro de
       errores sintacticos. */
    funcini=gensigna(listaini, &funcfin);
    funescini=gensimesc(listaini,&funescfin);
    /*    if (errsigna(funcini)) exit(1);*/ /* Opcion muy rigurosa, terminar. */
    
    /* Fichero estandar para la salida de resultados. */
    /*    printf("\nSALIDA: Introduzca el nombre del fichero ");
    printf("donde se imprimiran los resultados\n");
    printf("(Pulse RETURN si desea que estos se muestren por pantalla)\n:");*/
    /*    fgets(fileout,sizeof(fileout),stdin);*/
    /*    gets(fileout);
    if (fileout[0]==0) out=stdout;
    else if ((out=fopen(fileout,"wt"))==NULL)
    { printf("Error al abrir el fichero %s", fileout); exit(1); };*/
  }
}

PUBLIC  void parser_teo(char fitxer[])
{parser_gen(1,fitxer);}

/* el argumento de entrada indican si son ejmplos positivos o negativos*/
PUBLIC void parser_goal(int sel, char fitxer[])
{if (sel==1)  parser_gen(2,fitxer);
else parser_gen(3, fitxer);
}

