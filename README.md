# FindIt – Lost and Found Management System

A mini-project written in **native C** (console application), built for the C programming module, class ING-3-J-H.

**Author:** Alaa Aouini

## Description

FindIt manages lost and found items. The user declares a lost or found item, the program automatically suggests matches using a **similarity score**, and tracks the return of the item to its owner.

## Features

- Declare lost items and found items (type, description, color, place, date, contact)
- Display both lists
- Multi-criteria search (type, place, date)
- Edit and delete an item
- Match suggestions with a similarity score
- Return tracking (pending, match found, returned)
- Statistics: return rate, most frequently lost item types, most frequent places
- Save and load data from files (automatic save on exit)

## Course Concepts Used

| Concept | Where in the project |
|---|---|
| Native C programming | Whole project (no external libraries) |
| Functions, structures, arrays | `struct Objet`, `struct Date`, arrays of counters and pairs |
| Pointers | `Objet **tete`, dynamic allocation (`malloc` / `free`) |
| Linked lists | Two lists: lost items and found items |
| File handling | `perdus.txt` and `trouves.txt` (`fprintf` / `sscanf`) |

## Project Structure

```
FindIt/
├── main.c       Main menu and entry point
├── objet.h      Structures, constants and prototypes
├── objet.c      Linked list, input, search
├── matching.c   Score calculation and match validation
├── fichier.c    Saving and loading
├── stats.c      Statistics
└── Makefile     Build file
```

## Build and Run

With `make`:

```bash
make
./findit
```

Or directly with `gcc`:

```bash
gcc -Wall -Wextra -std=c99 -o findit main.c objet.c matching.c fichier.c stats.c
./findit
```

With Code::Blocks: create a C *Console application* project, add the `.c` and `.h` files, then *Build and run*.

## Similarity Score

The score is computed out of 100 points:

| Criterion | Points |
|---|---|
| Same type | 40 |
| Same color | 25 |
| Same place | 25 |
| Close date (within 3 days) | 10 |
| Close date (within 7 days) | 5 |

A match is suggested when the score is **60 or higher**.

## Save File Format

One line per item, fields separated by `;`:

```
id;type;description;color;place;day;month;year;contact;status;link
```

Example:

```
1;key;keychain;black;Library;12;11;2026;55123456;0;0
```

Status values: `0` = pending, `1` = match found, `2` = returned.

## Example Workflow

1. Declare a lost item (option 1)
2. Declare a found item (option 2)
3. Run the matching (option 8) and validate a match
4. Return the item (option 9)
5. View the statistics (option 10)
