# Projet 1 — Programmation multi-threadée

## Organisation des fichiers

- `src/part1/philosophes.c` : implémentation POSIX du problème des philosophes (tâche 1.1).
- `src/part1/producer_consumer.c` : implémentation POSIX du problème des producteurs-consommateurs (tâche 1.2).
- `src/part1/reader_writer.c` : implémentation POSIX du problème lecteurs-écrivains avec priorité aux écrivains (tâche 1.3).
- `src/part1/benchmark_part1.sh` : mesures répétées des trois programmes et export de leurs résultats en CSV.
- `graphes/generate_plot.py` : création des graphiques PDF à partir des fichiers CSV.
- `src/part2/` : fichiers prévus pour la partie 2 et les variantes TAS/TATAS.
- `Makefile` : compilation, tests simples et nettoyage.



## Compiler

Depuis la racine du projet :

```sh
make
```

Cette commande compile les trois programmes de la partie 1 en `bin/philosophes`, `bin/producer_consumer` et `bin/reader_writer`, avec `-O0` et `-pthread`. Pour compiler uniquement les lecteurs-écrivains :

```sh
make bin/reader_writer
```

## Exécuter le programme des philosophes

```sh
./bin/philosophes <N>
```

`N` est un entier positif indiquant le nombre de philosophes (threads).

## Exécuter le programme producteurs-consommateurs

```sh
./bin/producer_consumer <nombre_producteurs> <nombre_consommateurs>
```

Les deux arguments donnent le nombre de threads de chaque type.

## Exécuter le programme lecteurs-écrivains

```sh
./bin/reader_writer <nombre_ecrivains> <nombre_lecteurs>
```

Le premier argument indique le nombre de threads écrivains, le second le nombre de threads lecteurs.

## Tester

```sh
make test
```

Cette cible lance le script `experiments.sh` à la racine du projet. Il compile les trois programmes, exécute les 75 mesures de la partie 1 (trois programmes, cinq configurations, cinq répétitions), puis affiche les CSV dans le feedback.

## Mesurer les performances

Depuis la racine du projet :

```sh
make benchmark
```

Le script compile les programmes puis effectue cinq mesures pour chaque configuration de threads totaux (2, 4, 8, 16, 32). 

Les fichiers `philosophes.csv`, `producer_consumer.csv` et `reader_writer.csv` sont créés dans `results/part1/` et réinitialisés à chaque lancement. Les temps sont enregistrés en millisecondes.

## Créer les graphiques

Après avoir généré les CSV avec `make benchmark` :

```sh
make plots
```

Cette commande crée `graphes/philosophes.pdf`, `graphes/producer_consumer.pdf` et `graphes/reader_writer.pdf`. Chaque graphique montre la moyenne des cinq mesures avec des barres d'erreur représentant l'écart-type.

## Nettoyer

```sh
make clean
```

Cette commande supprime les exécutables, les CSV et les graphiques PDF générés.