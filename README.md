# Projet 1 — Programmation multi-threadée

## Organisation des fichiers

- `src/part1/philosophes.c` : implémentation POSIX du problème des philosophes (tâche 1.1).
- `src/part1/producer_consumer.c` : implémentation POSIX du problème des producteurs-consommateurs (tâche 1.2).
- `src/part1/reader_writer.c` : implémentation POSIX du problème lecteurs-écrivains avec priorité aux écrivains (tâche 1.3).
- `src/part1/benchmark_part1.sh` : mesures répétées des trois programmes et export de leurs résultats en CSV.
- `graphes/generate_plot.py` : création des graphiques PDF à partir des fichiers CSV.
- `src/part2/` : fichiers prévus pour la partie 2 et les variantes TAS/TATAS.
- `Makefile` : compilation, tests simples et nettoyage.

Les tâches 1.1 à 1.5 sont implémentées. Les autres fichiers listés sont des emplacements prévus pour les tâches suivantes.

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

Cette cible lance le script `experiments.sh` à la racine du projet. Il compile les trois programmes, exécute les 75 mesures de la partie 1 (trois programmes, cinq configurations, cinq répétitions), puis affiche les CSV dans le feedback. La sortie standard des programmes mesurés est supprimée; les temps et les en-têtes sont affichés après chaque série.

Pour une soumission sur le serveur INGInious, inclure `experiments.sh` à la racine de l'archive et lancer le test complet de la partie 1 en une soumission. Les 75 mesures ont pris environ 75 secondes sur la machine de développement, sous la limite de six minutes. Le temps devra tout de même être confirmé dans le feedback du serveur. Cela utilise une soumission sur le quota de dix et en laisse neuf pour la partie 2.

## Mesurer les performances

Depuis la racine du projet :

```sh
make benchmark
```

Le script compile les programmes puis effectue cinq mesures pour chaque configuration de threads totaux `[2, 4, 8, 16, 32]`. Pour les producteurs-consommateurs et les lecteurs-écrivains, le total est réparti également entre les deux types de threads. La sortie standard des exécutables est redirigée vers `/dev/null` pendant les mesures.

Les fichiers `philosophes.csv`, `producer_consumer.csv` et `reader_writer.csv` sont créés dans `results/part1/` et réinitialisés à chaque lancement. Les temps sont enregistrés en millisecondes.

## Créer les graphiques

Après avoir généré les CSV avec `make benchmark`, lancez :

```sh
make plots
```

Cette commande crée `graphes/philosophes.pdf`, `graphes/producer_consumer.pdf` et `graphes/reader_writer.pdf`. Chaque graphique montre la moyenne des cinq mesures avec des barres d'erreur représentant l'écart-type; l'axe du temps commence à zéro. Le script utilise la bibliothèque Python Matplotlib.

```sh
make clean
```

Cette commande supprime les exécutables, les CSV et les graphiques PDF générés.

L’interprétation détaillée des mesures a sa place dans le rapport, pas dans ce README.