
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int n, m, k;
const int INF = 1987654321;

int arr[4000001];
int tree[12000001]; // MIN값 저장하는 트리



void BuildTree(int node, int l, int r)
{
    if(l == r)
    {
        tree[node] = arr[l]; //해당 idx의 카드가 없다면 INF, 있다면 idx 값 그대로.
        return;
    }    

    int lc = node*2;
    int rc = lc+1;
    int mid = (l+r)/2;

    BuildTree(lc, l, mid);
    BuildTree(rc, mid+1, r);
    tree[node] = min(tree[lc], tree[rc]);
}


int getMin(int node, int l, int r, int targetL, int targetR)
{
    if(targetR < l || r < targetL)
    {
        return INF;
    }

    if(targetL <= l && r <= targetR)
    {
        return tree[node];
    }

    int lc = node*2;
    int rc = lc+1;
    int mid = (l+r)/2;

    return min(getMin(lc, l, mid, targetL, targetR), getMin(rc, mid+1, r, targetL, targetR));
}


void update(int node, int l, int r, int target)
{
    if(target < l || r < target)
    {
        return;
    }

    if(l == target && r == target)
    {
        tree[node] = INF;
        return;
    }

    int lc =  node*2;
    int rc = lc+1;
    int mid = (l+r)/2;

    update(lc, l, mid, target);
    update(rc, mid+1, r, target);
    tree[node] = min(tree[lc], tree[rc]);
}




int main()
{   
    iostream::sync_with_stdio(false); 
    cin.tie(NULL);
    //최소 idx트리를 만들어야 하므로 일단 inf 초기화
    for(int i=1; i<=4000000; ++i) arr[i] = INF;
    for(int i=1; i<=12000000; ++i) tree[i] = INF;

    cin >> n >> m >> k;
    
    //m개의 숫자가 있고 최대값은 n 
    for(int i=1; i<=m; ++i)
    {
        int idx {0};
        cin >> idx;

        arr[idx] = idx;     //arr[idx]에 idx로 카드가 존재함을 표시
    }

    BuildTree(1, 1, n); // 1~최대값(n) 범위의 min 트리 만들기


    for(int T=0; T<k; ++T)
    {
        int target {0}; //철수가 내는 카드. 입력으로 들어온 카드 중에 없을 수도 있고 이미 낸 카드일 수도 있음 
        cin >> target;

        //target보다 큰 카드가 있다면 그 카드들 중 가장 작은 카드 내고, 낸 카드를 삭제.
        int cand = getMin(1, 1, n, target+1, n);    //철수가 낸 카드 ~ 최대 값 중에서 가장 작은 값을 return 
        cout << cand << "\n";                       //idx가 곧 값

        update(1, 1, n, cand);
    }

    return 0;
}
