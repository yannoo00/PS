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

int n, m;
int arr[100001];
pii tree[400000]; //{value, index}


void BuildTree(int node, int l, int r)
{
    if(l == r) 
    {
        tree[node].first = arr[l];
        tree[node].second = l;
        return;
    }

    int mid = (l+r) / 2;
    BuildTree(node*2, l, mid);
    BuildTree(node*2+1, mid+1, r);
    tree[node] = min(tree[node*2], tree[node*2+1]);
}


void Update(int node, int l, int r, int idx, int val)
{
    if(r < idx || idx < l) 
        return;
    
    if(l == idx && idx == r)
    {
        tree[node] = {val, idx};
        return;
    }

    int mid = (l+r)/2;
    Update(node*2, l, mid, idx, val);
    Update(node*2+1, mid+1, r, idx, val);
    tree[node] = min(tree[node*2], tree[node*2+1]);
}



int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for(int i=1; i<=n; ++i) //10만
    {
        cin >> arr[i];
    }
    
    BuildTree(1, 1, n);

    cin >> m;
    int type, target, v;
    for(int i=0; i<m; ++i) //10만번
    {
        cin >> type;
        if(type == 1)
        {
            cin >> target >> v;
            Update(1, 1, n, target, v);        
        }
        else
        {
            cout << tree[1].second << "\n";
        }
    }

    return 0;
}
