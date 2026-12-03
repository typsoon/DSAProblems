# DSA Problems

This is a collection of ***handwritten*** C++ solutions for some algorithmic problems
I solved for courses at JU.

I used AI to categorize them. I am not planning on sharing the statements of the problems
since they are not my intellectual property.

## Structure

Solutions are grouped by their main algorithm or data structure. Categories are inferred
from the implementations; problem statements are not included in the catalog.

Cataloged courses: **PP**, **MP**, **ASD**, **ASD2**, **AN**.
Each course is introduced in its own PR.

Files follow `<course>_<problem-code>.cpp`, with course prefixes `PP`, `MP`, `ASD`,
`ASD2`, and `AN`. Codes retain their original spelling, including `0`, `1`, `B1`, `B2`,
`zAlfa1`, `zAlfa2`, and `zBeta`.

```text
arithmetic/
  big_integers/
  fft/
  number_representation/
arrays/
  prefix_sums/
  prefix_xor/
  sliding_window/
backtracking/
  grid_paths/
bit_manipulation/
  bitsets/
compression/
  prefix_codes/
data_structures/
  binary_search_trees/
  dynamic_arrays/
  hash_tables/
  heaps/
  linked_lists/
  segment_trees/
  stacks_and_queues/
  treaps/
dynamic_programming/
  counting_paths/
  dag_paths/
  games/
  intervals/
  knapsack/
  longest_increasing_subsequence/
  string_sequences/
  subsets/
  trees/
  weighted_intervals/
game_theory/
  minimax/
geometry/
  convex_hulls/
  line_arrangements/
  manhattan_distance/
  sweep_line/
graph_problems/
  bfs/
  biconnectivity/
  bipartite_matching/
  dijkstra/
  euler_trails/
  flood_fill/
  floyd_warshall/
  johnson/
  lowest_common_ancestor/
  max_flow/
  mean_cycles/
  min_cut/
  minimum_spanning_trees/
  strongly_connected_components/
  topological_sort/
  tree_centroids/
  tree_greedy/
  tree_traversals/
  two_sat/
greedy/
  adjacent_swaps/
  cache_replacement/
  intervals/
  priority_queues/
  scheduling/
linear_algebra/
  matrices/
  xor_basis/
number_theory/
  discrete_logarithms/
  divisors/
  gcd/
  primality/
  sieves/
numerical_methods/
  big_integer_division/
  eigenvalues/
  linear_systems/
  optimization/
  orthogonalization/
  summation/
searching/
  binary_search/
  selection/
  ternary_search/
simulation/
  virtual_machine/
sorting/
  custom_comparators/
  elementary/
  merge_sort/
  radix_sort/
  shell_sort/
  strings/
strings/
  aho_corasick/
  expression_parsing/
  kmp/
  rolling_hash/
  suffix_arrays/
  text_processing/
  z_function/
```

Alternative implementations live in a category's `variants/<variant>/` subfolder,
keeping the same filename, for example
`linear_algebra/matrices/variants/short/PP_H.cpp`. No variant is discarded, and the
main path does not imply that an implementation was judged more correct.

## Podstawy Programowania

I took this course in my first semester.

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

## Metody programowania (MP)

I took this course in my second semester.

23 problems, with 61 implementations including alternatives and drafts.

