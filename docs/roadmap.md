# Roadmap

Target: everything a CF/AtCoder red-rated contestant reaches for, implemented readably and tested.
Priorities: **P0** core, done first; **P1** strong, regularly needed at high rating; **P2** specialist.
`LC:` names Library Checker problem ids to test against (all checked against the pinned problem repo).

Tick an item (`[x]`) only when it meets the definition of done in [conventions.md](conventions.md#7-when-a-component-is-done).
The `legacy/` folder holds the old snippets. Delete each one when its replacement lands.

## misc
- [ ] P0 `fast-io`: fast reader/writer for ints, strings and `__int128` (LC: many_aplusb, many_aplusb_128bit)
- [ ] P0 `binary-search`: integer and real "first true" search, documented for both monotonic directions (legacy/binary-search.h)
- [ ] P0 `coordinate-compression`: compress, rank lookup, and recovery of the original values (legacy/coordinate-compression.h)
- [ ] P0 `custom-hash`: splitmix64 hash for `unordered_map` / `gp_hash_table` (anti-hack)
- [ ] P1 `random`: seeded `mt19937_64` helpers (shuffle, range, random permutation)
- [ ] P1 `bit-tricks`: iterating subsets and supersets, next combination (Gosper), popcount/ctz notes
- [ ] P1 `bigint`: add, sub, mul (via convolution), compare, print (LC: addition_of_big_integers, multiplication_of_big_integers)
- [ ] P2 `interval-set`: set of disjoint intervals with merge (ODT / Chtholly)

## ds: data structures
- [ ] P0 `prefix-sums`: 1D and 2D prefix sums (LC: static_range_sum) (legacy/prefix-sums-1d.h)
- [ ] P0 `difference-array`: 1D and 2D range add, then rebuild (legacy/difference-array-1d.h)
- [ ] P0 `dsu`: union-find with sizes (LC: unionfind)
- [ ] P0 `dsu-rollback`: union by size, undo (for offline dynamic connectivity) (LC: persistent_unionfind)
- [ ] P0 `weighted-dsu`: potentials / differences between elements (LC: unionfind_with_potential)
- [ ] P0 `fenwick-tree`: point add, prefix and range sum, lower_bound by prefix sum (LC: point_add_range_sum)
- [ ] P0 `fenwick-range`: range add + range sum (two BITs)
- [ ] P0 `fenwick-2d`: 2D point add and rectangle sum (offline-compressed variant too) (LC: point_add_rectangle_sum)
- [ ] P0 `segtree`: generic monoid segment tree with max_right/min_left (LC: point_set_range_composite)
- [ ] P0 `lazy-segtree`: generic lazy propagation with max_right/min_left (LC: range_affine_range_sum)
- [ ] P0 `sparse-table`: idempotent static RMQ, O(1) query (LC: staticrmq)
- [ ] P1 `disjoint-sparse-table`: static associative range query in O(1)
- [ ] P1 `segtree-beats`: chmin/chmax/add with range sum (LC: range_chmin_chmax_add_range_sum)
- [ ] P1 `persistent-segtree`: versions, k-th smallest in a range (LC: range_kth_smallest)
- [ ] P1 `dynamic-segtree`: sparse indices up to 1e18, lazily created nodes
- [ ] P1 `li-chao-tree`: line and segment add, min query (LC: line_add_get_min, segment_add_get_min)
- [ ] P1 `line-container`: monotone-free CHT, the KACTL-style "LineContainer"
- [ ] P1 `implicit-treap`: split/merge, reverse, range ops (LC: dynamic_sequence_range_affine_range_sum)
- [ ] P1 `wavelet-matrix`: k-th smallest, rank and frequency on ranges (LC: range_kth_smallest, static_range_frequency)
- [ ] P1 `mo`: Mo's algorithm, plus the Hilbert order variant (LC: static_range_inversions_query)
- [ ] P1 `mo-with-updates`: Mo with time dimension
- [ ] P1 `ordered-set`: pb_ds tree with order statistics (LC: predecessor_problem)
- [ ] P1 `binary-trie`: xor min/max, counts (LC: set_xor_min)
- [ ] P1 `monotone-queue`: sliding window min/max, and a queue of a monoid (two stacks) (LC: queue_operate_all_composite)
- [ ] P1 `sqrt-decomposition`: block template with lazy tags
- [ ] P2 `link-cut-tree`: dynamic forest path queries (LC: dynamic_tree_vertex_add_path_sum)
- [ ] P2 `kd-tree`, `merge-sort-tree`, `rectangle-union-area`, and others as needed

## graph
- [ ] P0 `dijkstra`: with path recovery (LC: shortest_path)
- [ ] P0 `bfs-01`: 0-1 BFS
- [ ] P0 `bellman-ford`, `floyd-warshall`: negative cycle detection
- [ ] P0 `topological-sort`: Kahn, with cycle detection (LC: cycle_detection)
- [ ] P0 `scc`: Tarjan, components in topological order, condensation DAG (LC: scc)
- [ ] P0 `two-sat` (LC: two_sat)
- [ ] P0 `bridges-articulation`: bridges, cut vertices, 2-edge-connected components (LC: two_edge_connected_components)
- [ ] P0 `biconnected-components`: BCC and block-cut tree (LC: biconnected_components)
- [ ] P0 `dinic`: max flow, min cut recovery
- [ ] P0 `min-cost-flow`: SSP with potentials (LC: min_cost_b_flow for the general version)
- [ ] P0 `hopcroft-karp`: bipartite matching, minimum vertex cover (LC: bipartitematching)
- [ ] P0 `mst`: Kruskal (and Prim for dense graphs) (LC: minimum_spanning_tree)
- [ ] P1 `euler-path`: directed and undirected (LC: eulerian_trail_directed, eulerian_trail_undirected)
- [ ] P1 `directed-mst`: Chu–Liu/Edmonds (Tarjan's O(m log n)) (LC: directedmst)
- [ ] P1 `dominator-tree` (LC: dominatortree)
- [ ] P1 `hungarian`: assignment problem (LC: assignment)
- [ ] P1 `general-matching`: Edmonds blossom (LC: general_matching)
- [ ] P1 `flow-lower-bounds`: feasible flow and max/min flow with lower bounds
- [ ] P1 `global-min-cut`: Stoer–Wagner
- [ ] P1 `push-relabel`: for dense or very large flow networks
- [ ] P1 `undirected-cycle`: cycle detection with recovery (LC: cycle_detection_undirected)
- [ ] P2 `gomory-hu`, `chromatic-number` (LC: chromatic_number), `max-clique` (LC: maximum_independent_set), `k-shortest-walks` (LC: k_shortest_walk), `count-triangles` (LC: enumerate_triangles)

## tree
- [ ] P0 `lca`: binary lifting, plus k-th ancestor and jump (LC: lca, jump_on_tree)
- [ ] P0 `lca-rmq`: Euler tour + sparse table, O(1) query
- [ ] P0 `hld`: path and subtree queries with a segtree (LC: vertex_add_path_sum, vertex_set_path_composite, vertex_add_subtree_sum)
- [ ] P0 `centroid-decomposition` (LC: frequency_table_of_tree_distance)
- [ ] P0 `rerooting`: generic all-roots DP (LC: tree_path_composite_sum)
- [ ] P0 `tree-diameter` (LC: tree_diameter)
- [ ] P1 `euler-tour`: in/out times, subtree as a range
- [ ] P1 `virtual-tree`: auxiliary tree
- [ ] P1 `dsu-on-tree`: small-to-large
- [ ] P1 `tree-hash`: rooted isomorphism (LC: rooted_tree_isomorphism_classification)
- [ ] P1 `cartesian-tree` (LC: cartesian_tree)
- [ ] P2 `top-tree-style` techniques, `static-top-tree`

## math
- [x] P0 `modint`: compile-time modulus
- [ ] P0 `dynamic-modint`: runtime modulus (Barrett)
- [ ] P0 `combinatorics`: factorials, inverse factorials, nCr, nPr, Catalan (LC: binomial_coefficient_prime_mod)
- [ ] P0 `matrix`: struct with mul and pow; mod and plain variants (LC: matrix_product, pow_of_matrix) (legacy/matrix.h)
- [ ] P1 `gaussian-elimination`: mod p (solve, rank, inverse, determinant) and double (LC: system_of_linear_equations, matrix_det, inverse_matrix, matrix_rank)
- [ ] P1 `xor-basis`: linear basis over GF(2), max xor, k-th xor
- [ ] P1 `berlekamp-massey` (LC: find_linear_recurrence)
- [ ] P1 `lagrange-interpolation`: values at 0..n−1, evaluate at x; general points
- [ ] P1 `fraction`: exact rational with normalization
- [ ] P2 `simplex`: LP (double)

## number-theory
- [ ] P0 `extended-gcd`: ext-gcd, modular inverse for any modulus (legacy/euclid.h)
- [ ] P0 `crt`: general CRT with non-coprime moduli, overflow-safe
- [ ] P0 `sieve`: linear sieve with smallest prime factor, phi, mu; fast factorization (LC: enumerate_primes)
- [ ] P0 `miller-rabin`: deterministic for 64-bit (LC: primality_test)
- [ ] P0 `pollard-rho`: 64-bit factorization (LC: factorize)
- [ ] P0 `lucas`: nCr mod a small prime; generalized nCr mod any m (LC: binomial_coefficient)
- [ ] P1 `floor-sum`: sum of floor((a*i+b)/m) (LC: sum_of_floor_of_linear)
- [ ] P1 `discrete-log`: BSGS, works for non-coprime cases too (LC: discrete_logarithm_mod)
- [ ] P1 `mod-sqrt`: Tonelli–Shanks / Cipolla (LC: sqrt_mod)
- [ ] P1 `primitive-root` (LC: primitive_root)
- [ ] P1 `prime-counting`: Lucy DP (LC: counting_primes)
- [ ] P1 `multiplicative-functions`: divisor enumeration, Dirichlet tricks, sum of totient (LC: sum_of_totient_function)
- [ ] P2 `stern-brocot`: best rational approximation (LC: stern_brocot_tree)

## poly: convolution and power series
- [ ] P0 `ntt`: NTT convolution for NTT-friendly primes (LC: convolution_mod)
- [ ] P0 `convolution-any-mod`: 3-prime NTT + CRT (LC: convolution_mod_1000000007)
- [ ] P1 `fft`: complex FFT for doubles and small integers
- [ ] P1 `fps`: inv, log, exp, pow, sqrt (LC: inv_of_formal_power_series, log_of_formal_power_series, exp_of_formal_power_series, pow_of_formal_power_series, sqrt_of_formal_power_series)
- [ ] P1 `bostan-mori`: k-th term of a linear recurrence (LC: kth_term_of_linearly_recurrent_sequence)
- [ ] P1 `fwht`: xor, and, or convolution (LC: bitwise_xor_convolution, bitwise_and_convolution)
- [ ] P1 `subset-convolution` (LC: subset_convolution)
- [ ] P1 `gcd-lcm-convolution` (LC: gcd_convolution, lcm_convolution)
- [ ] P2 `multipoint-evaluation` (LC: multipoint_evaluation), `taylor-shift` (LC: polynomial_taylor_shift), `poly-division` (LC: division_of_polynomials)

## string
- [ ] P0 `prefix-function`: KMP, matching, automaton
- [ ] P0 `z-function` (LC: zalgorithm)
- [ ] P0 `manacher` (LC: enumerate_palindromes)
- [ ] P0 `rolling-hash`: mod 2^61−1 with random base, substring hash, LCP by binary search
- [ ] P0 `suffix-array`: SA + LCP (kasai) (LC: suffixarray, number_of_substrings)
- [ ] P1 `aho-corasick`
- [ ] P1 `suffix-automaton`
- [ ] P1 `eertree`: palindromic tree
- [ ] P1 `lyndon`: Lyndon factorization (Duval), minimal rotation (LC: lyndon_factorization)
- [ ] P1 `trie`
- [ ] P2 `runs` (LC: runenumerate), `suffix-tree`

## geometry
- [ ] P0 `point`: templated 2D point/vector (int and double), cross, dot, orientation, polar sort (LC: sort_points_by_argument)
- [ ] P0 `convex-hull`: monotone chain (LC: static_convex_hull)
- [ ] P1 `segment`: segment/line intersection, distances, projections
- [ ] P1 `polygon`: area, point in polygon, point in convex polygon in O(log n)
- [ ] P1 `rotating-calipers`: diameter, width (LC: furthest_pair)
- [ ] P1 `closest-pair` (LC: closest_pair)
- [ ] P1 `half-plane-intersection`
- [ ] P1 `circle`: intersections, tangents, enclosing circle
- [ ] P2 `minkowski-sum`, `convex-hull-3d`, `delaunay`

## dp: techniques
- [ ] P1 `lis`: O(n log n), with recovery (LC: longest_increasing_subsequence)
- [ ] P1 `divide-conquer-opt`: 1D/1D with monotone opt
- [ ] P1 `knuth-opt`
- [ ] P1 `sos-dp`: subset/superset sums (zeta/Möbius)
- [ ] P1 `slope-trick`: helper struct with lazy shifts
- [ ] P1 `monotone-minima`, `smawk` (LC: min_plus_convolution_convex_arbitrary)
- [ ] P1 `aliens-trick`: documented template, plus a worked example in the header
- [ ] P2 `digit-dp` template, `broken-profile` notes
