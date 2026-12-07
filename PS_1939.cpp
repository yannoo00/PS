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

int n, m;
priority_queue <pii, vector<pii>> pq;
vector<pii> edges[100001];
int max_weight[100001];


int main(void)
{   
    cin >> n >> m;

    int v1, v2, cost;
    for(int i=0; i<m; ++i)
    {
        cin >> v1 >> v2 >> cost; 
        edges[v1].push_back({cost, v2});
        edges[v2].push_back({cost, v1});
    }
    int s, e;
    cin >> s >> e;
    
    //최소 비용이 가장 큰 경로 찾기
    pq.push({1987654321, s});
    while(!pq.empty())
    {
        int cur = pq.top().second;
        int cost = pq.top().first;
        pq.pop();

        if(cost < max_weight[cur]) continue;

        int len = edges[cur].size();
        for(int i=0; i<len; ++i)
        {
            int next = edges[cur][i].second;
            int next_cost = min(edges[cur][i].first, cost);

            if(max_weight[next] < next_cost)
            {
                max_weight[next] = next_cost;
                pq.push({next_cost, next});
            }
        }
    }
    
    cout << max_weight[e];
    return 0;
}
