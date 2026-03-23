> **Astuce d'affichage :** Appuyer sur `Ctrl` + `Shift` + `V` pour voir le rendu graphique formaté. (sur VS Code)


# TP9 : Solveur SAT 

Ce projet implémente un solveur SAT en C, évoluant d'une version naïve vers un algorithme DPLL intelligent.

## Compilation

Un `Makefile` est fourni pour automatiser la compilation.

* **Compiler tout le projet :**
```bash
make
```

* **Nettoyer les fichiers compilés :**
```bash
make clean
```

## Exécution des Tests

Chaque question possède son propre exécutable pour valider les étapes du développement.

### Question 1 : Les structures de base

Test unitaire des allocations, ajouts de clauses et réallocations mémoire.
```bash
./sat_q1
```

### Question 2 : Evaluation et solveur naÏf
Résolution par force brute. Teste les 2^n combinaisons possibles. (Voir X ci-dessous)
```bash
./sat_q2 tests/X.cnf
```

### Question 3 : Two-watched literals
Test unitaire validant le mécanisme de surveillance : déplacement des pointeurs de surveillance et détection de conflits.
```bash
./sat_q3
```

### Question 4 : Propagation unitaire et backtracking
Test unitaire validant la propagation unitaire en cascade (effet domino) et la capacité d'annuler des assignations (backtrack).
```bash
./sat_q4
```

### Question 5 : Fonction de résolution
Le solveur intelligent complet et optimisé. Il combine toutes les briques précédentes. (Voir X ci-dessous)
```bash
./sat_q5 tests/X.cnf
```

## Fichiers de test fournis

Les fichiers `X.cnf` sont situés dans le dossier `tests/`.

- `unitaire.cnf`, `pos.cnf`, `neg.cnf`, `2grp.cnf` : Formules satisfiables classiques pour valider la logique.
- `conflit.cnf`, `clause_vide.cnf`, `contradiction.cnf`, `impossible.cnf` : Formules insatisfiables (conflits logiques ou clauses vides).
- `stress.cnf`, `exsat.cnf`, `exunsat.cnf` : Formules complexes pour comparer Naïf vs Smart.
- `vide.cnf` : Cas limite (fichier sans clause).

## Vérification Mémoire 

Pour vérifier l'absence de fuites mémoire avec Valgrind : (pour chaque question 1<=Y<=5)
```bash
valgrind --leak-check=full ./sat_qY tests/X.cnf
```



## Auteurs

Binôme :   Samir Laghrouche /
            Jules Carbonneaux 

Groupe 01