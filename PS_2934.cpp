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

int n;
int x = 100000;
int tree[300000];
int lazy[300000];



void UpdateLazy(int node, int l, int r)
{
    if(lazy[node])
    {
        tree[node] += lazy[node];

        if(l!=r)
        {
            lazy[node*2]+=lazy[node];
            lazy[node*2+1]+=lazy[node];
        }

        lazy[node] = 0;
    }
}


int getFlower(int node, int l, int r, int target)
{
    UpdateLazy(node, l, r);

    if(target < l || r < target)
    {
        return 0;
    }
    if(target == l && r == target)
    {
        int ret = tree[node];
        tree[node] = 0;
        return ret;
    }

    int mid = (l+r)/2;

    return getFlower(node*2, l, mid, target) + getFlower(node*2+1, mid+1, r, target);
}


void UpdateTree(int node, int l, int r, int targetL, int targetR)
{
    UpdateLazy(node, l, r);

    if(targetR < l || r < targetL)
        return;

    if(targetL <= l && r <= targetR)
    {
        if(l!=r)
        {
            lazy[node*2]++;
            lazy[node*2+1]++;
        }
        else 
        {
            tree[node]++;
        }

        return;
    }

    int mid = (l+r)/2;
    UpdateTree(node*2, l, mid, targetL, targetR);
    UpdateTree(node*2+1, mid+1, r, targetL, targetR);
}



int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    int l, r;
    for(int i=0; i<n; ++i)
    {
        cin >> l >> r;
        /*
            l+1 ~ r-1에 +1을 수행한다.
            그리고 l과 r의 값만큼 꽃의 개수를 추가한다.
        */
        int ans = 0;
        ans += getFlower(1, 1, x, l);
        //cout << "left: "<<ans << endl;
        ans += getFlower(1, 1, x, r);
        //cout << "left + right "<<ans << endl;

        if(r-l > 1)
        {
            UpdateTree(1, 1, x, l+1, r-1);
        }

        cout << ans << "\n";
    }

    return 0;
}
