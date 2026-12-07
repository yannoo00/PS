#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>
#include <set>

using namespace std;

int n, m;
int tree[400'000];
int lazy[400'000];



void LazyPropagation(int node, int l, int r)
{
    if(!lazy[node]) return;

    if(lazy[node]&1)
    {
        tree[node] = (r-l+1) - tree[node];
    }
    if(l != r)
    {
        lazy[node*2]    += lazy[node];
        lazy[node*2+1]  += lazy[node];
    }

    lazy[node] = 0;
}



void Update(int node, int l, int r, int targetL, int targetR)
{
    LazyPropagation(node, l, r);

    if(targetR < l || r < targetL)
    {
        return;
    }

    if(targetL <= l && r <= targetR)
    {
        tree[node] = (r-l+1) - tree[node];
        if(l!=r)
        {
            lazy[node*2] += 1;
            lazy[node*2+1] += 1;
        }
        
        return;
    }

    
    int mid = (l+r)/2;
    Update(node*2, l, mid, targetL, targetR);
    Update(node*2+1, mid+1, r, targetL, targetR);
    tree[node] = tree[node*2] + tree[node*2+1];
}



int GetSum(int node, int l, int r, int targetL, int targetR)
{
    LazyPropagation(node, l, r);

    if(r < targetL || targetR < l)
    {
        return 0;
    }
    if(targetL <= l && r <= targetR)
    {
        return tree[node];
    }

    int mid = (l+r)/2;
    return GetSum(node*2, l, mid, targetL, targetR) + GetSum(node*2+1, mid+1, r, targetL, targetR);
}




int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m; 

    int o, s, t;
    for(int i=0; i<m; ++i)
    {
        cin >> o >> s >> t;
        // 켜진 스위치 개수
        if(o)
        {
            cout << GetSum(1, 1, n, s, t) << "\n";

// cout<< endl;
// for(int i=1; i<=n*3; ++i)
// {
//     cout << tree[i] << " ";
// }cout<<endl;

        }
        // 스위치 반전
        else
        {
            Update(1, 1, n, s, t);
        }
    }


    return 0;
}
