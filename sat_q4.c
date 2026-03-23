// #include "sat_q1.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 10
typedef int32_t lit;
typedef uint16_t var;

typedef struct Clause {
    size_t size;
    size_t var_ind1;
    size_t var_ind2;
    lit lits[];
} Clause;

typedef struct WatchNode {
    Clause* clause;
    struct WatchNode* next;
    size_t lit_idx; // position du littéral surveillé dans clause->lits
} WatchNode;

typedef struct Variable {
    int8_t assign; // -1 unassigned, 0 false, 1 true
    WatchNode* node_pos;
    WatchNode* node_neg;
} Variable;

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
    if(size == 0) {printf("Erreur : clause_new"); return NULL;} 

    //allocation de la structure et du tableau
    Clause* clause = (Clause*)malloc(sizeof(Clause) + size*sizeof(lit));
    if (clause == NULL) {printf("Erreur : clause_new(clause)\n"); return NULL;}

    clause->size = size;
    for(size_t i = 0; i<size; i++){
        clause->lits[i] = lits[i];
    }

    clause->var_ind1 = 0;

    if(size == 1) {clause->var_ind2 = 0;} 
    else {clause->var_ind2 = 1;}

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
    
    for(size_t i = 0; i<=f->nvars; i++){
        WatchNode* cur = f->vars[i].node_pos;
        while(cur != NULL){
            WatchNode* pro = cur->next;
            free(cur);
            cur = pro;
        } 

        cur = f->vars[i].node_neg;
        while(cur != NULL){
            WatchNode* pro = cur->next;
            free(cur);
            cur = pro;
        }
    } 

    free(f->vars);
    free(f->assigned);

    free(f);
}

void watchnode_create_and_insert(Formula* f, Clause* c, size_t watch_idx){
    if (f == NULL || c == NULL) {printf("Erreur : watchnode_create_and_insert\n"); return;}

    if(watch_idx >= c->size) {printf("Erreur : watchnode_create_and_insert(watch_idx)\n"); return;} 
    lit l = c->lits[watch_idx];

    WatchNode* Wnode = (WatchNode*)malloc(sizeof(WatchNode));
    if(Wnode == NULL) { printf("Erreur : watchnode_create_and_insert(Wnode)\n"); return;} 

    Wnode->clause = c;
    Wnode->lit_idx = watch_idx;

    //on met Wnode au debut de la liste souhaitee
    if(l > 0){
        Wnode->next = f->vars[abs(l)].node_pos;
        f->vars[abs(l)].node_pos = Wnode;  
    } 
    else{
        Wnode->next = f->vars[abs(l)].node_neg;
        f->vars[abs(l)].node_neg = Wnode;
    } 
} 

void formula_add_clause(Formula* f, Clause* c){
    if (f == NULL || c == NULL) {printf("Erreur : formula_add_clause\n"); return;}

    if(f->capacity==f->nclauses){
        f->capacity+=CAPACITY;

        Clause** nv_clauses = (Clause**)realloc(f->clauses, f->capacity*sizeof(Clause*));
        if(nv_clauses == NULL) {
            printf("Erreur : formula_add_clause(nv_clauses)\n");
            f->capacity-=CAPACITY;
            return;
        }

        f->clauses = nv_clauses;
    } 

    watchnode_create_and_insert(f, c, c->var_ind1);
    watchnode_create_and_insert(f, c, c->var_ind2);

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
    if(f->nvars>64) {printf("Erreur : formula_naive_solve(nvars)\n"); return false;} 

    uint64_t IteAffec = 1ULL << (f->nvars);

    for(uint64_t i = 0; i<IteAffec; i++){

        for(size_t j = 0; j<f->nvars; j++){
            //assignation a la main en ecrasant les precedente
            f->vars[j+1].assign = (i>>j) & 1ULL;
        } 

        if(formula_eval(f)){
            printf("Solu trouvée : %lu\n", i);
            return true;
        } 
    } 

    printf("Solu non trouvée\n");
    return false;
}

/*---------------------------------
            Exercice 3 
(avec watchnode_create_and_insert et les modifs)
-----------------------------------*/