| Code | Solution | Main technique |
| --- | --- | --- |
| A | [searching/binary_search/MP_A.cpp](searching/binary_search/MP_A.cpp) | Binary search on rectangle area with two-pointer counting |
| B | [graph_problems/flood_fill/MP_B.cpp](graph_problems/flood_fill/MP_B.cpp) | Binary search on a grid threshold with DFS flood fill |
| C | [data_structures/stacks_and_queues/MP_C.cpp](data_structures/stacks_and_queues/MP_C.cpp) | Generic minimum stack and monotonic minimum queue |
| D | [data_structures/linked_lists/MP_D.cpp](data_structures/linked_lists/MP_D.cpp) | Reversible linked lists for train operations |
| E | [graph_problems/tree_centroids/MP_E.cpp](graph_problems/tree_centroids/MP_E.cpp) | Weighted tree centroids, distances and subtree aggregates |
| F | [graph_problems/tree_traversals/MP_F.cpp](graph_problems/tree_traversals/MP_F.cpp) | Binary-tree reconstruction from traversal orders |
| G | [graph_problems/tree_traversals/MP_G.cpp](graph_problems/tree_traversals/MP_G.cpp) | Constant-space traversal using pointer reversal |
| H | [graph_problems/tree_centroids/MP_H.cpp](graph_problems/tree_centroids/MP_H.cpp) | Centroids in a left-child/right-sibling tree |
| I | [data_structures/binary_search_trees/MP_I.cpp](data_structures/binary_search_trees/MP_I.cpp) | Ordered map with subtree sizes and order statistics |
| J | [data_structures/hash_tables/MP_J.cpp](data_structures/hash_tables/MP_J.cpp) | Cuckoo hashing and rehashing |
| K | [strings/rolling_hash/MP_K.cpp](strings/rolling_hash/MP_K.cpp) | Substring hashes and binary search for differing positions |
| L | [graph_problems/bfs/MP_L.cpp](graph_problems/bfs/MP_L.cpp) | Shortest paths with edge weights one and two |
| M | [graph_problems/bfs/MP_M.cpp](graph_problems/bfs/MP_M.cpp) | Multi-source danger distances and constrained shortest paths |
| N | [graph_problems/topological_sort/MP_N.cpp](graph_problems/topological_sort/MP_N.cpp) | Dependency scheduling with two task types |
| O | [graph_problems/euler_trails/MP_O.cpp](graph_problems/euler_trails/MP_O.cpp) | Edge-disjoint trail decomposition |
| P | [graph_problems/strongly_connected_components/MP_P.cpp](graph_problems/strongly_connected_components/MP_P.cpp) | SCCs in a graph with two traversal states |
| Q | [sorting/merge_sort/MP_Q.cpp](sorting/merge_sort/MP_Q.cpp) | Merge-sort pair counting with a height threshold |
| R | [greedy/scheduling/MP_R.cpp](greedy/scheduling/MP_R.cpp) | Deadline scheduling with custom quicksort |
| S | [searching/selection/MP_S.cpp](searching/selection/MP_S.cpp) | Median-of-medians order statistics |
| T | [sorting/radix_sort/MP_T.cpp](sorting/radix_sort/MP_T.cpp) | Radix sorting of tree distances and scheduling |
| U | [data_structures/heaps/MP_U.cpp](data_structures/heaps/MP_U.cpp) | Unfinished heap implementation |
| Z1 | [searching/ternary_search/MP_Z1.cpp](searching/ternary_search/MP_Z1.cpp) | Minimum bounding square for moving points |
| Z2 | [graph_problems/tree_greedy/MP_Z2.cpp](graph_problems/tree_greedy/MP_Z2.cpp) | Tree pruning and greedy placement of security vertices |

### Alternative implementations

