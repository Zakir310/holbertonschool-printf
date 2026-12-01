# _printf

Projet de groupe Holberton School réalisé par Zakir et Hugo.
Le but est de recoder une partie de la fonction `printf` du langage C, pour
comprendre comment elle fonctionne.

## Description

`_printf` affiche du texte à l'écran (la sortie standard). Quand elle trouve
un `%` suivi d'une lettre, appelé **spécificateur**, elle le remplace par
l'argument suivant.

```c
int _printf(const char *format, ...);
```

- `format` : le texte à afficher, avec des spécificateurs
- `...` : les arguments, en nombre variable (fonction **variadique**)
- **Retour** : le nombre de caractères affichés, ou `-1` si `format` vaut
  `NULL` ou se termine par un `%` seul

## Spécificateurs gérés

- `%c` : affiche un caractère
- `%s` : affiche une chaîne de caractères (`(null)` si elle vaut `NULL`)
- `%%` : affiche le signe `%`
- `%d` et `%i` : affichent un nombre entier, positif ou négatif

Une lettre inconnue (par exemple `%r`) est affichée telle quelle, comme avec
le vrai `printf`. Les flags, la largeur, la précision et les modificateurs
de longueur ne sont pas gérés.

## Prérequis

- Ubuntu 20.04 LTS et `gcc`
- Style Betty
- Fonctions autorisées : `write`, `malloc`, `free`, `va_start`, `va_end`,
  `va_copy`, `va_arg`

## Compilation

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c
```

Il n'y a pas de fonction `main` dans le projet : il faut en écrire une pour
utiliser `_printf`.

## Exemple

```c
#include "main.h"

int main(void)
{
	int length;

	length = _printf("Character:[%c]\n", 'H');
	_printf("String:[%s]\n", "I am a string !");
	_printf("Negative:[%d]\n", -762534);
	_printf("Percent:[%%]\n");
	_printf("Length:[%i]\n", length);
	return (0);
}
```

Sortie :

```
Character:[H]
String:[I am a string !]
Negative:[-762534]
Percent:[%]
Length:[14]
```

## Fichiers

- `main.h` : les includes et les prototypes
- `_printf.c` : `_printf` et `call_print_func`
- `_putchar.c` : `_putchar`, qui écrit un caractère avec `write`
- `handlers.c` : `print_char`, `print_string` et `print_percent`
- `print_numbers.c` : `print_int`
- `tests/main.c` : le fichier de test
- `man_3_printf` : la page de manuel
- `AUTHORS` : les auteurs du projet

## Fonctionnement

1. `_printf` lit le texte caractère par caractère.
2. Un caractère normal est affiché avec `_putchar`.
3. Quand elle trouve un `%`, elle donne la lettre suivante à
   `call_print_func`.
4. `call_print_func` regarde la lettre et appelle la bonne fonction :
   `print_char` pour `c`, `print_string` pour `s`, `print_percent` pour `%`,
   `print_int` pour `d` et `i`.
5. Chaque fonction lit son argument avec `va_arg`, l'affiche et retourne le
   nombre de caractères affichés. `_printf` fait le total.

## Flowchart

```mermaid
flowchart TD
    A([Début]) --> B{format vaut NULL ?}
    B -->|oui| ERR([Retourne -1])
    B -->|non| C[va_start et compteur = 0]
    C --> D{Fin du texte ?}
    D -->|oui| FIN([va_end et retourne le compteur])
    D -->|non| E{"Caractère = % ?"}
    E -->|non| F[Afficher le caractère]
    E -->|oui| G{Lettre suivante ?}
    G -->|fin du texte| ERR
    G -->|autre lettre| I["Afficher % et la lettre"]

    subgraph T0 ["Tâche 0 : %c, %s et %%"]
        H1["print_char : un caractère"]
        H2["print_string : une chaîne, ou (null)"]
        H3["print_percent : le signe %"]
    end

    subgraph T1 ["Tâche 1 : %d et %i"]
        N1["print_int : lire le nombre"]
        N2{"Nombre négatif ?"}
        N3["Afficher - et rendre le nombre positif"]
        N4["Afficher les chiffres un par un"]
        N1 --> N2
        N2 -->|oui| N3
        N3 --> N4
        N2 -->|non| N4
    end

    G -->|c| H1
    G -->|s| H2
    G -->|"%"| H3
    G -->|d ou i| N1

    F --> J[Ajouter au compteur]
    H1 --> J
    H2 --> J
    H3 --> J
    N4 --> J
    I --> J
    J --> D

    classDef t0 fill:#1f3a5f,stroke:#79c0ff,color:#ffffff
    classDef t1 fill:#3b2a14,stroke:#ffa657,color:#ffffff
    class H1,H2,H3 t0
    class N1,N2,N3,N4 t1
```

## Page de manuel

```bash
man ./man_3_printf
```

## Tests

On compare `_printf` avec le vrai `printf` : même affichage et même valeur
de retour. Le fichier de test est dans le dossier `tests`, pas à la racine.

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c tests/main.c -o test
./test
```

Cas testés : chaîne `NULL`, `0`, nombres négatifs, `INT_MAX`, `INT_MIN`,
`%%` et lettre inconnue.

On vérifie aussi la mémoire avec Valgrind :

```bash
valgrind --leak-check=full ./test
```

## Auteurs

- Zakir Asadov
- Hugo Dalenq

Voir aussi le fichier `AUTHORS`.
