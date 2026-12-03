# DSA Problems

This is a collection of ***handwritten*** C++ solutions for some algorithmic problems
I solved for courses at JU.

I used AI to categorize them. I am not planning on sharing the statements of the problems
since they are not my intellectual property.

## Courses

I took these courses in the following semesters:

| Course | Semester |
| --- | --- |
| PP — Podstawy Programowania | 1st |
| MP — Metody programowania | 2nd |
| ASD | 3rd |
| ASD2 | 4th |
| AN | 5th |

## Structure

Solutions are grouped by their main algorithm or data structure. Categories are inferred
from the implementations; problem statements are not included in the catalog.

Only **Podstawy Programowania (PP)** has been categorized so far. The other course files
remain local in their original directories for separate changes and PRs.

Files follow `<course>_<problem-code>.cpp`, with course prefixes `PP`, `MP`, `ASD`,
and `ASD2`. Codes retain their original spelling, including `0`, `1`, `B1`, `B2`,
`zAlfa1`, `zAlfa2`, and `zBeta`.

```text
arithmetic/
  big_integers/
  number_representation/
arrays/
  prefix_sums/
  sliding_window/
backtracking/grid_paths/
bit_manipulation/bitsets/
compression/prefix_codes/
data_structures/
  dynamic_arrays/
  linked_lists/
  stacks_and_queues/
game_theory/minimax/
geometry/manhattan_distance/
graph_problems/bfs/
greedy/adjacent_swaps/
linear_algebra/matrices/
number_theory/
  divisors/
  gcd/
  primality/
  sieves/
searching/binary_search/
simulation/virtual_machine/
sorting/
  custom_comparators/
  elementary/
  shell_sort/
  strings/
strings/
  expression_parsing/
  text_processing/
```

Alternative implementations live in a category's `variants/<variant>/` subfolder,
keeping the same filename, for example
`linear_algebra/matrices/variants/short/PP_H.cpp`. No variant is discarded, and the
main path does not imply that an implementation was judged more correct.

## Podstawy Programowania

35 problems, with 45 implementations including alternatives.

| Code | Solution | Main technique |
| --- | --- | --- |
| 0 | [number_theory/gcd/PP_0.cpp](number_theory/gcd/PP_0.cpp) | Euclidean algorithm |
| 1 | [number_theory/primality/PP_1.cpp](number_theory/primality/PP_1.cpp) | Trial division |
| B1 | [number_theory/sieves/PP_B1.cpp](number_theory/sieves/PP_B1.cpp) | Prime sieve, smallest prime factors and range counts |
| B2 | [number_theory/divisors/PP_B2.cpp](number_theory/divisors/PP_B2.cpp) | Prime factorization and perfect numbers |
| C | [searching/binary_search/PP_C.cpp](searching/binary_search/PP_C.cpp) | Binary search on point-to-line distances |
| D | [searching/binary_search/PP_D.cpp](searching/binary_search/PP_D.cpp) | Bisection for a geometric equation |
| E | [sorting/elementary/PP_E.cpp](sorting/elementary/PP_E.cpp) | Elementary sorting and triangle counting with two pointers |
| F | [sorting/strings/PP_F.cpp](sorting/strings/PP_F.cpp) | Anagram grouping by sorted letters |
| G | [arithmetic/number_representation/PP_G.cpp](arithmetic/number_representation/PP_G.cpp) | Base conversion and two’s complement |
| H | [linear_algebra/matrices/PP_H.cpp](linear_algebra/matrices/PP_H.cpp) | Modular matrix multiplication and exponentiation |
| J | [simulation/virtual_machine/PP_J.cpp](simulation/virtual_machine/PP_J.cpp) | Instruction decoding and virtual machine execution |
| K | [arrays/sliding_window/PP_K.cpp](arrays/sliding_window/PP_K.cpp) | Distinct-element windows using last occurrences |
| L | [arrays/prefix_sums/PP_L.cpp](arrays/prefix_sums/PP_L.cpp) | Two-dimensional prefix counts and rectangle queries |
| M | [geometry/manhattan_distance/PP_M.cpp](geometry/manhattan_distance/PP_M.cpp) | Closest pair under a road-constrained Manhattan distance |
| N | [searching/binary_search/PP_N.cpp](searching/binary_search/PP_N.cpp) | Generic lower bound with function-pointer comparators |
| O | [number_theory/gcd/PP_O.cpp](number_theory/gcd/PP_O.cpp) | Iterative and recursive binary GCD |
| P | [backtracking/grid_paths/PP_P.cpp](backtracking/grid_paths/PP_P.cpp) | Constrained simple-path enumeration on a grid |
| Q | [game_theory/minimax/PP_Q.cpp](game_theory/minimax/PP_Q.cpp) | Tic-tac-toe minimax with memoized board states |
| R | [strings/text_processing/PP_R.cpp](strings/text_processing/PP_R.cpp) | Tokenization, nested comments and approximate word matching |
| S | [compression/prefix_codes/PP_S.cpp](compression/prefix_codes/PP_S.cpp) | Encoding and decoding with a fixed variable-length prefix code |
| T | [data_structures/stacks_and_queues/PP_T.cpp](data_structures/stacks_and_queues/PP_T.cpp) | Array-backed stack and circular queue |
| U | [strings/expression_parsing/PP_U.cpp](strings/expression_parsing/PP_U.cpp) | Infix-to-postfix conversion and stack evaluation |
| V | [graph_problems/bfs/PP_V.cpp](graph_problems/bfs/PP_V.cpp) | Grid shortest paths with a secondary path cost |
| W | [data_structures/linked_lists/PP_W.cpp](data_structures/linked_lists/PP_W.cpp) | Singly linked list operations |
| X | [data_structures/linked_lists/PP_X.cpp](data_structures/linked_lists/PP_X.cpp) | Doubly linked lists with custom ordering for rankings |
| Y | [arithmetic/big_integers/PP_Y.cpp](arithmetic/big_integers/PP_Y.cpp) | Signed arbitrary-precision arithmetic with digit lists |
| Z1 | [searching/binary_search/PP_Z1.cpp](searching/binary_search/PP_Z1.cpp) | K-th value in two arithmetic progressions |
| Z2 | [sorting/shell_sort/PP_Z2.cpp](sorting/shell_sort/PP_Z2.cpp) | Case-insensitive string grouping using Shell sort |
| Z3 | [number_theory/sieves/PP_Z3.cpp](number_theory/sieves/PP_Z3.cpp) | Segmented sieve implementation |
| Z4 | [arrays/prefix_sums/PP_Z4.cpp](arrays/prefix_sums/PP_Z4.cpp) | Longest balanced two-character substring using prefix differences |
| Z5 | [bit_manipulation/bitsets/PP_Z5.cpp](bit_manipulation/bitsets/PP_Z5.cpp) | Bitset intersections and population counts |
| Z6 | [greedy/adjacent_swaps/PP_Z6.cpp](greedy/adjacent_swaps/PP_Z6.cpp) | Pair elimination using adjacent swaps |
| zAlfa1 | [data_structures/dynamic_arrays/PP_zAlfa1.cpp](data_structures/dynamic_arrays/PP_zAlfa1.cpp) | Resizable string array and overloaded operators |
| zAlfa2 | [sorting/strings/PP_zAlfa2.cpp](sorting/strings/PP_zAlfa2.cpp) | Recursive character buckets with insertion-sort fallback |
| zBeta | [sorting/custom_comparators/PP_zBeta.cpp](sorting/custom_comparators/PP_zBeta.cpp) | Book sorting with a custom alphabet and function objects |