| Code | Variant | Solution | Original filename |
| --- | --- | --- | --- |
| B | lambda | [MP_B.cpp](graph_problems/flood_fill/variants/lambda/MP_B.cpp) | `ZadB_lambda.cpp` |
| B | dfs_entry | [MP_B.cpp](graph_problems/flood_fill/variants/dfs_entry/MP_B.cpp) | `ZadB_z_wejdzDFS.cpp` |
| F | changed | [MP_F.cpp](graph_problems/tree_traversals/variants/changed/MP_F.cpp) | `ZadFChanged.cpp` |
| F | except | [MP_F.cpp](graph_problems/tree_traversals/variants/except/MP_F.cpp) | `ZadFexcept.cpp` |
| F | rewritten | [MP_F.cpp](graph_problems/tree_traversals/variants/rewritten/MP_F.cpp) | `ZadFrewritten.cpp` |
| F | commented_fragment | [MP_F.cpp](graph_problems/tree_traversals/variants/commented_fragment/MP_F.cpp) | `beenWritingThisForSomeTIme.cpp` |
| I | original_driver | [MP_I.cpp](data_structures/binary_search_trees/variants/original_driver/MP_I.cpp) | `main.cpp` |
| J | dbl | [MP_J.cpp](data_structures/hash_tables/variants/dbl/MP_J.cpp) | `ZadJdbl.cpp` |
| J | dblfunc | [MP_J.cpp](data_structures/hash_tables/variants/dblfunc/MP_J.cpp) | `ZadJdblFunc.cpp` |
| J | str | [MP_J.cpp](data_structures/hash_tables/variants/str/MP_J.cpp) | `ZadJstr.cpp` |
| J | wreh | [MP_J.cpp](data_structures/hash_tables/variants/wreh/MP_J.cpp) | `ZadJwreh.cpp` |
| K | int | [MP_K.cpp](strings/rolling_hash/variants/int/MP_K.cpp) | `ZadKint.cpp` |
| M | nieobj | [MP_M.cpp](graph_problems/bfs/variants/nieobj/MP_M.cpp) | `ZadMnieobj.cpp` |
| M | from_start | [MP_M.cpp](graph_problems/bfs/variants/from_start/MP_M.cpp) | `ZadModStart.cpp` |
| M | stupid | [MP_M.cpp](graph_problems/bfs/variants/stupid/MP_M.cpp) | `ZadMstupid.cpp` |
| N | version_1_copy | [MP_N.cpp](graph_problems/topological_sort/variants/version_1_copy/MP_N.cpp) | `ZadN1 copy.cpp` |
| N | version_1 | [MP_N.cpp](graph_problems/topological_sort/variants/version_1/MP_N.cpp) | `ZadN1.cpp` |
| N | 2lessmem | [MP_N.cpp](graph_problems/topological_sort/variants/2lessmem/MP_N.cpp) | `ZadN2lessMem.cpp` |
| N | 2stack | [MP_N.cpp](graph_problems/topological_sort/variants/2stack/MP_N.cpp) | `ZadN2stack.cpp` |
| O | correct | [MP_O.cpp](graph_problems/euler_trails/variants/correct/MP_O.cpp) | `ZadOcorrect.cpp` |
| O | edgevector | [MP_O.cpp](graph_problems/euler_trails/variants/edgevector/MP_O.cpp) | `ZadOedgeVector.cpp` |
| O | good | [MP_O.cpp](graph_problems/euler_trails/variants/good/MP_O.cpp) | `ZadOgood.cpp` |
| O | int | [MP_O.cpp](graph_problems/euler_trails/variants/int/MP_O.cpp) | `ZadOint.cpp` |
| P | 2n | [MP_P.cpp](graph_problems/strongly_connected_components/variants/2n/MP_P.cpp) | `ZadP2n.cpp` |
| P | refactor | [MP_P.cpp](graph_problems/strongly_connected_components/variants/refactor/MP_P.cpp) | `ZadPrefactor.cpp` |
| Q | longlong | [MP_Q.cpp](sorting/merge_sort/variants/longlong/MP_Q.cpp) | `ZadQLongLong.cpp` |
| S | 2opt | [MP_S.cpp](searching/selection/variants/2opt/MP_S.cpp) | `ZadS2opt.cpp` |
| S | 2vectors | [MP_S.cpp](searching/selection/variants/2vectors/MP_S.cpp) | `ZadS2vectors.cpp` |
| S | rte | [MP_S.cpp](searching/selection/variants/rte/MP_S.cpp) | `ZadSRTE.cpp` |
| S | old | [MP_S.cpp](searching/selection/variants/old/MP_S.cpp) | `ZadSold.cpp` |
| Z1 | ll | [MP_Z1.cpp](searching/ternary_search/variants/ll/MP_Z1.cpp) | `ZadZ1LL.cpp` |
| Z1 | llternary | [MP_Z1.cpp](searching/ternary_search/variants/llternary/MP_Z1.cpp) | `ZadZ1LLternary.cpp` |
| Z1 | fixed | [MP_Z1.cpp](searching/ternary_search/variants/fixed/MP_Z1.cpp) | `ZadZ1fixed.cpp` |
| Z1 | simple | [MP_Z1.cpp](searching/ternary_search/variants/simple/MP_Z1.cpp) | `ZadZ1simple.cpp` |
| Z2 | dfs | [MP_Z2.cpp](graph_problems/tree_greedy/variants/dfs/MP_Z2.cpp) | `ZadZ2DFS.cpp` |
| Z2 | class | [MP_Z2.cpp](graph_problems/tree_greedy/variants/class/MP_Z2.cpp) | `ZadZ2class.cpp` |
| Z2 | good | [MP_Z2.cpp](graph_problems/tree_greedy/variants/good/MP_Z2.cpp) | `ZadZ2good.cpp` |
| Z2 | tree | [MP_Z2.cpp](graph_problems/tree_greedy/variants/tree/MP_Z2.cpp) | `ZadZ2tree.cpp` |

