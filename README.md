# Projet 1 — Programmation multi-threadée

## Organisation des fichiers

- `src/part1/philosophes.c` : implémentation POSIX du problème des philosophes (tâche 1.1).
- `src/part1/producer_consumer.c` : implémentation POSIX du problème des producteurs-consommateurs (tâche 1.2).
- `src/part1/reader_writer.c` : emplacement prévu pour la tâche 1.3.
- `src/part1/benchmark_part1.sh` : emplacement prévu pour le script de mesures de la partie 1.
- `src/part2/` : fichiers prévus pour la partie 2 et les variantes TAS/TATAS.
- `graphes/generate_plot.py` : emplacement prévu pour la génération des graphiques.
- `Makefile` : compilation, tests simples et nettoyage.

Les tâches 1.1 et 1.2 sont implémentées et compilées par le Makefile. Les autres fichiers listés sont des emplacements prévus pour les tâches suivantes.

## Compiler

Depuis la racine du projet :

```sh
make
```

Cette commande compile `src/part1/philosophes.c` et `src/part1/producer_consumer.c` en `bin/philosophes` et `bin/producer_consumer`, avec `-O0` et `-pthread`. Pour compiler uniquement le producteur-consommateur :

```sh
make bin/producer_consumer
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

## Tester et nettoyer

```sh
make test
```

Cette cible compile les programmes si nécessaire, lance les philosophes avec 2, 4 et 16 threads, puis lance le producteur-consommateur avec un producteur et un consommateur.

```sh
make clean
```

Cette commande supprime le répertoire `bin/` et les exécutables compilés.

Le programme lecteurs-écrivains, les scripts de benchmark et la génération de graphiques ne disposent pas encore de commandes d’exécution : ils seront documentés lorsqu’ils seront implémentés. Les mesures et leur interprétation détaillée ont leur place dans le rapport, pas dans ce README.