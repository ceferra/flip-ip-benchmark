/************************************************************************/
/*********************   PROGRAMA PRINCIPAL  ***************************/
/************************************************************************/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "getopt.h"
#include <limits.h>
#include "const.h"
#include "estruc.h"
#undef EXTERN
#define EXTERN
#include "glovar.h"
#include "proaux.h"


extern void parser_teo(char fitxer[]);
extern void parser_goal(int sel, char fitxer[]);
extern void verlis(char *mensa, struct lista *ini);
extern void oe();
extern void fe();
extern void resob_cla();
extern void resob_sem();
extern struct lista *flat(struct lista* obj, struct lista **final);
extern void ver_st();
extern void agp98(struct arbol *ini);
extern void cob_regla();
extern void cob_prog();
extern void borralis(struct lista *lisini);
/*extern void init_loop(struct lista *ejp,struct lista *ejn);*/
extern void main_loop();
extern void inv_narr();

/* Constantes para propiciar la traza o no de los calculos que se
efectuan durante la ejecucion del programa. */

#define NTRACE  0       /* No Trazar los calculos */
#define STRACE  1       /* Si Trazar los calculos */
int traceaux;
struct arbol *arb1=NULL;
PRIVATE void toma(int *opcion);
PRIVATE void trazar();
PRIVATE void usage(char *prog, char *opt);





int main(int argc, char **argv)
{    
   
  /*  int opcion = 0;*/
  int arg,i;
 printf("\n######################### FLIP System (v0.7) ##########################\n\n");
  listaini=NULL;
  bkg=0; 
  out=stdout;
  trace = NTRACE;
  terminacion=1;
  union1=0;
  ninv_bkg_tipo=1;
  mul_inv_nar=0;
  stop_now=0;
  prof=19;
  msteps=10;
  /* parser de las opciones*/
  while ((arg = getopt(argc, argv, "tb:uenfp:s:?")) != EOF)
    {
           switch (arg)
	{
	case 't':
	  terminacion = 0;
	  break; 
	  

	case 'b':
	  parser_teo(optarg);
	  break;
	   
	case 'u':
	  union1=1;
	  break;
	    
	case 'e':
	  ninv_bkg_tipo=0;
	  break;
	  
	case 'n':
	  mul_inv_nar=1;
	  break;

	case 'f':
	  stop_now=1;
	  break;

	case 'p':
	  for(i=0;optarg[i];i++)
	    if (!isdigit(optarg[i])) usage(argv[0],"invalid value in option 'p'");
	  prof=strtol(optarg, (char **)NULL, 10);
	  /*
	  if ((prof==LONG_MIN)||(prof==LONG_MAX)) 
	  usage(argv[0],"invalid value in option 'p'");*/
	  break;
	  
	case 's':
	   for(i=0;optarg[i];i++)
	    if (!isdigit(optarg[i])) usage(argv[0],"invalid value in option 's'");
	  msteps=strtol(optarg, (char **)NULL, 10);
	  break;
	  

	case '?':
	  usage(argv[0], NULL);
	  break;
	  }
	  }
 /*
  * Process the remaining command line arguments.
  */


  if (argv[optind]) parser_goal(1,argv[optind++]);
  else usage(argv[0],"Incorrect number of parameters");

  if (argv[optind]) parser_goal(2,argv[optind++]);
  if (optind != argc) usage(argv[0], "Extra arguments were specified.");

 start_st(0);	
  main_loop();
  ver_st();
  stop_st();
  ver_st();
                       



  /*   while (opcion!=0xF) */
/*       { */
/*       printf("\t\tPROGRAMACION CON LOGICA ECUACIONAL"); */
/*       printf("\n\tTEORIA."); */
/*       printf("\n\t........................................................."); */
/*       printf("\n\t0 Introducir teoria"); */
/*       printf("\t\t1 Visualizar teoria\n"); */
      
/*       printf("\n\tEJEMPLOS."); */
/*       printf("\n\t........................................................."); */
/*       printf("\n\t4 Introducir ejemplos positivos"); */
/*       printf("\t5 Visualizar ejemplos positivos\n"); */
/*       printf("\n\t6 Introducir ejemplos negativos"); */
/*       printf("\t7 Visualizar ejemplos negativos\n"); */
/*       printf("\n\tCOMPUTO."); */
/*       printf("\n\t........................................................."); */
/*       printf("\n\t8 Resolucion del objetivo:"); */
/*       printf("\t9 Comprobar Reglas"); */
/*       printf("\n\t  Metodo Clasico\n"); */
/*       printf("\n\t10 Aplanar el objetivo\n"); */
      
/*       printf("\n\t........................................................."); */
/*       printf("\n\t11 Trazar Si / Trazar No"); */
/*       printf("\t12 Estadisticas"); */
/*       printf("\n\n\t........................................................."); */
/*       printf("\n\tF FINALIZAR LA SESION\n"); */
/*       printf("\n\t\t\tElija opcion..."); */
/*       toma(&opcion); */
      
/*       switch (opcion) */
/*       {	 */
/*       case 0: 	parser_teo(); break; */
/*       case 0x1:	verteo();verfuncs(funescini);agp98(listaini->ecu); break; */
  /*       case 0x2:*/   
                  /*cobb_prog(); break;*/ 
  
  /*         { */
/* 						main_loop(); */
/* 						break; */
/* 					} */
/* 	   case 0x3: 	inv_narr(ejempini->ecu,ejemnini->ecu); break; */
/* 	   case 0x4: 	parser_goal(1); break; */
/* 	   case 0x5: 	verlis("\n\nOBJETIVO: <=\n", ejempini); break; */
/* 	   case 0x6: 	parser_goal(2); break; */
/* 	   case 0x7: 	verlis("\n\nOBJETIVO: <=\n", ejemnini); break; */
/* 	   case 0x8: 	resob_cla(); break; */
/* 	   case 0x9: 	cob_regla(); break; */
/* 	   case 0x10:   fgoalini=flat(ejempini,&ejempfin);  */
/* 	                fprintf(out,"\n\n\n\n"); */
/* 	                verlis("\n\nOBJETIVO APLANADO: <=\n",fgoalini); */
/* 			fprintf(out,"\n\n\n\n"); */
/* 			borralis(ejempini); */
/* 			break; */
/* 	   case 0x11:   trazar(); break; */
/* 	   case 0x12:   ver_st(); break; */
	  
/* 	   case 0xF: 	if (out!=NULL) fclose(out);  */
/* 	                exit(0); */
/* 	   } */
/* 	printf("\n\n\t\tPulse RETURN para continuar...");  */
/* 	getchar(); */

 
     
    

return 0;
}

