/*
You need to dynamically maintain a multiset M and support the following operations:

1. Insert a number x into M.
2. Delete a number x from M (if there are multiple equal numbers, delete only one).
3. Query how many numbers in M are less than x, and then add one to the result (i.e., the rank of x).
4. Query the number whose rank is x when M is sorted in ascending order.
5. Query the predecessor of x in M (the predecessor is defined as the maximum number that is less than x).
6. Query the successor of x in M (the successor is defined as the minimum number that is greater than x).
*/

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#define MP std::make_pair

using pii = std::pair<int, int>;

void solve() {
    int Q;
    std::cin >> Q;
    __gnu_pbds::tree<pii, __gnu_pbds::null_type, std::less<pii>, __gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update> ds;

    while (Q--) {
        int opt, x;
        std::cin >> opt >> x;
        int res;
        switch (opt) {
            case 1:
            ds.insert(MP(x, Q));
            break;
            case 2:
            ds.erase(ds.lower_bound(MP(x, -1)));
            break;
            case 3:
            res = ds.order_of_key(MP(x, -1)) + 1;
            std::cout << res << '\n';
            break;
            case 4:
            res = ds.find_by_order(x - 1) -> first;
            std::cout << res << '\n';
            break;
            case 5:
            res = std::prev(ds.lower_bound(MP(x, -1))) -> first;
            std::cout << res << '\n';
            break;
            case 6:
            res = ds.upper_bound(MP(x + 1, -1)) -> first;
            std::cout << res << '\n';
            break;
            default:
            std::cerr << "Error\n";
        }
    }
}