### Preservation and validation

Source bodies are preserved, including unfinished drafts. Variant names reflect
the original filenames and do not certify correctness. Auxiliary files remain local.
Local implementation includes for C, I are inlined to keep each catalog entry
in one file. Their original drivers and combined versions produce matching smoke-test output.

With GNU C++17, 58 of 60 programs compile and link. The 1
comment-only fragment is preserved and checked as an object file (`-c`).
The original and categorized versions have the same build results.

Existing build failures in this environment:

- [graph_problems/euler_trails/variants/correct/MP_O.cpp](graph_problems/euler_trails/variants/correct/MP_O.cpp): takes the address of temporary objects.
- [data_structures/heaps/MP_U.cpp](data_structures/heaps/MP_U.cpp): unfinished heap skeleton.

These checks validate source preservation and compilation, not full algorithm correctness.

## ASD

I took this course in my third semester.

30 problems, with 39 implementations including alternatives and drafts.

| Code | Solution | Main technique |
| --- | --- | --- |
| S01 | [data_structures/segment_trees/ASD_S01.cpp](data_structures/segment_trees/ASD_S01.cpp) | Permutation composition along tree paths using an Euler tour |
| S02 | [data_structures/segment_trees/ASD_S02.cpp](data_structures/segment_trees/ASD_S02.cpp) | Lazy range additions and range maxima for railway capacity |
| S03 | [data_structures/segment_trees/ASD_S03.cpp](data_structures/segment_trees/ASD_S03.cpp) | Generic lazy segment tree with its example driver |
| S04 | [data_structures/segment_trees/ASD_S04.cpp](data_structures/segment_trees/ASD_S04.cpp) | Lazy activation toggles, increments and weighted range sums |
| S05 | [data_structures/treaps/ASD_S05.cpp](data_structures/treaps/ASD_S05.cpp) | Implicit treap with split, join and lazy reversal |
| D01 | [dynamic_programming/counting_paths/ASD_D01.cpp](dynamic_programming/counting_paths/ASD_D01.cpp) | Counting bounded jumps along allowed positions |
| D02 | [dynamic_programming/weighted_intervals/ASD_D02.cpp](dynamic_programming/weighted_intervals/ASD_D02.cpp) | Maximum-value restaurant placement with spacing constraints |
| D03 | [dynamic_programming/string_sequences/ASD_D03.cpp](dynamic_programming/string_sequences/ASD_D03.cpp) | Longest common subsequence; edit-distance variant |
| D04 | [dynamic_programming/knapsack/ASD_D04.cpp](dynamic_programming/knapsack/ASD_D04.cpp) | One-dimensional 0/1 knapsack |
| D05 | [dynamic_programming/intervals/ASD_D05.cpp](dynamic_programming/intervals/ASD_D05.cpp) | Optimal cutting order with interval DP |
| D06 | [dynamic_programming/dag_paths/ASD_D06.cpp](dynamic_programming/dag_paths/ASD_D06.cpp) | Longest DAG paths through each vertex |
| D07 | [dynamic_programming/knapsack/ASD_D07.cpp](dynamic_programming/knapsack/ASD_D07.cpp) | Knapsack reconstruction with Hirschberg divide and conquer |
| D08 | [dynamic_programming/longest_increasing_subsequence/ASD_D08.cpp](dynamic_programming/longest_increasing_subsequence/ASD_D08.cpp) | LIS with predecessor reconstruction |
| D09 | [dynamic_programming/trees/ASD_D09.cpp](dynamic_programming/trees/ASD_D09.cpp) | Minimum-weight vertex cover on a tree |
| D10 | [dynamic_programming/subsets/ASD_D10.cpp](dynamic_programming/subsets/ASD_D10.cpp) | Subset DP for packing items into boxes |
| D11 | [dynamic_programming/games/ASD_D11.cpp](dynamic_programming/games/ASD_D11.cpp) | Gold-taking game with prefix sums and a monotonic deque |
| G01 | [graph_problems/two_sat/ASD_G01.cpp](graph_problems/two_sat/ASD_G01.cpp) | 2-SAT using strongly connected components |
| G02 | [graph_problems/biconnectivity/ASD_G02.cpp](graph_problems/biconnectivity/ASD_G02.cpp) | Low-link articulation checks and graph colouring |
| G03 | [graph_problems/floyd_warshall/ASD_G03.cpp](graph_problems/floyd_warshall/ASD_G03.cpp) | All-pairs shortest paths with Floyd-Warshall |
| G04 | [graph_problems/mean_cycles/ASD_G04.cpp](graph_problems/mean_cycles/ASD_G04.cpp) | Binary search on cycle mean with Bellman-Ford checks |
| G05 | [graph_problems/dijkstra/ASD_G05.cpp](graph_problems/dijkstra/ASD_G05.cpp) | Time-dependent shortest paths with periodic departure windows |
| G06 | [graph_problems/johnson/ASD_G06.cpp](graph_problems/johnson/ASD_G06.cpp) | All-pairs shortest paths with Johnson reweighting |
| G07 | [graph_problems/minimum_spanning_trees/ASD_G07.cpp](graph_problems/minimum_spanning_trees/ASD_G07.cpp) | Kruskal and DSU for membership in a minimum spanning tree |
| Z01 | [greedy/intervals/ASD_Z01.cpp](greedy/intervals/ASD_Z01.cpp) | Sweep over interval endpoints to satisfy photo counts |
| Z02 | [greedy/cache_replacement/ASD_Z02.cpp](greedy/cache_replacement/ASD_Z02.cpp) | Offline cache replacement using next occurrences |
| Z03 | [greedy/scheduling/ASD_Z03.cpp](greedy/scheduling/ASD_Z03.cpp) | Weighted job selection with interval feasibility checks |
| Z04 | [graph_problems/tree_greedy/ASD_Z04.cpp](graph_problems/tree_greedy/ASD_Z04.cpp) | Greedy pairing of marked endpoints on a tree |
| Z05 | [greedy/priority_queues/ASD_Z05.cpp](greedy/priority_queues/ASD_Z05.cpp) | Repeated pairing of earliest finishing items |
| Z06 | [greedy/priority_queues/ASD_Z06.cpp](greedy/priority_queues/ASD_Z06.cpp) | Rocket-module selection with a maximum-weight heap |
| X01 | [arrays/prefix_xor/ASD_X01.cpp](arrays/prefix_xor/ASD_X01.cpp) | Randomized parity fingerprints and equal prefix XORs |

