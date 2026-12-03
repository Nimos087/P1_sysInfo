# Projet 1 — Programmation multi-threadée

## Organisation des fichiers

- `src/part1/philosophes.c` : implémentation POSIX du problème des philosophes (tâche 1.1).
- `src/part1/producer_consumer.c` et `src/part1/reader_writer.c` : emplacements prévus pour les tâches 1.2 et 1.3.
- `src/part1/benchmark_part1.sh` : emplacement prévu pour le script de mesures de la partie 1.
- `src/part2/` : fichiers prévus pour la partie 2 et les variantes TAS/TATAS.
- `graphes/generate_plot.py` : emplacement prévu pour la génération des graphiques.
- `Makefile` : compilation, tests simples et nettoyage.

À ce stade, seul le programme des philosophes est implémenté et compilé par le Makefile. Les autres fichiers listés sont des emplacements prévus pour les tâches suivantes.

## Compiler

Depuis la racine du projet :

```sh
make
```

Cette commande compile `src/part1/philosophes.c` en `bin/philosophes`, avec `-O0` et `-pthread`. Pour reconstruire explicitement ce programme :

```sh
make part1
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

## Tester et nettoyer

```sh
make test
```

Cette cible compile le programme si nécessaire et le lance avec 2, 4 et 16 philosophes.

```sh
make clean
```

Cette commande supprime le répertoire `bin/` et les exécutables compilés.

Les programmes producteurs-consommateurs, lecteurs-écrivains, les scripts de benchmark et la génération de graphiques ne disposent pas encore de commandes d’exécution : ils seront documentés lorsqu’ils seront implémentés. Les mesures et leur interprétation détaillée ont leur place dans le rapport, pas dans ce README.