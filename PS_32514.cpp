#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>

using namespace std;
typedef pair<int, int> pii;
typedef pair<int, pii> pipii;

int n, m, s;
int dist[20001];
int parent[20001];
vector<pipii> edges;
vector<int> cycle;


int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> s;
    for(int i=0; i<n; ++i)
    {
        dist[i] = 1987654321;
        parent[i] = i;
    }

    /*
    음수 간선 있는지 판별 
    path 출력 
        나를 마지막으로 완화한 애를 들고있기.
        그러면 ... 역추적 하면 되는거 아닌가?
    */
    int a, b, c;
    for(int i=0; i<m; ++i)
    {
        cin >> a >> b >> c;
        edges.push_back({c, {a, b}});
    }

    dist[s] = 0;
    // 정점-1번 반복
    for(int i=0; i<n-1; ++i)
    {
        //모든 간선으로 완화 시도 
        for(auto &iter : edges)
        {
            int cost = iter.first;
            int v1 = iter.second.first;
            int v2 = iter.second.second;

            if(dist[v1] + cost < dist[v2])
            {
                dist[v2] = dist[v1] + cost;
                parent[v2] = v1;
            }
        }
    }

    // 추가 완화 시도
    int cand {0}; 
    bool isCycle = false;
    for(auto &iter : edges)
    {
        // v1 to v2 edge
        int cost = iter.first;
        int v1 = iter.second.first;
        int v2 = iter.second.second;

        if(dist[v1] + cost < dist[v2])
        {
            dist[v2] = dist[v1] + cost;
            parent[v2] = v1;
            isCycle = true;

            //완화된 v2를 잡아야 함
            cand = v2;
        }
    }


    if(isCycle)
    {
        for(int i=0; i<n; ++i) cand = parent[cand];

        cycle.push_back(cand);
        cand = parent[cand];
        while(cand != cycle[0])
        {
            cycle.push_back(cand);
            cand = parent[cand];
        }
        cycle.push_back(cycle[0]);

        cout << "CYCLE\n";

        int len = cycle.size();
        cout << len-1<<"\n";

        for(int i=len-1; i>=0; --i)
        {
            cout << cycle[i] << " ";
        }
    }
    else
    {
        cout << "PATH\n";
        for(int i=0; i<n; ++i)
        {
            cout << dist[i] << " ";
        }
    }

    return 0;
}
