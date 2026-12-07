#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include<cmath>
#include <queue>
#include <set>

using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int n;
ll arr[1001][1001];
vector<pair<ll, pii>> edges;

int parent[1001];


int GetParent(int node)
{
    if(parent[node] == node)
    {
        return node;
    }

    return parent[node] = GetParent(parent[node]);
}


int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for(int i=0; i<n; ++i)
    {
        for(int j=0; j<n; ++j)
        {
            cin >> arr[i][j];
            if(i!=j)
            {
                edges.push_back({ arr[i][j], {i, j}});
            }
        }
    }
    
    for(int i=1; i<=n; ++i) parent[i] = i;


    // minimum spanning Tree 
    /*
    container에 모든 간선 밀어넣고 cost 저렴한 순으로 뽑아 사용 

    이 때 이미 연결된 곳이면 pass
    */
    
    ll ans {0};
    sort(edges.begin(), edges.end());
    for(auto &iter : edges)
    {
        ll cost     = iter.first;
        int from    = iter.second.first;
        int to      = iter.second.second;

        int p1 = GetParent(from);
        int p2 = GetParent(to);
        if(p1 == p2) continue;

        parent[p2] = p1;
        ans += cost;
    }
    
    cout << ans; 

    return 0;
}