/* Este procedimiento es necesario unicamente por las
peculiaridades de la funcion getchar() y la E/S con buffer de la
libreria estandar, lee en un buffer interno todos los caracteres
incluido el \n. */

PRIVATE void toma(int *op)
{
  scanf("%x", op);
  while ( (((*op)<0) || ((*op)>0x9)) && ((*op)!=0x10) &&
		((*op)!=0x11) && ((*op)!=0x12) && ((*op)!=0xF) )
	scanf("%x", op);
  /* Lee el nueva linea. Ademas, si alguien mete mas caracteres como
  opcion solo tendra en cuenta el primer numero. */
  while(getchar() != '\n');

}


/* Pone, alternativamente, el valor de la variable global trace a trazar
o no trazar. */

PRIVATE void trazar()
{
	if (trace) trace = NTRACE;
	else trace = STRACE;
}

PRIVATE void usage(char *prog, char *opt)
{
  if (opt)
    {
      fprintf(stderr, "%s: %s\n", prog, opt);
    }
  fprintf(stderr, "usage: %s [-t] [-b background_file] [-u] [-e] [-n] [-f] [-p depth] [-s steps] positive_examples_file [negative_examples_file]\n", prog);
  fprintf(stderr, "    -t          Switches off the equation termination filter.\n");
  fprintf(stderr, "    -b file     Uses the specified file as the background knowledge.\n");
  fprintf(stderr, "    -u          Uses the union operator in the first step.\n");
  fprintf(stderr, "    -e          Introduces the Background functions in the examples.\n");
  fprintf(stderr, "    -n          Inverse narrowing with full program clausules combination.\n");
  fprintf(stderr, "    -f          Stops inmediately when is found a program tha covers all the examples.\n");
  fprintf(stderr, "    -p depth    Depth limit of the narrowing solver(default 19).\n");
  fprintf(stderr, "    -s steps    Maximum number of steps of the main induction loop(default 10).\n");
 
  exit(1);
}