### Alternative implementations

| Code | Variant | Solution | Original filename |
| --- | --- | --- | --- |
| S01 | hh | [ASD_S01.cpp](data_structures/segment_trees/variants/hh/ASD_S01.cpp) | `S01hh.cpp` |
| S01 | sd01 | [ASD_S01.cpp](data_structures/segment_trees/variants/sd01/ASD_S01.cpp) | `SD01.cpp` |
| S01 | test | [ASD_S01.cpp](data_structures/segment_trees/variants/test/ASD_S01.cpp) | `S01test.cpp` |
| S02 | sum_tree | [ASD_S02.cpp](data_structures/segment_trees/variants/sum_tree/ASD_S02.cpp) | `sum_tree.cpp` |
| D03 | editodl | [ASD_D03.cpp](dynamic_programming/string_sequences/variants/editodl/ASD_D03.cpp) | `D03editodl.cpp` |
| G02 | help | [ASD_G02.cpp](graph_problems/biconnectivity/variants/help/ASD_G02.cpp) | `G02help.cpp` |
| G07 | help | [ASD_G07.cpp](graph_problems/minimum_spanning_trees/variants/help/ASD_G07.cpp) | `G07help.cpp` |
| Z02 | pq | [ASD_Z02.cpp](greedy/cache_replacement/variants/pq/ASD_Z02.cpp) | `Z02pq.cpp` |
| Z02 | set | [ASD_Z02.cpp](greedy/cache_replacement/variants/set/ASD_Z02.cpp) | `Z02set.cpp` |