bool update_watched(Formula* f, var v){
    if (f == NULL) {printf("Erreur : update_watched\n"); return false;}
    if(v == 0 || v>f->nvars) {printf("Erreur : update_watched(v)\n"); return false;} 

    //regarde quelle liste on doit verifier
    WatchNode* list_a_verifier = NULL;
    if(f->vars[v].assign == 1) {list_a_verifier = f->vars[v].node_neg;} 
    else {list_a_verifier = f->vars[v].node_pos;} 

    WatchNode* prev = NULL;

    while(list_a_verifier != NULL){
        WatchNode* pro = list_a_verifier->next;
        Clause* c = list_a_verifier->clause;
        size_t idx = list_a_verifier->lit_idx;

        //trouver l autre variable a surveille
        size_t idy = 0;
        if(idx == c->var_ind1) {idy = c->var_ind2;}
        else {idy = c->var_ind1;}

        //cas 1
        if(lit_eval(f, c->lits[idy]) == 1){
            prev = list_a_verifier;
            list_a_verifier = pro;
            continue;
        }  

        //cas 2
        int nv_id = -1;
        for(size_t i = 0; i<c->size; i++){
            if(i == idx || i == idy) {continue;} 

            if(lit_eval(f, c->lits[i]) == 1 || lit_eval(f, c->lits[i]) == -1){
                nv_id = i;
                break;
            }
        } 

        //nouveau literal a surveiller (diff de idx et idy)(doit etre vrai ou non assigne)
        if(nv_id != -1){
            if(prev == NULL){
                if(f->vars[v].assign == 1) {f->vars[v].node_neg = pro;} 
                else {f->vars[v].node_pos = pro;}
            } 
            else {prev->next = pro;} 

            //met a jour l indice surveille
            if(idx == c->var_ind1) {c->var_ind1 = nv_id;}
            else {c->var_ind2 = nv_id;}

            lit nv_lits = c->lits[nv_id]; 
            list_a_verifier->lit_idx = nv_id;

            if(nv_lits > 0){
                list_a_verifier->next = f->vars[abs(nv_lits)].node_pos;
                f->vars[abs(nv_lits)].node_pos = list_a_verifier;  
            } 
            else{
                list_a_verifier->next = f->vars[abs(nv_lits)].node_neg;
                f->vars[abs(nv_lits)].node_neg = list_a_verifier;
            } 

            list_a_verifier = pro;
            continue;
        } 

        //cas 3
        if(lit_eval(f, c->lits[idy]) == -1){

            bool l;
            if(c->lits[idy]>0) {l = true;} 
            else {l = false;} 

            //on assigne pour que a l autre litteral surveille(non assigne) soit vrai
            if(assign(f, abs(c->lits[idy]), l) == false) {return false;}  
            
            prev = list_a_verifier;
            list_a_verifier = pro;
        } 
        else if(lit_eval(f, c->lits[idy]) == 0){
            return false;
        } 
    } 

    return true;
}

/*---------------------------------
            Exercice 4
-----------------------------------*/

bool propagate(Formula* f, size_t from){
    if (f == NULL) {printf("Erreur : propagate\n"); return -1;}

    for(size_t i = from; i < f->nassigned; i++){
        if(update_watched(f, f->assigned[i]) == false){
            return false;
        }
    }

    return true;
}

void backtrack(Formula* f, var v){
    if (f == NULL) {printf("Erreur : propagate\n"); return;}

    //cherche l index de la variable v
    int ind = -1;
    for(size_t i = 0; i < f->nassigned; i++){
        if(f->assigned[i] == v){ind = i; break;} 
    } 
    if(ind == -1) {return;} 

    //reinitialise les variables a partir de v(inclu)
    for(size_t i = ind; i < f->nassigned; i++){
        if(f->assigned[i] >= 1 && f->assigned[i] <= f->nvars){
            f->vars[f->assigned[i]].assign = -1; 
        } 
    } 
    f->nassigned = ind;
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

int main(void) {
    printf("==========================================\n");
    printf("TEST UNITAIRE - Propagation & Backtracking\n");
    printf("==========================================\n\n");
    
    //effet de propagation, x1 = vrai => x2 = ... et x3 = ...
    printf("1. Propagation en vague (x1 -> x2 -> x3)...\n");
    Formula* f = formula_new(3);
    
    //ajout de la clause (-x1 v x2)
    lit l1[] = {-1, 2}; formula_add_clause(f, clause_new(2, l1));

    //ajout de la clause (-x2 v x3)
    lit l2[] = {-2, 3}; formula_add_clause(f, clause_new(2, l2));

    printf("    -> Assignation x1 = VRAI\n");
    assign(f, 1, 1);

    //utilisation de propagation
    printf("    -> Lancement de propagate(f, 0)...\n");
    bool res1 = propagate(f, 0);

    if (res1 && f->vars[2].assign == 1 && f->vars[3].assign == 1) {
        printf("    -> SUCCES : L'effet domino a fonctionne (x1 entraine x2 et x3)\n");
    } 
    else {
        printf("    -> ECHEC : La propagation s'est arretee\n");
    }
    
    //effet de backtracking, annulation de l assignation a x1
    printf("\n2. Backtracking (Annulation de x1)...\n");
    
    //utilisation de backtrack
    printf("    -> Appel de backtrack(f, 1)...\n");
    backtrack(f, 1);

    if (f->nassigned == 0 && f->vars[1].assign == -1 && f->vars[3].assign == -1) {
        printf("    -> SUCCES : Tout le monde est a l'etat initial\n");
    } else {
        printf("    -> ECHEC : Il reste des variables assignees (ou pile pas vide)\n");
    }
    formula_free(f);
    
    //formule avec erreur a cause de x2
    printf("\n3. Detection de Conflit par Propagation sur (x1 v x2) ^ (x1 v Non x2)...\n");
    Formula* f2 = formula_new(2);
    
    lit c1[] = {1, 2};  formula_add_clause(f2, clause_new(2, c1));
    lit c2[] = {1, -2}; formula_add_clause(f2, clause_new(2, c2));

    printf("    -> Assignation x1 = FAUX\n");
    assign(f2, 1, 0);
    
    //utilisation de propagation
    printf("    -> Lancement de propagate...\n");
    bool res3 = propagate(f2, 0);

    if (res3 == false) {
        printf("    -> SUCCES : propagate FALSE (Conflit detecte)\n");
    } else {
        printf("    -> ECHEC : propagate TRUE (impossible)\n");
    }
    formula_free(f2);

    printf("\n==========================================\n");
    printf("             TEST TERMINE                 \n");
    printf("==========================================\n");

    return 0;
}
