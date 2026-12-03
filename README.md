# Projet 1 — Programmation multi-threadée

## Organisation des fichiers

- `src/part1/philosophes.c` : implémentation POSIX du problème des philosophes (tâche 1.1).
- `src/part1/producer_consumer.c` : implémentation POSIX du problème des producteurs-consommateurs (tâche 1.2).
- `src/part1/reader_writer.c` : implémentation POSIX du problème lecteurs-écrivains avec priorité aux écrivains (tâche 1.3).
- `src/part1/benchmark_part1.sh` : emplacement prévu pour le script de mesures de la partie 1.
- `src/part2/` : fichiers prévus pour la partie 2 et les variantes TAS/TATAS.
- `graphes/generate_plot.py` : emplacement prévu pour la génération des graphiques.
- `Makefile` : compilation, tests simples et nettoyage.

Les tâches 1.1, 1.2 et 1.3 sont implémentées et compilées par le Makefile. Les autres fichiers listés sont des emplacements prévus pour les tâches suivantes.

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

`N` est un entier positif indiquant le nombre de philosophes (et donc de threads). Le programme lance un million de cycles penser/manger par philosophe, sans durée artificielle pour ces phases. Par exemple :

```sh
./bin/philosophes 4
```

Le programme n’écrit pas de résultat sur la sortie standard; les erreurs d’utilisation ou d’exécution sont signalées sur la sortie d’erreur.

## Exécuter le programme producteurs-consommateurs

```sh
./bin/producer_consumer <nombre_producteurs> <nombre_consommateurs>
```

Les deux arguments donnent le nombre de threads de chaque type. Chaque producteur insère son identifiant dans un buffer partagé de 8 cases; le programme produit puis consomme 131072 éléments au total. Par exemple :

```sh
./bin/producer_consumer 2 2
```

Le programme n’écrit pas de résultat sur la sortie standard.

## Exécuter le programme lecteurs-écrivains

```sh
./bin/reader_writer <nombre_ecrivains> <nombre_lecteurs>
```

Le premier argument indique le nombre de threads écrivains, le second le nombre de threads lecteurs. Le programme effectue 6400 écritures et 25400 lectures au total.

L'implémentation reprend le protocole de du TD : `z` sérialise l'admission des lecteurs, `rsem` bloque l'arrivée de nouveaux lecteurs quand un écrivain attend, et `wsem` protège l'accès à la ressource. Plusieurs lecteurs peuvent accéder simultanément à la ressource; un écrivain y accède seul. Par exemple :

```sh
./bin/reader_writer 2 2
```

Le programme n’écrit pas de résultat sur la sortie standard.

## Tester et nettoyer

```sh
make test
```

Cette cible compile les programmes si nécessaire, lance les philosophes avec 2, 4 et 16 threads, puis lance les producteurs-consommateurs et les lecteurs-écrivains avec un thread de chaque type.

```sh
make clean
```

Cette commande supprime le répertoire `bin/` et les exécutables compilés.

Les scripts de benchmark et la génération de graphiques ne disposent pas encore de commandes d’exécution : ils seront documentés lorsqu’ils seront implémentés. Les mesures et leur interprétation détaillée ont leur place dans le rapport, pas dans ce README.