### Preservation and validation

Source bodies are preserved, including unfinished drafts. Variant names reflect
the original filenames and do not certify correctness. Auxiliary files remain local.
Local implementation includes for S03 are inlined to keep each catalog entry
in one file. Their original drivers and combined versions produce matching smoke-test output.

With GNU C++17, all 39 programs compile and link. G06 already includes the explicit
`<cassert>` header required by this compiler; its algorithm is unchanged.

These checks validate source preservation and compilation, not full algorithm correctness.

## ASD2

I took this course in my fourth semester.

20 problems, with 25 implementations including alternatives and drafts.

| Code | Solution | Main technique |
| --- | --- | --- |
| A | [graph_problems/max_flow/ASD2_A.cpp](graph_problems/max_flow/ASD2_A.cpp) | BFS augmenting paths for supply and demand |
| B | [graph_problems/min_cut/ASD2_B.cpp](graph_problems/min_cut/ASD2_B.cpp) | Grid partitioning with maximum flow and a residual cut |
| C | [graph_problems/max_flow/ASD2_C.cpp](graph_problems/max_flow/ASD2_C.cpp) | Push-relabel maximum flow and relabelling variants |
| D | [graph_problems/bipartite_matching/ASD2_D.cpp](graph_problems/bipartite_matching/ASD2_D.cpp) | Augmenting-path test for a perfect matching |
| E | [graph_problems/bipartite_matching/ASD2_E.cpp](graph_problems/bipartite_matching/ASD2_E.cpp) | Grid matching, vertex cover and independent set |
| F | [strings/kmp/ASD2_F.cpp](strings/kmp/ASD2_F.cpp) | Prefix-function detection of periodic prefixes |
| G | [strings/z_function/ASD2_G.cpp](strings/z_function/ASD2_G.cpp) | Forward and reverse Z-functions with coverage counting |
| H | [strings/aho_corasick/ASD2_H.cpp](strings/aho_corasick/ASD2_H.cpp) | Forbidden binary patterns and automaton cycle detection |
| I | [strings/suffix_arrays/ASD2_I.cpp](strings/suffix_arrays/ASD2_I.cpp) | Doubling ranks and LCPs for repeated integer substrings |
| J | [strings/suffix_arrays/ASD2_J.cpp](strings/suffix_arrays/ASD2_J.cpp) | Suffix ranks and adjacent LCPs for repeated character substrings |
| K | [geometry/line_arrangements/ASD2_K.cpp](geometry/line_arrangements/ASD2_K.cpp) | Line-arrangement face counts and point sign signatures |
| L | [geometry/convex_hulls/ASD2_L.cpp](geometry/convex_hulls/ASD2_L.cpp) | Graham scan and doubled convex-hull area |
| M | [geometry/sweep_line/ASD2_M.cpp](geometry/sweep_line/ASD2_M.cpp) | Axis-aligned intersections with binary search on trimming |
| N | [geometry/sweep_line/ASD2_N.cpp](geometry/sweep_line/ASD2_N.cpp) | Circle nesting using sweep-line events |
| O | [arithmetic/fft/ASD2_O.cpp](arithmetic/fft/ASD2_O.cpp) | Large-integer multiplication using complex FFT |
| P | [number_theory/discrete_logarithms/ASD2_P.cpp](number_theory/discrete_logarithms/ASD2_P.cpp) | Baby-step giant-step discrete logarithms |
| R | [linear_algebra/matrices/ASD2_R.cpp](linear_algebra/matrices/ASD2_R.cpp) | Linear recurrences with modular matrix exponentiation |
| S | [number_theory/primality/ASD2_S.cpp](number_theory/primality/ASD2_S.cpp) | Miller-Rabin-style strong probable-prime testing |
| T | [linear_algebra/xor_basis/ASD2_T.cpp](linear_algebra/xor_basis/ASD2_T.cpp) | Greedy minimum-cost basis with binary Gaussian elimination |
| W | [graph_problems/lowest_common_ancestor/ASD2_W.cpp](graph_problems/lowest_common_ancestor/ASD2_W.cpp) | Dynamic tree-path queries using Euler tours and segment trees |

