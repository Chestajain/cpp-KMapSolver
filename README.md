# K-Map Solver

A terminal-based K-Map solver written in C++.

The solver supports 2 to 5 variables and generates simplified SOP (Sum of Products) and POS (Product of Sums) boolean expressions.

## Features

* Supports 2, 3, 4, and 5 variable K-maps
* SOP generation
* POS generation
* Don't-care (`x`) support
* Terminal-based interface

## Compilation

Compile using a C++17 compiler:

```bash
g++ -std=c++17 kmap.cpp -o kmap
```

## Running

```bash
./kmap
```

## Input Symbols

| Symbol | Meaning    |
| ------ | ---------- |
| 0      | Logic 0    |
| 1      | Logic 1    |
| x      | Don't care |

## Example

Input:

```text
Number of variables: 4

KMap:
1 1 0 0
1 1 0 0
0 0 1 1
0 0 1 1
```

Output:

```text
SOP:
A'C'+AC

POS:
(A+C')(A'+C)
```

## How It Works

1. Converts K-map coordinates into minterm numbers using Gray code ordering.
2. Generates all valid SOP and POS groups.
3. Removes dominated groups.
4. Uses a greedy covering algorithm to select groups (similar to the greedy algorithm for Set Cover Problem).
5. Generates simplified SOP and POS expressions.

## Limitations

This project uses a greedy covering algorithm.

The generated SOP and POS expressions are logically correct, but they may not always be the mathematically minimum expressions for every possible K-map.



