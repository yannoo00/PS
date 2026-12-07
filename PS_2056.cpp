#include <iostream>
#include <stdio.h>
#include <vector>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n, MAX;
int test[10001];
vector<int> edges[10001];

struct Job
{
    int cost {0};
    int indegree {0};
};
Job jobs[10001];
queue<pair<int, int>> q;


int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for(int i=1; i<=n; ++i)
    {   
        int _cost; 
        cin >> _cost;
        jobs[i].cost = _cost;

        int _indegree;
        cin >> _indegree;
        jobs[i].indegree = _indegree;

        if(!_indegree)
        {
            q.push({i, _cost});
        }

        for(int j=0; j<_indegree; ++j)
        {
            int prev;
            cin >> prev;
            edges[prev].push_back(i);
        }
    }

    while(!q.empty())
    {
        int cur = q.front().first;
        int consumed = q.front().second;
//cout << "job " << cur <<" consumed " << consumed << "\n";        
        q.pop();

        if(MAX < consumed) MAX = consumed;

        int len = edges[cur].size();
        for(int i=0; i<len; ++i)
        {
            int next = edges[cur][i];
            jobs[next].indegree--;
            test[next] = max(test[next], consumed);

            if(!jobs[next].indegree)
            {
                q.push({next, test[next] + jobs[next].cost});
            }
        }
    }

    cout << MAX;

    return 0;
}