### Alternative implementations

| Code | Variant | Solution | Original filename |
| --- | --- | --- | --- |
| C | global | [ASD2_C.cpp](graph_problems/max_flow/variants/global/ASD2_C.cpp) | `Cglobal.cpp` |
| C | queue | [ASD2_C.cpp](graph_problems/max_flow/variants/queue/ASD2_C.cpp) | `Cqueue.cpp` |
| N | first | [ASD2_N.cpp](geometry/sweep_line/variants/first/ASD2_N.cpp) | `N_first.cpp` |
| O | old | [ASD2_O.cpp](arithmetic/fft/variants/old/ASD2_O.cpp) | `Oold.cpp` |
| T | old | [ASD2_T.cpp](linear_algebra/xor_basis/variants/old/ASD2_T.cpp) | `Told.cpp` |

### Preservation and validation

Source bodies are preserved, including unfinished drafts. Variant names reflect
the original filenames and do not certify correctness. Auxiliary files remain local.

With GNU C++17, all 25 programs compile and link. The four implementations that
use `assert` now include `<cassert>` explicitly; their algorithms and formatting
are unchanged.

These checks validate source preservation and compilation, not full algorithm correctness.

## AN

I took this course in my fifth semester.

7 problems, with 9 implementations including alternatives and drafts.

| Code | Solution | Main technique |
| --- | --- | --- |
| A | [numerical_methods/summation/AN_A.cpp](numerical_methods/summation/AN_A.cpp) | Compensated floating-point summation |
| B | [numerical_methods/linear_systems/AN_B.cpp](numerical_methods/linear_systems/AN_B.cpp) | LU decomposition with partial pivoting and triangular solves |
| C | [numerical_methods/orthogonalization/AN_C.cpp](numerical_methods/orthogonalization/AN_C.cpp) | Gram-Schmidt orthonormalization |
| D | [numerical_methods/eigenvalues/AN_D.cpp](numerical_methods/eigenvalues/AN_D.cpp) | Eigenvalues of a 2-by-2 substitution matrix |
| E | [numerical_methods/eigenvalues/AN_E.cpp](numerical_methods/eigenvalues/AN_E.cpp) | QR iteration for matrix eigenvalues |
| F | [numerical_methods/big_integer_division/AN_F.cpp](numerical_methods/big_integer_division/AN_F.cpp) | Newton reciprocal iteration with NTT multiplication |
| G | [numerical_methods/optimization/AN_G.cpp](numerical_methods/optimization/AN_G.cpp) | Gradient descent for a two-variable objective |

### Alternative implementations

| Code | Variant | Solution | Original filename |
| --- | --- | --- | --- |
| E | help | [AN_E.cpp](numerical_methods/eigenvalues/variants/help/AN_E.cpp) | `Ehelp.cpp` |
| F | help | [AN_F.cpp](numerical_methods/big_integer_division/variants/help/AN_F.cpp) | `Fhelp.cpp` |

### Preservation and validation

Source bodies are preserved, including unfinished drafts. Variant names reflect
the original filenames and do not certify correctness. Auxiliary files remain local.
Local implementation includes for F are inlined to keep each catalog entry
in one file. Their original drivers and combined versions produce matching smoke-test output.
The existing KACTL-derived multiplication helper used by F retains its source attribution
in both implementations.

With GNU C++17, 8 of 9 programs compile and link.
The original and categorized versions have the same build results.

Existing build failures in this environment:

- [numerical_methods/linear_systems/AN_B.cpp](numerical_methods/linear_systems/AN_B.cpp): `assert` requires an explicit `<cassert>` include with this compiler.

These checks validate source preservation and compilation, not full algorithm correctness.
