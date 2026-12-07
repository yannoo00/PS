#include <iostream>
#include <algorithm>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;

int n, k, s, root;
int visit[401];
int order[401][401];
vector<int> edges[401];


void DFS(int root, int node)
{
    visit[node] = true;

    int len = edges[node].size();
    for(int i=0; i<len; ++i)
    {
        int next = edges[node][i];
        if(visit[next]) continue;

        order[root][next] = 1;
        DFS(root, next);
    }
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for(int i=1; i<401; ++i) 
    {
        parent[i] = i;
    }

    cin >> n >> k;
    for(int i=0; i<k; ++i)
    {
        int v1, v2;
        cin >> v1 >> v2; 
        edges[v1].push_back(v2);
    }

    for(int i=1; i<=n; ++i)
    {
        memset(visit, 0, sizeof(visit));
        DFS(i, i);
    }


    cin >> s;
    for(int j=0; j<s; ++j)
    {
        int v1, v2;
        cin >> v1 >> v2;

        if(order[v1][v2]) cout << -1 << "\n";
        else if(order[v2][v1]) cout << 1 << "\n";
        else cout << 0 << "\n";
    }

    return 0;
}
