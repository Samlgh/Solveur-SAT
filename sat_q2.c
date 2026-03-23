// #include "sat_q1.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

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

/*---------------------------------
            Exercice 2
-----------------------------------*/

int8_t lit_eval(Formula* f, lit l){
    if (f == NULL) {printf("Erreur : lit_eval\n"); return -1;}
    if (abs(l) == 0 || abs(l)>f->nvars) {printf("Erreur : lit_eval(l)\n"); return -1;}

    if(f->vars[abs(l)].assign == -1) {return -1;}  

    //voir le signe de l pour inverser ou non sa valeur assignee
    if(l > 0) {return f->vars[abs(l)].assign;} 
    else{
        if(f->vars[abs(l)].assign == 0) {return 1;} 
        else {return 0;} 
    } 
}

int8_t clause_eval(Formula* f, Clause* c){
    if (f == NULL || c == NULL) {printf("Erreur : clause_eval\n"); return -1;}
    bool non_assigner = false;

    for(size_t i = 0; i<c->size; i++){
        //si une variable est vrai, toute la clause est vraie
        if(lit_eval(f, c->lits[i]) == 1) {return 1;} 
        if(lit_eval(f, c->lits[i]) == -1) {non_assigner = true;}
    }

    if(non_assigner) {return -1;}

    return 0;
}

bool formula_eval(Formula* f){
    if (f == NULL) {printf("Erreur : formula_eval\n"); return false;}

    for(size_t i = 0; i<f->nclauses; i++){
        //si une clause est faux, alors la formule (CNF) est fausse
        if(clause_eval(f, f->clauses[i]) != 1) {return false;}
    }

    return true;
}

bool assign(Formula* f, var v, bool value){
    if (f == NULL) {printf("Erreur : assign\n"); return false;}
    if(v == 0 || v>f->nvars) {printf("Erreur : assign(v)\n"); return false;} 
    
    if(f->vars[v].assign == -1){
        f->vars[v].assign = value;
        f->assigned[f->nassigned] = v;
        f->nassigned++;
        return true;
    }

    if(f->vars[v].assign != value) {return false;}

    return true;
}

bool formula_naive_solve(Formula* f){
    if (f == NULL) {printf("Erreur : formula_naive_solve\n"); return false;}
    if(f->nvars>=64) {printf("Erreur : formula_naive_solve(nvars)\n"); return false;} 

    uint64_t IteAffec = 1ULL << (f->nvars);

    for(uint64_t i = 0; i<IteAffec; i++){
        /*for(size_t y = 1; y<=f->nvars; y++){
            f->vars[y].assign = -1;
        }
        f->nassigned = 0;*/

        for(size_t j = 0; j<f->nvars; j++){
            bool val = (i>>j) & 1ULL;
            //assign(f, j+1, val);
            
            //assignation a la main en ecrasant les precedente
            f->vars[j+1].assign = val;
        } 

        if(formula_eval(f)){
            printf("Solu trouvée : %lu\n", i);
            return true;
        } 
    } 

    printf("Solu non trouvée\n");
    return false;
}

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

int main(int argc, char* argv[argc]) {
    if (argc < 2) {
        printf("Erreur : nombreux d'arguments invalide\n");
        return 1;
    }

    printf("===================================================\n");
    printf("           SAT-SOLVER : MODE NAIF                  \n");
    printf("===================================================\n");

    clock_t debut_lect = clock();
    Formula* f = read_cnf(argv[1]);
    clock_t fin_lect = clock();

    if (f == NULL) {
        printf("Erreur : lecture du fichier\n");
        return 1;
    }

    //infos en plus
    size_t nvars = f->nvars;
    size_t comb = pow(2.0, (double)nvars);
    double duree_lect = (double)(fin_lect - debut_lect) / CLOCKS_PER_SEC;

    printf("[INFO] Fichier chargé     : %s\n", argv[1]);
    printf("[INFO] Variables          : %zu\n", nvars);
    printf("[INFO] Combinaisons à testées (max) : %zu\n", comb);
    printf("---------------------------------------------------\n\n");

    printf(">> Lancement de la résolution...\n");
    clock_t debut_resol = clock();
    
    //utilisation de formula_naive_solve (qui utilise les autres fonctions)
    bool Fmula_sat = formula_naive_solve(f);
    
    clock_t fin_resol = clock();

    if (Fmula_sat) {
        printf("   -> RESULTAT : SATISFIABLE (Solu trouvée)\n");
        
        //affichage de la liste solu
        printf("   -> Liste  : [");
        for (size_t i = 1; i<=f->nvars; i++) {
            printf("%d", f->vars[i].assign);
            if (i<f->nvars) printf(","); 
        }
        printf("]\n");
    }
    else {printf("   -> RESULTAT : INSATISFIABLE (Aucune solu)\n");}

    //calcul du temps
    double duree_resol_s = (double)(fin_resol - debut_resol) / CLOCKS_PER_SEC;
    int resol_min = duree_resol_s / 60;
    double resol_sec = duree_resol_s - resol_min * 60;

    printf("\n===================================================\n");
    printf("                  RAPPORT DE TEMPS                 \n");
    printf("===================================================\n");
    printf("|     Temps de lecture       |   %fs        |\n", duree_lect);
    printf("|     Temps de résolution    |   %02dmin %06.3fs    |\n", resol_min, resol_sec);
    printf("===================================================\n");

    formula_free(f);
    return 0;
}

