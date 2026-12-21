# Roadmap

**Goal:** at least as comprehensive as the reference libraries below combined, but readable and tested.
**Priorities:** **P0** core, done first; **P1** strong, regularly needed at high rating; **P2** specialist or niche.
Tick an item (`[x]`) only when it meets the definition of done in [conventions.md](conventions.md#7-when-a-component-is-done).

**References** (the tags after each item say which have it, as a pointer for reading their approach):

| Tag | Source |
|---|---|
| K | [kth-competitive-programming/kactl](https://github.com/kth-competitive-programming/kactl) (ICPC book) |
| D | [Marszpace/icpc-template](https://github.com/Marszpace/icpc-template), branch `vn-icpc-danang-2026-fill` (team's KACTL fork) |
| B | [ttamx/icpc-book](https://github.com/ttamx/icpc-book) (ICPC book) |
| L | [ttamx/cp-library](https://github.com/ttamx/cp-library) (library) |
| S | [ShahjalalShohag/code-library](https://github.com/ShahjalalShohag/code-library) (library) |
| + | not in any reference; added for coverage (usually because a Library Checker problem exists) |

`LC:` names Library Checker problem ids to test against (all checked against the pinned problem repo).
References are for algorithm ideas only: their code is rewritten to our conventions, never copied as is.

## Design decisions that cut across many files
- **Segment trees are generic over a monoid** (and a monoid action for lazy trees). The common monoids and actions (sum, min, max, min/max with count or index, affine, set, add) are written once in `ds/monoids.h`, after L `group/`. Problem-specific monoids are written inline.
- **One graph representation is not imposed.** Algorithms take `vector<vector<int>>` adjacency lists, or edge lists where weights matter. Flow algorithms own their graph structure.
- **Modular code is templated on the modint type** (works with `Mint<MOD>`, the dynamic modint and the Montgomery modint).
- **Polynomials:** `poly/ntt.h` holds the convolution core; FPS operations build on it. Everything is templated on a modint with an NTT-friendly modulus, and `convolution-any-mod` lifts this to arbitrary moduli.
- **Geometry** is templated on the coordinate type (`long long` exact, or `long double`), with a shared epsilon convention documented in `geometry/point.h`.

## misc
- [x] P0 `binary-search`: integer and real "first true", documented for both directions. Refs: S
- [x] P0 `ternary-search`: integer unimodal search and golden-section search on reals. Refs: K
- [x] P0 `coordinate-compression`: compress, rank lookup, recovery. Refs: —
- [x] P0 `custom-hash`: splitmix64 hash for `unordered_map` / `gp_hash_table` (anti-hack). Refs: K B S. LC: associative_array
- [x] P1 `interval-map`: map of disjoint intervals → value, assign/split (ODT). Refs: K D S
- [x] P1 `interval-cover`: minimum intervals covering a range. Refs: K
- [x] P1 `bit-tricks`: subset/superset iteration, Gosper's next combination, Gray code. Refs: S
- [x] P1 `bigint`: signed big integers, + − × (via convolution) ÷ by small, compare, I/O. Refs: S. LC: addition_of_big_integers, multiplication_of_big_integers
- [x] P1 `permutation`: compose, inverse, power, cycles, parity, rank/unrank (factoradic; rank in any ring). Refs: K S
- [x] P1 `inversion-count`: merge-sort or BIT inversion count. Refs: S
- [x] P1 `parallel-binary-search`: offline template. Refs: S
- [x] P1 `subarray-aggregates`: the O(log) distinct values of OR/AND/gcd over subarrays ending at each r. Refs: S
- [ ] P2 `constant-intervals`: split a monotone function into constant runs. Refs: K
- [ ] P2 `permutation-root`: k-th root of a permutation. Refs: S
- [ ] P2 `xor-range-enumerate`: x with l ≤ x⊕p < r as O(log) aligned blocks. Refs: B L
- [ ] P2 `xor-intervals`: {x⊕y : x ∈ [l1,r1), y ∈ [l2,r2)} as O(log V) intervals. Refs: B L
- [ ] P2 `trygub-num`: big number in base b with fast ±x·b^e and digit queries. Refs: S
- [ ] P2 `negative-base`: base −2 (and −b) representation. Refs: S
- [ ] P2 `radix-conversion`: converting long digit strings between bases. Refs: D
- [ ] P2 `dates`: day counts, day of week, date ↔ index. Refs: S
- [ ] P2 `expression-parser`: precedence/associativity parser. Refs: S
- [ ] P2 `josephus`: k-th survivor, O(k log n) and O(n) versions. Refs: S
- [ ] P2 `mex-of-subarrays`: MEX of all subarrays. Refs: S
- [ ] P2 `knight-distance`: knight moves on an infinite grid in O(1). Refs: S
- [ ] P2 `balanced-bracket-tree`: bracket sequence → nesting tree. Refs: S
- [ ] P2 `meet-in-the-middle`: subset-sum style MITM template. Refs: S
- [ ] P2 `game-theory`: Sprague–Grundy helpers, green and blue-red Hackenbush, matching game on a graph, alpha-beta template. Refs: S

## ds: data structures
- [x] P0 `prefix-sums`: 1D and 2D (submatrix sums). Refs: K S. LC: static_range_sum
- [x] P0 `difference-array`: 1D and 2D range add, then rebuild. Refs: —
- [x] P0 `dsu`: union-find with sizes. Refs: K L S. LC: unionfind
- [x] P0 `dsu-rollback`: union by size with undo. Refs: K S. LC: persistent_unionfind
- [x] P0 `weighted-dsu`: potentials (differences) between elements, generic group. Refs: S. LC: unionfind_with_potential, unionfind_with_potential_non_commutative_group
- [x] P0 `fenwick-tree`: point add, prefix/range sum, lower_bound on prefix sums. Refs: K L S. LC: point_add_range_sum
- [x] P0 `fenwick-range`: range add + range sum. Refs: S
- [x] P0 `fenwick-2d`: dense 2D BIT, plus a rectangle-add rectangle-sum version. Refs: K S
- [x] P0 `fenwick-2d-offline`: 2D BIT on reserved points with compressed coordinates. Refs: K. LC: point_add_rectangle_sum, rectangle_sum
- [x] P0 `monoids`: shared monoid / monoid-action structs for the segment trees. Refs: L
- [x] P0 `segtree`: generic monoid segment tree (iterative), max_right/min_left. Refs: K L S. LC: point_set_range_composite
- [x] P0 `lazy-segtree`: generic lazy propagation, max_right/min_left. Refs: K D L S. LC: range_affine_range_sum, range_affine_point_get
- [x] P0 `sparse-table`: idempotent static RMQ in O(1). Refs: K L S. LC: staticrmq
- [x] P0 `monotone-queue`: sliding window min/max (monotone deque). Refs: S
- [x] P0 `fold-deque`: queue/deque of monoid elements with O(1) fold (two stacks). Refs: S. LC: queue_operate_all_composite, deque_operate_all_composite
- [x] P1 `disjoint-sparse-table`: static associative range queries in O(1). Refs: S. LC: static_range_sum
- [x] P1 `segtree-beats`: chmin/chmax/add with sum (the `fail` hook of `lazy-segtree` + `LazyChminChmaxAddSum`, `LazyModSum` in `monoids`). Refs: D B S. LC: range_chmin_chmax_add_range_sum
- [x] P1 `persistent-segtree`: versions, k-th smallest in a range. Refs: D S. LC: range_kth_smallest
- [x] P1 `dynamic-segtree`: indices up to 1e18 with lazily created nodes. Refs: L S. LC: point_set_range_composite_large_array
- [x] P1 `segtree-merge`: merging segment trees (small-to-large on trees). Refs: S
- [x] P1 `li-chao-tree`: line and segment add, min query; a dynamic (sparse) version. Refs: D L S. LC: line_add_get_min, segment_add_get_min
- [x] P1 `line-container`: fully dynamic CHT (KACTL-style). Refs: K B L S. LC: line_add_get_min
- [x] P1 `cht-monotone`: monotone slopes/queries convex hull trick with a deque. Refs: S
- [x] P1 `implicit-treap`: split/merge, reverse, range ops with lazy tags. Refs: K B L S. LC: dynamic_sequence_range_affine_range_sum, range_reverse_range_sum
- [x] P1 `link-cut-tree`: path aggregates, lazy path updates, reroot. Refs: K B L S. LC: dynamic_tree_vertex_add_path_sum, dynamic_tree_vertex_set_path_composite
- [x] P1 `wavelet-matrix`: k-th smallest, rank, frequency in a range. Refs: B S. LC: range_kth_smallest, static_range_frequency
- [x] P1 `mo`: Mo's algorithm, with Hilbert order. Refs: K S. LC: static_range_inversions_query
- [x] P1 `mo-with-updates`: Mo with a time dimension. Refs: S
- [x] P1 `mo-rollback`: add-only Mo with rollback (Mo + DSU). Refs: S
- [x] P1 `ordered-set`: pb_ds tree with order statistics. Refs: K S. LC: ordered_set
- [x] P1 `binary-trie`: insert/erase/count, xor min/max, k-th. Refs: L. LC: set_xor_min
- [x] P1 `fast-set`: 64-ary bitset tree over [0, n): next/prev in O(log₆₄ n). Refs: L. LC: predecessor_problem
- [x] P1 `cartesian-tree`. Refs: L S. LC: cartesian_tree
- [x] P1 `dynamic-connectivity`: offline, segment tree over time + rollback DSU. Refs: D S. LC: dynamic_graph_vertex_add_component_sum
- [x] P1 `sqrt-decomposition`: block template with lazy tags (including reverse). Refs: S
- [x] P1 `static-range-distinct`: offline distinct count in a range (BIT sweep). Refs: +. LC: static_range_count_distinct
- [x] P1 `meldable-heap`: leftist/skew heap, with a persistent variant. Refs: S
- [ ] P2 `persistent-array`. Refs: S
- [ ] P2 `persistent-trie`: versioned binary trie (xor queries over ranges). Refs: S
- [ ] P2 `persistent-dsu`: partially and fully persistent. Refs: S. LC: persistent_unionfind
- [ ] P2 `persistent-queue`. Refs: L S. LC: persistent_queue
- [ ] P2 `persistent-lazy-segtree`. Refs: S. LC: persistent_range_affine_range_sum
- [ ] P2 `persistent-treap`. Refs: S
- [ ] P2 `persistent-li-chao`, `persistent-cht`. Refs: S
- [ ] P2 `splay-tree`. Refs: L
- [ ] P2 `euler-tour-tree`: dynamic forest with subtree aggregates. Refs: B. LC: dynamic_tree_subtree_add_subtree_sum
- [ ] P2 `top-tree`: dynamic top tree. Refs: S
- [ ] P2 `sparse-table-2d`. Refs: S
- [ ] P2 `sqrt-tree`: O(1) query with O(n log log n) build. Refs: S
- [ ] P2 `segtree-2d`: dynamic 2D segment tree. Refs: S
- [ ] P2 `segtree-arithmetic`: range add of arithmetic progressions. Refs: S
- [ ] P2 `xor-segtree`: segment tree with global xor-index shifts. Refs: S
- [ ] P2 `mo-on-tree`, `mo-online`, `mo-4d`. Refs: S
- [ ] P2 `queue-undo`: queue-like undo on rollback structures. Refs: S
- [ ] P2 `static-to-dynamic`: binary grouping for insert-only structures. Refs: S
- [ ] P2 `offset-multiset`: the "Venice technique" (global add over a set). Refs: S
- [ ] P2 `permutation-tree`: common-interval decomposition. Refs: S. LC: common_interval_decomposition_tree
- [ ] P2 `custom-bitset`: dynamic-size bitset with find_next, shifts and ranges. Refs: L S
- [ ] P2 `range-inversion-online`: online range inversion count, sqrt blocks. Refs: B
- [ ] P2 `range-mode`: online range mode in O(√n). Refs: +. LC: static_range_mode_query
- [ ] P2 `double-ended-pq`: min-max heap or two heaps. Refs: +. LC: double_ended_priority_queue

## graph
- [x] P0 `dijkstra`: with path recovery. Refs: S. LC: shortest_path
- [x] P0 `bfs-01`: 0-1 BFS. Refs: S
- [x] P0 `bellman-ford`: negative cycle detection and recovery; difference constraints in the notes. Refs: K S
- [x] P0 `floyd-warshall`: with negative cycle handling. Refs: K S
- [x] P0 `topological-sort`: Kahn, cycle detection and recovery. Refs: K S. LC: cycle_detection
- [x] P0 `scc`: Tarjan, components in topological order, condensation DAG. Refs: K L S. LC: scc
- [x] P0 `two-sat`. Refs: K L S. LC: two_sat
- [x] P0 `low-link`: bridges, articulation points, 2-edge-connected components. Refs: L S. LC: two_edge_connected_components
- [x] P0 `biconnected-components`: BCCs and the block-cut tree. Refs: K D S. LC: biconnected_components
- [x] P0 `mst`: Kruskal, and Prim for dense graphs. Refs: S. LC: minimum_spanning_tree
- [x] P0 `undirected-cycle`: find any cycle in an undirected graph. Refs: S. LC: cycle_detection_undirected
- [x] P1 `euler-path`: directed and undirected, with edge ids. Refs: K S. LC: eulerian_trail_directed, eulerian_trail_undirected
- [x] P1 `directed-mst`: Tarjan's O(m log n) Chu–Liu/Edmonds. Refs: K S. LC: directedmst
- [x] P1 `dominator-tree`. Refs: D B S. LC: dominatortree
- [x] P1 `k-shortest-walks`: Eppstein. Refs: D B S. LC: k_shortest_walk
- [x] P1 `min-mean-cycle`: Karp. Refs: D S
- [x] P1 `chromatic-number`: O(2ⁿ n) inclusion–exclusion. Refs: D S. LC: chromatic_number
- [x] P1 `max-clique`: maximum clique / maximum independent set, for n up to about 60. Refs: K S. LC: maximum_independent_set
- [x] P1 `boruvka`: MST in O(m log n) with an implicit-edge oracle. Refs: S
- [x] P1 `count-cycles-3-4`: triangle and 4-cycle counting. Refs: S. LC: enumerate_triangles
- [x] P1 `complement-bfs`: BFS / components in the complement graph. Refs: S
- [x] P1 `segment-tree-graph`: shortest paths with range-to-range edges. Refs: S
- [x] P1 `steiner-tree`: O(3ᵏ n + 2ᵏ m log m). Refs: S. LC: minimum_steiner_tree
- [x] P1 `incremental-scc`: the time when each edge joins an SCC (offline D&C). Refs: +. LC: incremental_scc
- [x] P1 `manhattan-mst`: see geometry. Refs: K D B S. LC: manhattanmst
- [ ] P2 `maximal-cliques`: Bron–Kerbosch. Refs: K
- [ ] P2 `edge-coloring`: Vizing for simple graphs; bipartite Δ-coloring. Refs: K S
- [ ] P2 `spfa`, `johnson`: all-pairs with negative edges. Refs: S
- [ ] P2 `chordal-graph`: MCS, perfect elimination order, recognition. Refs: S
- [ ] P2 `cactus`: cactus decomposition. Refs: S
- [ ] P2 `st-numbering`. Refs: S
- [ ] P2 `three-edge-connected`. Refs: S. LC: three_edge_connected_components
- [ ] P2 `online-bridges`: incremental bridges. Refs: S
- [ ] P2 `dynamic-mst-offline`. Refs: S
- [ ] P2 `min-diameter-spanning-tree`. Refs: S
- [ ] P2 `min-weight-cycle`: per edge and per vertex. Refs: S
- [ ] P2 `replacement-paths`: shortest path avoiding each edge. Refs: S
- [ ] P2 `chinese-postman`. Refs: S
- [ ] P2 `stable-marriage`. Refs: S
- [ ] P2 `tree-orientation`, `dag-reachability` (bitset). Refs: S
- [ ] P2 `count-cliques`: number of cliques of each size. Refs: S
- [ ] P2 `chromatic-polynomial`. Refs: S
- [ ] P2 `three-sat`: randomized/backtracking 3-SAT for small instances. Refs: S
- [ ] P2 `planar-min-cut`, `planar-gomory-hu`: via the dual graph. Refs: S

## flow: flows and matchings
- [x] P0 `dinic`: max flow with min cut recovery. Refs: K D B L S. LC: bipartitematching
- [x] P0 `min-cost-flow`: SSP with potentials (Dijkstra), negative edges handled. Refs: K B L S. LC: min_cost_b_flow (via a b-flow wrapper)
- [x] P0 `hopcroft-karp`: bipartite matching. Refs: K B L S. LC: bipartitematching
- [x] P1 `kuhn`: simple DFS augmenting matching. Refs: K S
- [x] P1 `min-vertex-cover`: König, from a maximum matching. Refs: K
- [x] P1 `push-relabel`: highest-label with gap heuristic. Refs: K
- [x] P1 `hungarian`: assignment in O(n²m). Refs: K B S. LC: assignment
- [x] P1 `general-matching`: Edmonds blossom, and the randomized (Tutte matrix) version. Refs: K B L S. LC: general_matching
- [x] P1 `flow-lower-bounds`: feasible circulation, max/min flow with lower bounds, also for min-cost flow. Refs: S
- [x] P1 `global-min-cut`: Stoer–Wagner. Refs: K S
- [x] P1 `gomory-hu`. Refs: K S
- [x] P1 `binary-optimization`: minimize submodular unary/pairwise/ternary terms by min cut. Refs: B L
- [x] P1 `max-closure`: maximum weight closure / project selection. Refs: S
- [ ] P2 `general-weighted-matching`. Refs: B L S. LC: general_weighted_matching
- [ ] P2 `k-ary-optimization`: Monge pairwise terms over k labels. Refs: B L
- [ ] P2 `min-cost-flow-negative-cycles`: cycle canceling / network simplex. Refs: S
- [ ] P2 `max-density-subgraph`. Refs: S
- [ ] P2 `unique-min-cut`: is the minimum cut unique. Refs: S
- [ ] P2 `vertex-cover-general`: minimum-cost vertex cover in general graphs (small n). Refs: S
- [ ] P2 `matroid-intersection`: generic oracle version, with the graphic/colour and linear/colour instances. Refs: S
- [ ] P2 `weighted-bipartite-matching`: maximum weight (not necessarily perfect). Refs: K B

## tree
- [x] P0 `lca`: binary lifting with k-th ancestor and jump. Refs: K S. LC: lca, jump_on_tree
- [x] P0 `lca-rmq`: Euler tour + sparse table, O(1) query. Refs: K S
- [x] P0 `hld`: path and subtree decomposition (composes with segtree). Refs: K L S. LC: vertex_add_path_sum, vertex_set_path_composite, vertex_add_subtree_sum
- [x] P0 `centroid-decomposition`. Refs: D S. LC: frequency_table_of_tree_distance
- [x] P0 `rerooting`: generic all-roots DP. Refs: +. LC: tree_path_composite_sum
- [x] P0 `tree-diameter`: with path recovery. Refs: S. LC: tree_diameter
- [x] P1 `euler-tour`: tin/tout, subtree as a range. Refs: S
- [x] P1 `virtual-tree`: auxiliary (compressed) tree. Refs: K S
- [x] P1 `dsu-on-tree`: small-to-large. Refs: D S
- [x] P1 `tree-hash`: rooted and unrooted isomorphism. Refs: D S. LC: rooted_tree_isomorphism_classification
- [x] P1 `static-top-tree`: path/subtree DP with point updates, including the rerooting version. Refs: B L. LC: point_set_tree_path_composite_sum, point_set_tree_path_composite_sum_fixed_root
- [x] P1 `prufer-code`: encode and decode. Refs: S
- [x] P1 `kruskal-reconstruction-tree`. Refs: S
- [x] P1 `path-intersection`: intersection and union of two tree paths. Refs: S
- [x] P1 `contour-query`: centroid-based point add / range-of-distance sum. Refs: +. LC: vertex_add_range_contour_sum_on_tree, vertex_get_range_contour_add_on_tree
- [ ] P2 `persistent-centroid`: persistent centroid decomposition. Refs: S
- [ ] P2 `long-path-decomposition`: O(n) depth DP merging. Refs: S
- [ ] P2 `dynamic-diameter`: diameter under edge weight updates. Refs: S
- [ ] P2 `binarize-tree`. Refs: S
- [ ] P2 `tree-distance-counts`: number of paths of each length (centroid + FFT). Refs: S. LC: frequency_table_of_tree_distance
- [ ] P2 `level-ancestor`: ladder decomposition, O(1) query. Refs: +

## math: modular arithmetic, combinatorics, linear algebra, numerical
- [x] P0 `modint`: compile-time modulus. Refs: K B L S
- [x] P0 `dynamic-modint`: runtime modulus (Barrett reduction). Refs: K B L
- [x] P0 `combinatorics`: factorials, inverse factorials, nCr, nPr, multinomial, Catalan, inverse table. Refs: K D L S. LC: binomial_coefficient_prime_mod, factorial
- [x] P0 `matrix`: struct with ×, power, identity; generic over the scalar. Refs: K L S. LC: matrix_product, pow_of_matrix
- [x] P1 `montgomery-modint`: fast 32/64-bit modint for an odd modulus. Refs: B L
- [x] P1 `gauss-mod`: solve, rank, inverse, determinant over a prime field. Refs: K D B S. LC: system_of_linear_equations, matrix_det, inverse_matrix, matrix_rank
- [x] P1 `gauss-double`: solve with partial pivoting, rank, inverse, determinant. Refs: K B S
- [x] P1 `gauss-mod2`: bitset elimination: solve, rank, inverse, determinant. Refs: K S. LC: system_of_linear_equations_mod_2, matrix_rank_mod_2, inverse_matrix_mod_2, matrix_det_mod_2, matrix_product_mod_2
- [x] P1 `det-arbitrary-mod`: determinant modulo any m (Euclid-style elimination). Refs: K S. LC: matrix_det_arbitrary_mod
- [x] P1 `xor-basis`: linear basis over GF(2): max xor, k-th xor, reduced form, weighted basis. Refs: D B S
- [x] P1 `berlekamp-massey`. Refs: K B S. LC: find_linear_recurrence
- [x] P1 `lagrange-interpolation`: values at 0..n−1 → value at x; general points; coefficient extraction; Newton (binomial) basis. Refs: D B L S. LC: polynomial_interpolation
- [x] P1 `matrix-tree-theorem`: spanning tree and arborescence counts. Refs: S. LC: counting_spanning_tree_undirected, counting_spanning_tree_directed
- [x] P1 `fraction`: exact rational with normalization and comparison. Refs: +
- [x] P1 `combinatorial-sequences`: Stirling (both kinds, row and column), Bell, Bernoulli, partitions, derangements, q-binomials (q-Lucas). Refs: S. LC: stirling_number_of_the_first_kind, stirling_number_of_the_second_kind, stirling_number_of_the_first_kind_fixed_k, stirling_number_of_the_second_kind_fixed_k, bell_number, bernoulli_number, partition_function, montmort_number_mod, q_binomial_coefficient_prime_mod
- [x] P1 `characteristic-polynomial`: Hessenberg O(n³). Refs: S. LC: characteristic_polynomial
- [ ] P2 `simplex`: LP (double). Refs: K B S
- [ ] P2 `integration`: Simpson, adaptive Simpson, Romberg. Refs: K B S
- [ ] P2 `polynomial-roots`: real roots of a polynomial; basic double polynomial ops. Refs: K
- [ ] P2 `tridiagonal`: Thomas algorithm. Refs: K S
- [ ] P2 `hill-climbing`: local search / annealing template. Refs: K
- [ ] P2 `reeds-sloane`: shortest linear recurrence modulo a composite. Refs: S
- [ ] P2 `sparse-determinant`: Wiedemann (black-box) determinant. Refs: S
- [ ] P2 `structured-determinants`: cyclic, permutant and product matrices. Refs: S
- [ ] P2 `permanent`, `hafnian`. Refs: S
- [ ] P2 `freivalds`: randomized matrix product check. Refs: S
- [ ] P2 `vandermonde`: solving Vandermonde systems. Refs: S
- [ ] P2 `gf2k`: finite field GF(2^k) arithmetic, nim product. Refs: S. LC: nim_product_64
- [ ] P2 `count-graphs`: labeled connected graphs and DAGs. Refs: S
- [ ] P2 `perfect-matching-xor`: all possible perfect-matching xor values. Refs: S
- [ ] P2 `lagrange-multiplier`: numerical constrained optimization notes. Refs: S
- [ ] P2 `schreier-sims`: permutation group order and membership. Refs: S. LC: permutation_group_order
- [ ] P2 `todd-coxeter`: coset enumeration for a finitely presented monoid. Refs: B
- [ ] P2 `bounded-solutions-count`: solutions of Σxᵢ = n with upper bounds (inclusion–exclusion). Refs: S

## number-theory
- [x] P0 `extended-gcd`: ext-gcd, modular inverse for any modulus, linear congruences. Refs: K B S
- [x] P0 `crt`: general CRT for non-coprime moduli, overflow-safe. Refs: K B S
- [x] P0 `sieve`: linear sieve with smallest prime factor, φ, μ, and a generic multiplicative function; fast factorization. Refs: K D S
- [x] P0 `mod-mul-64`: 64-bit modular mul and pow. Refs: K B
- [x] P0 `miller-rabin`: deterministic for 64-bit. Refs: K S. LC: primality_test
- [x] P0 `pollard-rho`: 64-bit factorization, divisor enumeration. Refs: K B S. LC: factorize
- [x] P0 `floor-div`: correct floor/ceil division for negatives, and quotient-block enumeration of ⌊n/i⌋. Refs: D. LC: enumerate_quotients
- [x] P1 `lucas`: nCr mod a small prime; generalized nCr mod any m (exLucas). Refs: D S. LC: binomial_coefficient
- [x] P1 `segmented-sieve`: primes in [L, R]; fast sieve up to about 1e9. Refs: K S. LC: enumerate_primes
- [x] P1 `floor-sum`: Σ⌊(a·i+b)/m⌋; generalized (Σ i^k ⌊…⌋^l) variant. Refs: K B L S. LC: sum_of_floor_of_linear
- [x] P1 `min-of-mod-linear`: min of (a·i+b) mod m, and the smallest x with l ≤ a·x mod p ≤ r. Refs: S. LC: min_of_mod_of_linear
- [x] P1 `discrete-log`: BSGS, non-coprime cases included. Refs: K B S. LC: discrete_logarithm_mod
- [x] P1 `mod-sqrt`: Tonelli–Shanks / Cipolla. Refs: K B S. LC: sqrt_mod
- [x] P1 `primitive-root`. Refs: D B S. LC: primitive_root
- [x] P1 `discrete-root`: x^k ≡ a (mod p), all roots. Refs: D S. LC: kth_root_mod
- [x] P1 `multiplicative-order`. Refs: S
- [x] P1 `quotient-table`: values indexed by the quotients floor(n / i), shared by the prefix-sum sieves. Refs: +
- [x] P1 `prime-counting`: Lucy DP, generic over f(p); prime sums. Refs: D B S. LC: counting_primes
- [x] P1 `min25-sieve`: prefix sums of multiplicative functions. Refs: B S. LC: sum_of_multiplicative_function
- [x] P1 `du-sieve`: Dirichlet hyperbola / Du's sieve for φ and μ prefix sums. Refs: D. LC: sum_of_totient_function
- [x] P1 `dirichlet`: Dirichlet convolution, Möbius inversion helpers; products and inverses of prefix-sum tables. Refs: S. LC: dirichlet_convolution_and_prefix_sums, dirichlet_inverse_and_prefix_sums
- [x] P1 `linear-diophantine`: two variables, all and non-negative solutions, counting in a box. Refs: S
- [x] P1 `continued-fractions`: convergents, best rational approximation. Refs: K S
- [x] P1 `stern-brocot`: tree navigation; fraction binary search. Refs: K S. LC: stern_brocot_tree
- [x] P1 `fibonacci`: fast doubling; Pisano period. Refs: S
- [x] P1 `power-tower`: a^b^c^… mod m (generalized Euler). Refs: S. LC: tetration_mod
- [x] P1 `kth-root-integer`: ⌊n^(1/k)⌋ exactly. Refs: +. LC: kth_root_integer
- [ ] P2 `count-squarefree`. Refs: +. LC: counting_squarefrees
- [ ] P2 `powerful-number-sieve`. Refs: S
- [ ] P2 `divisor-sum-cbrt`: Σ d(i) in about O(n^(1/3)). Refs: S
- [ ] P2 `linear-diophantine-n`: n variables; three variables with non-negative solutions; two equations. Refs: S
- [ ] P2 `ap-intersection`: intersection of arithmetic progressions. Refs: S
- [ ] P2 `ap-sums`: modular / divided sums of arithmetic progressions and of their powers. Refs: S
- [ ] P2 `count-ax-mod-range`: count i with a·i mod p in a range; sqrt decomposition of a·i mod m. Refs: S
- [ ] P2 `binomial-sums`: Σ nCi for fixed large n, prefix queries of nCi, sums over a congruence class, Σ C(aᵢ, k). Refs: S
- [ ] P2 `sum-of-two-squares`, `pythagorean-triples`. Refs: S
- [ ] P2 `quadratic-residue-counts`: solutions of x² ≡ 1 (mod m), number of distinct k-th powers mod n. Refs: S
- [ ] P2 `divisor-records`: smallest number with exactly k divisors, highly composite numbers. Refs: S
- [ ] P2 `prime-basis`: pairwise-coprime basis of a set. Refs: S
- [ ] P2 `quadratic-field`: arithmetic in Z[√d] ("phi field"), prime number system notes. Refs: S

## poly: convolution and power series
- [x] P0 `ntt`: NTT convolution for NTT-friendly primes. Refs: K B L S. LC: convolution_mod
- [x] P0 `convolution-any-mod`: 3-prime NTT + CRT (and the 2^64 variant). Refs: K S. LC: convolution_mod_1000000007, convolution_mod_2_64
- [x] P1 `fft`: complex FFT for doubles and integers, cyclic convolution. Refs: K B L S
- [x] P1 `fps`: inv, log, exp, pow, sqrt, division/mod. Refs: D B L. LC: inv_of_formal_power_series, log_of_formal_power_series, exp_of_formal_power_series, pow_of_formal_power_series, sqrt_of_formal_power_series, division_of_polynomials
- [x] P1 `bostan-mori`: k-th coefficient of P/Q, linear recurrences. Refs: K D B S. LC: kth_term_of_linearly_recurrent_sequence, consecutive_terms_of_linear_recurrent_sequence
- [x] P1 `fwht`: xor, and, or transforms and convolution. Refs: K B L S. LC: bitwise_xor_convolution, bitwise_and_convolution
- [x] P1 `subset-convolution`: ranked zeta. Refs: D S. LC: subset_convolution
- [x] P1 `gcd-lcm-convolution`. Refs: B L. LC: gcd_convolution, lcm_convolution
- [x] P1 `min-plus-convolution`: convex+convex in O(n), convex+arbitrary by monotone minima (D&C, O(n log n)). Refs: B L S. LC: min_plus_convolution_convex_convex, min_plus_convolution_convex_arbitrary
- [x] P1 `multipoint-evaluation`: subproduct tree, evaluation, interpolation. Refs: K B. LC: multipoint_evaluation, polynomial_interpolation
- [x] P1 `taylor-shift`: P(x + c); shifting sampling points. Refs: B. LC: polynomial_taylor_shift, shift_of_sampling_points_of_polynomial
- [x] P1 `sum-of-powers`: Σ i^k for all k ≤ K (Faulhaber via FPS), Σ P(i) for a polynomial P, Σ r^i i^k. Refs: B S. LC: sum_of_exponential_times_polynomial, sum_of_exponential_times_polynomial_limit
- [ ] P2 `relaxed-convolution`: online NTT (CDQ D&C). Refs: S
- [ ] P2 `ntt-2d`, `fwht-base-k`: multidimensional NTT, ternary and base-k transforms. Refs: S
- [ ] P2 `p-recursive`: linear recurrences with polynomial coefficients (n! mod p in O(√p log p)). Refs: S. LC: factorial
- [ ] P2 `polynomial-factorization`, `polynomial-roots-mod`: Cantor–Zassenhaus root finding. Refs: S. LC: polynomial_root_finding
- [ ] P2 `fps-composition`: composition and compositional inverse. Refs: +. LC: composition_of_formal_power_series
- [ ] P2 `subset-sum-count`: counting subset sums via log/exp. Refs: +. LC: sharp_p_subset_sum
- [ ] P2 `elementary-symmetric`: Σ over k-subsets of products of indices (the "x²+1 trick"). Refs: S

## string
- [x] P0 `prefix-function`: KMP, matching, prefix automaton. Refs: K B L S
- [x] P0 `z-function`. Refs: K B L S. LC: zalgorithm
- [x] P0 `manacher`. Refs: K B L S. LC: enumerate_palindromes
- [x] P0 `rolling-hash`: mod 2^61−1 with a random base, substring hash, LCP by binary search. Refs: K B S
- [x] P0 `suffix-array`: SA + LCP (Kasai), LCP queries via sparse table. Refs: K B L S. LC: suffixarray, number_of_substrings, longest_common_substring
- [x] P1 `aho-corasick`: automaton with output links. Refs: K B S
- [x] P1 `suffix-automaton`: with occurrence counts and distinct substrings. Refs: D B L S
- [x] P1 `eertree`: palindromic tree. Refs: D S. LC: eertree
- [x] P1 `lyndon`: Duval factorization, minimal rotation. Refs: K. LC: lyndon_factorization
- [x] P1 `trie`. Refs: S
- [x] P1 `hash-segtree`: hashing under point updates, palindrome checks with reversal. Refs: S
- [x] P1 `wildcard-matching`: pattern matching with wildcards via FFT. Refs: S. LC: wildcard_pattern_matching
- [ ] P2 `hash-2d`. Refs: S
- [ ] P2 `bitset-matching`: substring search with bitsets. Refs: S
- [ ] P2 `bit-lcs`: O(nm/w) LCS. Refs: S
- [ ] P2 `cyclic-lcs`, `all-substring-lcs`. Refs: S
- [ ] P2 `de-bruijn`. Refs: S
- [ ] P2 `palindrome-factorization`: minimum palindromic factorization (series links). Refs: S
- [ ] P2 `palindromes-in-range`: distinct palindromes in a range. Refs: S
- [ ] P2 `persistent-eertree`, `deque-eertree`. Refs: S. LC: palindromes_in_deque
- [ ] P2 `isomorphic-suffix-array`: parameterized-match suffix array. Refs: S
- [ ] P2 `sam-range-distinct`: distinct substrings in a range of the string. Refs: S
- [ ] P2 `dynamic-aho-corasick`: insertions and deletions via log decomposition. Refs: S
- [ ] P2 `aho-corasick-occurrences`: all-pair occurrence relation. Refs: S
- [ ] P2 `suffix-tree`: Ukkonen. Refs: K
- [ ] P2 `substring-sa-range`: SA rank range of a substring, concatenation queries. Refs: B
- [ ] P2 `runs`: all maximal repetitions. Refs: +. LC: runenumerate

## geometry
- [x] P0 `point`: templated 2D point (exact and floating), cross, dot, orientation, polar (angle) sort. Refs: K B S. LC: sort_points_by_argument
- [x] P0 `convex-hull`: monotone chain. Refs: K B S. LC: static_convex_hull
- [x] P1 `lines-segments`: side-of, on-segment, distances, line and segment intersection, projection and reflection, linear transformation. Refs: K B S
- [x] P1 `polygon`: area, centroid, point in polygon, cut by a line. Refs: K B S
- [x] P1 `point-in-convex`: O(log n) inside test; line–hull intersection. Refs: K B
- [x] P1 `rotating-calipers`: diameter (farthest pair), width. Refs: K D B. LC: furthest_pair
- [x] P1 `closest-pair`. Refs: K B S. LC: closest_pair
- [x] P1 `half-plane-intersection`. Refs: D B S
- [x] P1 `circle`: circle–line and circle–circle intersection, tangents (from a point and common), circumcircle, lens area. Refs: K B S
- [x] P1 `min-enclosing-circle`: exact predicates for integer points. Refs: K B
- [x] P1 `minkowski-sum`. Refs: D
- [x] P1 `manhattan-mst`. Refs: K D B S. LC: manhattanmst
- [x] P1 `rectangle-union`: area of a union of rectangles. Refs: D S. LC: area_of_union_of_rectangles
- [x] P1 `angle`: exact angle type for sweeps. Refs: K B
- [ ] P2 `circle-polygon-intersection`. Refs: K B
- [ ] P2 `circle-union`: area of a union of circles. Refs: D
- [ ] P2 `polygon-union`. Refs: K B
- [ ] P2 `kd-tree`. Refs: K B S
- [ ] P2 `delaunay`: Delaunay triangulation (and the Voronoi dual); Euclidean MST. Refs: K B S. LC: euclidean_mst
- [ ] P2 `geometry-3d`: 3D point, 3D hull, polyhedron volume, spherical distance. Refs: K B S
- [ ] P2 `bulldozer`: rotating sweep over all point pairs. Refs: B
- [ ] P2 `max-triangle`: largest-area triangle among points. Refs: B S
- [ ] P2 `segment-intersections`: does any pair intersect (Shamos–Hoey). Refs: S
- [ ] P2 `dynamic-convex-hull`: insert-only hull. Refs: S
- [ ] P2 `dynamic-half-plane`. Refs: S
- [ ] P2 `convex-layers`: onion decomposition. Refs: S. LC: convex_layers
- [ ] P2 `point-location`: offline point location in a planar subdivision. Refs: S
- [ ] P2 `points-in-triangle`: count points in triangles. Refs: +. LC: count_points_in_triangle

## dp: techniques
- [x] P1 `lis`: O(n log n) with recovery. Refs: K. LC: longest_increasing_subsequence
- [x] P1 `divide-conquer-opt`: one layer, and min-cost partition into exactly t segments for all t ≤ k. Refs: K S
- [x] P1 `knuth-opt`. Refs: K S
- [x] P1 `sos-dp`: subset/superset zeta and Möbius transforms. Refs: S
- [x] P1 `slope-trick`: helper struct with lazy shifts. Refs: +
- [x] P1 `monotone-minima`: monotone minima and SMAWK. Refs: +
- [x] P1 `aliens-trick`: template plus a worked example in the header. Refs: +
- [x] P1 `knapsack`: bounded knapsack (monotone queue), subset sums (packed bitset after merging equal weights, O(cap√S/64)), 0/1 knapsack by value for a huge capacity. Refs: K S
- [x] P1 `lis-kd`: longest chain under k-dimensional dominance (bitsets, any k) and the O(n log n) 2D case. Refs: B
- [ ] P2 `larsch`: online 1D/1D concave DP. Refs: S
- [ ] P2 `digit-dp`: template. Refs: S
- [ ] P2 `convex-hull-dp`: DP over convex hulls (sorted-angle DP for polygons). Refs: S
- [ ] P2 `connected-component-dp`: notes plus an example. Refs: S
- [ ] P2 `divisor-dp`: DP over divisors. Refs: S
- [ ] P2 `hirschberg`: linear-memory LCS/alignment recovery. Refs: S
- [ ] P2 `dynamic-submask-count`: point updates and submask queries in sqrt time. Refs: S
- [ ] P2 `product-subsequences`: count subsequences with product ≥ K (√K states). Refs: S
- [ ] P2 `xor-equation`: count solutions of x₁⊕…⊕xₙ = k with bounds. Refs: S

## Deliberately not included
Reference files that are left out on purpose, so the coverage gap is a decision rather than an oversight:
- **Contest boilerplate** (kept in the editor): templates (B L), `FastInput` (K), `Int128` I/O (D), `random.hpp` (L), `.vimrc`/`.bashrc`/`hash.sh`/`stress.sh` scripts (K D), the "Space Remover" and "Stress Testing" helpers (S).
- **Micro-optimizations without an algorithm:** `BumpAllocator`, `BumpAllocatorSTL`, `SmallPtr`, `SIMD`, `Unrolling` (K). `FastMod` (K) is covered by `dynamic-modint`.
- **Textbook basics**, too simple or covered by the standard library: bubble, insertion, selection, merge and counting sort; two pointers; GCD/LCM; prefix xor; a harmonic-number example; plain divisor listing; binary exponentiation (covered by `modint`) (all S).
- **Superseded:** `EdmondsKarp` (K, superseded by `dinic`); `SolveLinear2` (K) merges into `gauss-double`; `IntDeterminant` (K) merges into `det-arbitrary-mod`; `DFSMatching` (K) is `kuhn`; `LazySegTreeBlock` (D) and `PersistentSegmentTree` variants merge into the generic trees; `graph-base`, `link-cut-tree-base` and `splay-tree-base` (L) are framework files, not components.
- **Single-problem solutions:** "LCM of Fibonacci Numbers", "Maximum Coprime Product", "Maximum of Sum of All Pair Distances of K nodes in a Tree", "Number of Solutions of A Equation MITM" (S). The general techniques they use are in the list above.
