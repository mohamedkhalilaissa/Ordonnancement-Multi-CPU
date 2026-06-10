# Simulateur d'ordonnancement multi-CPU

[![CI](https://github.com/ErHamza/Ordonnancement-des-processus/actions/workflows/ci.yml/badge.svg)](https://github.com/ErHamza/Ordonnancement-des-processus/actions/workflows/ci.yml)

Ce projet C++ simule trois politiques d'ordonnancement sur un ou plusieurs
processeurs:

- **FCFS**: premier arrive, premier servi.
- **SJF**: le processus disponible avec la duree la plus courte est choisi.
- **Round Robin (RR)**: chaque processus recoit un quantum de temps.

Le programme simule plusieurs CPU. Il ne parallelise pas son propre calcul sur
plusieurs coeurs physiques.

## Prerequis

- CMake 3.16 ou une version plus recente.
- Un compilateur compatible C++11: GCC, Clang ou MSVC.

## Compilation avec CMake

Depuis la racine du projet:

```sh
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Executables generes:

- Linux/macOS avec un generateur mono-configuration: `build/prog`
- Windows avec Visual Studio: `build/Release/prog.exe`

## Compilation avec Make

Sur Linux, macOS, MSYS2 ou MinGW:

```sh
cd ordonnancement
make
make test
```

## Execution

### Mode ligne de commande

FCFS ou SJF:

```sh
./build/prog FCFS ordonnancement/processes_example.txt 2
./build/prog SJF ordonnancement/processes_example.txt 2
```

Round Robin:

```sh
./build/prog RR ordonnancement/processes_example.txt 2 2
```

Sous Windows, remplacez `./build/prog` par le chemin de l'executable genere,
par exemple:

```powershell
.\build\Release\prog.exe FCFS .\ordonnancement\processes_example.txt 2
```

Lancez le programme sans argument pour utiliser le mode interactif:

```sh
./build/prog
```

## Format du fichier

Le fichier contient exactement trois lignes non vides:

```text
P1 / P2 / P3 / P4
0,1,4,6
3,6,4,2
```

1. Noms uniques des processus, separes par `/`.
2. Temps d'arrivee, separes par `,`.
3. Durees d'execution, separees par `,`.

Les trois lignes doivent contenir le meme nombre de valeurs. Un temps d'arrivee
doit etre positif ou nul, et une duree d'execution doit etre strictement
positive.

## Regles de simulation

- Tous les algorithmes utilisent une file d'attente partagee entre les CPU.
- FCFS et SJF sont non preemptifs.
- SJF conserve l'ordre d'arrivee lorsque deux durees sont identiques.
- En Round Robin, les nouvelles arrivees sont ajoutees avant les processus dont
  le quantum vient d'expirer.
- `-` dans la sortie indique qu'un CPU est inactif pendant cette unite de temps.

## Structure

```text
.
|-- CMakeLists.txt
|-- ordonnancement/
|   |-- main.cpp
|   |-- Processus.cpp
|   |-- Processus.h
|   |-- Scheduler.cpp
|   |-- Scheduler.h
|   |-- Makefile
|   `-- processes_example.txt
|-- tests/
|   `-- scheduler_tests.cpp
`-- .github/workflows/ci.yml
```
