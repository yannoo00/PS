#include <iostream>
#include <stdio.h>
#include <vector>
#include <string.h>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;
typedef pair<int, int> pii;

int n, cnt;

int indegree[200001];
vector<int> indegreeV[200001];

bool isActive[200001];

pii outdegreeV[200001];



/*
내가 삭제되면서 나를 기리키던 애들도 삭제하고(outdegree < 2 는 삭제),
내가 가리키던 애가 받는 선물이 2개 미만이라면 역시 삭제하고.
*/
void Delete(int v)
{
    cnt--;
    isActive[v] = false;

    //내가 가리키던 애들 처리. 선물 받는 개수가 2개 미만이면 삭제
    int a = outdegreeV[v].first;
    int b = outdegreeV[v].second;

    if(isActive[a])
    {
        indegree[a]--;
        if(indegree[a]<2)
        {
            Delete(a);
        }
    }
    if(isActive[b])
    {
        indegree[b]--;
        if(indegree[b]<2)
        {
            Delete(b);
        }
    }

    //나를 가리키는 애들 처리. 얘네는 선물 주는 애가 2명 미만일 것이므로 무조건 삭제해야함 
    int len = indegreeV[v].size();
    for(int i=0; i<len; ++i)
    {
        int other = indegreeV[v][i];
        if(isActive[other])
        {
            Delete(other);
        }
    }
}



int main()
{   
    iostream::sync_with_stdio(false); 
    cin.tie(NULL);

    cin >> n;
    cnt = n;
    memset(isActive, 1, sizeof(isActive));

    int a, b;
    for(int i=1; i<=n; ++i)
    {
        cin >> a >> b;

        outdegreeV[i].first = a;
        outdegreeV[i].second = b;

        indegree[a]++;
        indegree[b]++;
        indegreeV[a].push_back(i);
        indegreeV[b].push_back(i);
    }

    for(int i=1; i<=n; ++i)
    {
        if(isActive[i] && indegree[i]<2)
        {
            Delete(i);
        }
    }

    cout << cnt << "\n";
    if(cnt)
    {
        for(int i=1; i<=n; ++i)
        {
            if(isActive[i])
            {
                cout << i << " ";
            }
        }
    }

    return 0;
}
