// 2. Empire Takeovers With Names (Medium)
// Builds on: graphs/dsu/CityAndFlood.cpp (DSU with union by size + path compression)

// Pattern to recall: union by size picks the root by size, so the empire's name must be stored at the root separately.
	
// Problem. N cities, city v starts as its own empire named v. Process Q events:

// 1 i j: the empire currently containing city i conquers the empire currently containing city j. The merged empire takes the name of i's empire. If both cities are already in the same empire, nothing happens.
// 2 x: print the name of the empire that city x currently belongs to.

// After all events, print the number of distinct empires.

// Input

// Line 1: N Q
// Next Q lines: one event each

// Output: one line per type-2 event, then one final line with the number of empires.

// Constraints

// 1 ≤ N, Q ≤ 2·10^5
// 1 ≤ i, j, x ≤ N
// Target near O((N+Q)·α(N)).

// Sample

// 5 6
// 1 1 2
// 1 3 1
// 2 2
// 1 4 5
// 1 5 2
// 2 1

// Output:

// 3
// 4
// 1

// (After 1 5 2: city 5's empire is named 4, so the merged empire {1..5} is named 4.)


include <bits/stdc++.h>
using namespace std;

class DisjointSet {
private:
    vector<int> size, parent, empireName;
    int components;

public:
    DisjointSet(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        empireName.resize(n + 1);
        components = n;

        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            empireName[i] = i;
        }
    }

    int findUpar(int node) {
        if (node == parent[node]) {
            return node;
        }
        return parent[node] = findUpar(parent[node]);
    }

    bool find(int u, int v) {
        return findUpar(u) == findUpar(v);
    }

    int getCount() {
        return components;
    }

    int getEmpire(int x) {
        return empireName[findUpar(x)];
    }

    void unionBySize(int u, int v) {
        int ult_u = findUpar(u);
        int ult_v = findUpar(v);
        if (ult_u == ult_v) return;

        int winningName = empireName[ult_u];
        components--;

        if (size[ult_u] < size[ult_v]) {
            parent[ult_u] = ult_v;
            size[ult_v] += size[ult_u];
            empireName[ult_v] = winningName;
        } else {
            parent[ult_v] = ult_u;
            size[ult_u] += size[ult_v];
            empireName[ult_u] = winningName;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // Instantiate DisjointSet(n) and process the q events here
    DisjointSet ds(n);
    
    for (int i = 0 ; i < q ; i++) {
        int Q;
        cin>>Q;
        
        if (Q==1) {
            int i , j;
            cin>>i>>j;
            ds.unionBySize(i,j);
        }
        
        if (Q==2) {
            int x;
            cin>>x;
            cout << ds.getEmpire(x)  << endl;
        }
    }
    
    cout << ds.getCount() << endl;

    return 0;
}