### Alternative implementations

| Code | Variant | Solution | Original filename |
| --- | --- | --- | --- |
| H | short | [PP_H.cpp](linear_algebra/matrices/variants/short/PP_H.cpp) | `ZadHshort.c` |
| L | realloc | [PP_L.cpp](arrays/prefix_sums/variants/realloc/PP_L.cpp) | `ZadLrealloc.c` |
| R | stdio | [PP_R.cpp](strings/text_processing/variants/stdio/PP_R.cpp) | `ZadR1.c` |
| X | version_1 | [PP_X.cpp](data_structures/linked_lists/variants/version_1/PP_X.cpp) | `ZadX1.cpp` |
| X | alternative | [PP_X.cpp](data_structures/linked_lists/variants/alternative/PP_X.cpp) | `ZadX inna wersja.cpp` |
| Z2 | static | [PP_Z2.cpp](sorting/shell_sort/variants/static/PP_Z2.cpp) | `ZadZ2static.c` |
| Z6 | linked_list | [PP_Z6.cpp](greedy/adjacent_swaps/variants/linked_list/PP_Z6.cpp) | `Z6lista.cpp` |
| Z6 | simplified | [PP_Z6.cpp](greedy/adjacent_swaps/variants/simplified/PP_Z6.cpp) | `ZadZ6_prosciej.cpp` |
| Z6 | szkopul | [PP_Z6.cpp](greedy/adjacent_swaps/variants/szkopul/PP_Z6.cpp) | `Z6naszkopul.cpp` |
| Z6 | debug | [PP_Z6.cpp](greedy/adjacent_swaps/variants/debug/PP_Z6.cpp) | `Z6wrazzdbg.cpp` |

### Source preservation and compilation

The original solution bodies are preserved, including C implementations renamed to
`.cpp` as requested. For T, W, Y, and zAlfa1, the local implementation include is
inlined into the driver so each catalog entry is a single file.

Compile each solution separately; some original implementations use GNU extensions:

```sh
g++ -std=gnu++17 number_theory/gcd/PP_0.cpp -o /tmp/PP_0
```

The original `Podstawy Programowania/` directory retains local auxiliary material:
input/output files, binaries, notes, uncoded exercises, scratch programs, the Z2
comparison experiment, and the Z6 output checker. These are not catalog solutions.
Problem I has no C/C++ solution in the supplied files and is therefore not listed.
