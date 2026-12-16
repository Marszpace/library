/**
 * Title: Ordered Set (pb_ds order-statistics tree)
 * Description: std::set / std::map with two extra O(log n) operations:
 *   find_by_order(k) = iterator to the k-th smallest key (0-based; end() if k >= size),
 *   order_of_key(x)  = number of keys < x.
 *   For a multiset, store pairs {value, unique id} (less_equal comparators break erase/find).
 * Usage:
 *   OrderedSet<int> s;  s.insert(5);  s.erase(5);
 *   *s.find_by_order(k);  s.order_of_key(x);
 *   OrderedMap<int, long long> m;  m[3] = 7;  m.find_by_order(0)->second;
 *   OrderedSet<pair<int, int>> ms;  ms.insert({x, id++});      // multiset
 *   ms.order_of_key({x, INT_MIN});                            // #values < x
 *   ms.erase(ms.lower_bound({x, INT_MIN}));                    // one copy of x (if present)
 * Complexity: O(log n) per operation.
 * Notes: GCC only. Under -D_GLIBCXX_DEBUG pb_ds runs O(n) checks per operation.
 */
#pragma once
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

template <class K, class V, class Cmp = less<K>>
using OrderedMap = __gnu_pbds::tree<K, V, Cmp, __gnu_pbds::rb_tree_tag,
                                    __gnu_pbds::tree_order_statistics_node_update>;

template <class K, class Cmp = less<K>>
using OrderedSet = OrderedMap<K, __gnu_pbds::null_type, Cmp>;
