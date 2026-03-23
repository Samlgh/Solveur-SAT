// #include "sat_q1.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 10
typedef int32_t lit;
typedef uint16_t var;

typedef struct Variable {
    int8_t assign; // -1 unassigned, 0 false, 1 true
} Variable;

typedef struct Clause {
    size_t size;
    lit lits[];
} Clause;

typedef struct Formula {
    size_t nvars;
    size_t nclauses;
    size_t capacity;

    Clause** clauses;
    Variable* vars;

    var* assigned;
    size_t nassigned;
} Formula;

/*---------------------------------
            Exercice 1
-----------------------------------*/

/**
 * Fonction pour allouer et intialiser une Clause.
 * @param size le nombre de littÃ©raux dans la clause
 * @param lits le tableau des littÃ©raux qui seront copiÃ©s dans la clause
 * @return un pointeur var la clause crÃ©Ã©e
 */
Clause* clause_new(size_t size, lit lits[static size]){
    if(size == 0) {printf("Erreur : clause_new\n"); return NULL;}

    //allocation de la structure et du tableau
    Clause* clause = (Clause*)malloc(sizeof(Clause) + size*sizeof(lit));
    if (clause == NULL) {printf("Erreur : clause_new\n"); return NULL;} 

    clause->size = size;
    for(size_t i = 0; i<size; i++){
        clause->lits[i] = lits[i];
    }

    return clause;
}

/**
 * Fonction pour allouer et intialiser une Formule.
 * Une formule aura une capacitÃ© de 10 clause et si elle devient pleine alors la capacitÃ© sera augmentÃ©e par incrÃ©ment de 10
 * @param nvars le nombre de variables utilisÃ©es dans la formule
 * @return un pointeur var la formule crÃ©Ã©e
 */
Formula* formula_new(size_t nvars){

    Formula* Fmula = (Formula*)malloc(sizeof(Formula));
    if (Fmula == NULL) {printf("Erreur : formula_new(Fmula)\n"); return NULL;}

    Fmula->nvars = nvars;
    Fmula->nclauses = 0;
    Fmula->capacity = CAPACITY;

    Fmula->clauses = (Clause**)malloc(Fmula->capacity*sizeof(Clause*));
    if (Fmula->clauses == NULL) {
        printf("Erreur : formula_new(clauses)\n");
        free(Fmula);
        return NULL;
    }
    //+1 car vars va de 1 jusqu'a nvars(inclu)
    Fmula->vars = (Variable*)malloc((nvars+1)*sizeof(Variable));
    if (Fmula->vars == NULL) {
        printf("Erreur : formula_new(vars)\n");
        free(Fmula->clauses);
        free(Fmula);
        return NULL;
    }
    for(size_t i = 0; i<=nvars; i++){
        Fmula->vars[i].assign = -1;
    }

    Fmula->assigned = (var*)malloc((nvars)*sizeof(var));
    if (Fmula->assigned == NULL) {
        printf("Erreur : formula_new(assigned)\n");
        free(Fmula->clauses);
        free(Fmula->vars);
        free(Fmula);
        return NULL;
    }
    Fmula->nassigned = 0;

    return Fmula;
}

void formula_free(Formula* f){
    if (f == NULL) {return;} 

    for(size_t i = 0; i<f->nclauses; i++){
        free(f->clauses[i]);
    } 
    free(f->clauses);
    
    free(f->vars);
    free(f->assigned);

    free(f);
}

void formula_add_clause(Formula* f, Clause* c){
    if (f == NULL || c == NULL) {printf("Erreur : formula_add_clause\n"); return;}

    if(f->capacity == f->nclauses){
        f->capacity+=CAPACITY;

        Clause** nv_clauses = (Clause**)realloc(f->clauses, (f->capacity)*sizeof(Clause*));
        if(nv_clauses == NULL){
            printf("Erreur : formula_add_clause\n");
            f->capacity-=CAPACITY;
            return;
        }

        f->clauses = nv_clauses;
    } 

    f->clauses[f->nclauses] = c;
    f->nclauses++;
}

int8_t lit_eval(Formula* f, lit l);

