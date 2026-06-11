/*************************************************************************
* FICHERO proaux.h : Definicion de los prototipos de funcion; puntos de
* entrada del fichero proaux.c . 
*************************************************************************/

/*********************  GESTION DE LA MEMORIA  *********************/

extern void memerror();
extern void borraecu(struct arbol *ecu);
extern void borralis(struct lista *lisini);
extern void borrafun (struct funcs *simbini);
extern void borraocu(struct lista *ocuini);
extern void borraocus (struct ocus *ocuini);
extern void borraocus_rep(struct ocus_rep *ocuini);
extern void borrasub (struct subs *alfa);
extern void borrastat(struct stat *est);
extern void borraTinter(struct stat *est);
extern void borratocu (struct tocur *ocuini);
extern void borraprog (struct prog *pg);
extern void borralisub(struct lisub *listasub);
extern struct oc_pos *nouoc_pos();
extern struct lista *noulista();
extern struct arbol *nouarbol();
extern struct prog *nouprog();
extern struct lprog *noulprog();
extern struct arbol *copiecu (struct arbol *term);
extern void   *copiterm (struct arbol *term);
extern struct lista *copilis(struct lista *lis);
extern struct subs  *copisub(struct subs *sub);
extern struct stat *copistat(struct stat *est);
extern struct oc_pos *copioc_pos(struct oc_pos *pos);
/***************************  VISUALIZACION **************************/

extern void verterm(struct arbol *term);
extern void verteo();
extern void verocu(char *mensa, struct lista *ini);
extern void verecu1(struct arbol *ecu);
extern void verecu(struct arbol *ecu);
extern void verfuncs(struct funcs *sub);
extern void verlis(char *mensa, struct lista *ini);
extern void printlis(struct lista *ini);
extern void verunif(struct subs *alfa);
extern void verestado(struct stat *estado);

/**************************   OCURRENCIAS   *****************************/
  extern struct oc_pos *ocu_pos(struct arbol *ecu,struct arbol *ocur);
/*extern struct arbol *ret_ocu_pos(unsigned int pos,struct arbol *ecu);*/
extern struct arbol *ret_ocu_pos(struct oc_pos *pos,int val,struct arbol *ecu);
extern struct arbol *modifica (struct arbol *ecu, 
			struct arbol *viejo, struct arbol *nuevo);
extern struct ocus *list_ocu(struct lista *ocub,struct arbol *ecu);

extern int comp_arb(struct arbol *viejo, struct arbol *nuevo);
extern struct arbol *modifica2 (struct arbol *ecu, 
			struct arbol *viejo, struct arbol *nuevo);
extern int comp_arb(struct arbol *viejo, struct arbol *nuevo);


extern void repet_ocu(struct ocus *inicial, struct ocus_rep **final,struct arbol *ec);
extern struct lista *ocubas(struct arbol **ecu, struct lista **final);
extern struct lista *ocubas_solo_var(struct arbol **ecu, struct lista **final);
extern struct lista *ocubas_var(struct arbol **ecu, struct lista **final);
/*************************   ESTANDARIZACION   **************************/
extern void fresh(char *var);
extern void cambiar(struct arbol *ecu, char *antigua, char *nueva);
extern struct arbol *estandar(struct arbol *ecu);

extern void norm_ecu(struct arbol *ecu,struct list_var **lvar);
/**************** CALCULO DE ECUACIONES PLANAS ******************************/
extern int esvar(struct arbol *term);
extern struct lista *flat(struct lista* obj, struct lista **final);

/*************** ESTADISTICAS Y CALCULOS DE EFICIENCIA ****************/
extern void start_st(char metodo); 
extern void stop_st(); 
extern void ver_st();

/************************************************************************/
extern void insl_ord(struct lprog **first,struct lprog **last,struct lprog *cprog);