int8_t clause_eval(Formula* f, Clause* c);

bool formula_eval(Formula* f);

bool assign(Formula* f, var v, bool value);

bool formula_naive_solve(Formula* f);

/////////////////////
// Fonctions d'E/S
////////////////////

Formula* read_cnf(const char* fname)
{

    FILE* f = fopen(fname, "r");
    if (!f) {
        perror("fopen");
        exit(1);
    }

    size_t nvars = 0, nclauses = 0;
    char line[4096]; // choix arbitraire d'un buffer de 4ko

    /* cerche la ligne qui commence par p et rÃ©cupÃ¨re le nb de variable et de clauses */
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == 'c')
            continue;
        if (line[0] == 'p') {
            if (sscanf(line, "p cnf %zu %zu", &nvars, &nclauses) == 2)
                break;
        }
    }
    if (nvars <= 0 || nclauses <= 0) {
        fprintf(stderr, "Invalid DIMACS header\n");
        exit(1);
    }

    Formula* res = formula_new(nvars);

    /* read clauses */
    size_t maxlen = nvars; // une clause a au plus nvar litteraux
    int32_t lits[maxlen];
    size_t cidx = 0;
    while (fgets(line, sizeof(line), f)) { // cidx < nclauses &&
        if (line[0] == 'c' || line[0] == 'p')
            continue;
        size_t lidx = 0;
        uint32_t lit = 1;
        char* pos = line;
        while (lidx < maxlen) {
            int n;
            if (sscanf(pos, " %d%n", &lit, &n) != 1)
                break;
            pos += n;
            if (lit == 0)
                break; // end of the clause
            lits[lidx++] = lit;
        }
        if (lidx >= maxlen) {
            fprintf(stderr, "Clause too long %zu (/%zu)\n", lidx, maxlen);
            exit(1);
        } else if (lidx == 0)
            continue; /* skip empty lines */
        cidx++;

        Clause* c = clause_new(lidx, lits);
        formula_add_clause(res, c);
    }
    if (cidx != nclauses) {
        fprintf(stderr, "Warning: read %zu clauses, header said %zu\n", cidx, nclauses);
    }
    fclose(f);
    return res;
}

int main(void) {
    printf("==========================================\n");
    printf("            TEST UNITAIRE                 \n");
    printf("==========================================\n\n");

    //utilisation de formula_new
    printf("1. Création d'une formule (20 vars)\n");
    Formula* f = formula_new(20);
    printf("    -> Formule créee : avec comme capacité init : %zu\n", f->capacity);

    //utilisation de formula_add_clause
    printf("\n2. Ajout d'une 1er clause (2 lits)\n");
    lit lits1[] = {1, -2};
    formula_add_clause(f, clause_new(2, lits1));
    printf("    -> Clause ajoutée. Nb clauses : %zu\n", f->nclauses);

    printf("\n3. Ajout d'une 2eme clause (10 lits)\n");
    lit lits2[] = {1, -2, 3, -4, 5, -6, 7, -8, 9, -10};
    formula_add_clause(f, clause_new(10, lits2));
    printf("    -> Clause ajoutée. Nb clauses : %zu\n", f->nclauses);

    //utilisation de formula_add_clause(reallocation)
    printf("\n4. Test de réallocation\n");
    printf("    -> Ajout de clauses supplémentaires pour dépasser 10\n");
    
    //ajout de 9 clauses
    for (int i = 0; i<9; i++) {
        lit tmp[] = {1, 2}; 
        formula_add_clause(f, clause_new(2, tmp));
    }

    printf("    -> Nb clauses total : %zu\n", f->nclauses);
    printf("    -> Nouvelle capacité : %zu\n", f->capacity);

    if (f->capacity > 10) {printf("    -> SUCCES : La capacité a augmenté\n");} 
    else {printf("    -> ECHEC : La capacité n'a pas bougé\n");}

    //utilisation de formula_free
    printf("\n5. Libération de la mémoire\n");
    formula_free(f);
    printf("    -> Mémoire liberée\n");

    printf("\n==========================================\n");
    printf("             TEST TERMINE                 \n");
    printf("==========================================\n");

    return 0;
}
