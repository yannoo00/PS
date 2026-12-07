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


int arr[100001];
int tree[300001];
priority_queue<pii> arr_pq;

int query_ans[100001];
priority_queue<pair<pii, pii>> query_pq;



int getSum(int node, int l, int r, int targetL, int targetR)
{
    if(targetR < l || r < targetL)
    {
        return 0;
    }

    if(targetL <= l && r <= targetR)
    {
        return tree[node];
    }

    int lc = node*2;
    int rc = lc+1;
    int mid = (l+r)/2;

    return getSum(lc, l, mid, targetL, targetR) + getSum(rc, mid+1, r, targetL, targetR);
}


/*
arr에서 내림차순으로 값 꺼내서, 그 요소의 origin index를 1로 만들기. 
*/
void update(int node, int l, int r, int target)
{
    if(target < l || r < target)
    {
        return;
    }

    if(target == l && target == r)
    {
        tree[node] = 1;
        return;
    }

    int lc = node*2;
    int rc = lc+1;
    int mid = (l+r)/2;
    
    update(lc, l, mid, target);
    update(rc, mid+1, r, target);
    tree[node] = tree[lc] + tree[rc];
    return;
}



int main()
{   
    iostream::sync_with_stdio(false); 
    cin.tie(NULL);
    
    int n, m;
    cin >> n;
    for(int i=1; i<=n; ++i)
    {
        cin >> arr[i];
        arr_pq.push({arr[i], i});
    }


    cin >> m;
    int s, e, k;
    for(int i=1; i<=m; ++i)
    {
        cin >> s >> e >> k;
        query_pq.push({{k, i}, {s, e}}); 
    }
    

    while(!query_pq.empty())
    {
        int target = query_pq.top().first.first;
        int q_idx = query_pq.top().first.second;
        int i = query_pq.top().second.first;
        int j = query_pq.top().second.second;
        query_pq.pop();


//cout <<"query - target:" << target << " idx:" << q_idx << " bound:" << i << "~" << j << endl;
        // k보다 큰 수만 push.
        // k보다 큰 수가 i~j 안에 있으면 count 될 것.
        // 그래서 k도 내림차순으로 큰 k부터 시작한다. 순서 상관 없이 k보다 큰 수를 다 push하려면..
        // arr에서 똑같은 수가 여러개면 여러개 tree에 기록 
        // k가 똑같은게 여럿이어도, 같은 수 여럿 중 가장 먼저 나오는 k보다 큰 값들은 다 push되어있고 while문 안돌아도 상관 x

        while(!arr_pq.empty() && arr_pq.top().first > target)    //중첩 반복이지만 프로그램 실행 시 최대 10만번 호출됨 (arr의 요소 개수 만큼)
        {
            int arr_top = arr_pq.top().first;
            int arr_idx = arr_pq.top().second;
            arr_pq.pop();
//cout << "top="<< arr_top <<", +1 at idx " << arr_idx << endl;            

            // 트리 arr_idx번째 리프 노드 값을 1로 만들기
            update(1, 1, n, arr_idx);
        }

// for(int i=1; i<=n*3; ++i)
// {
//     cout << tree[i] <<" ";
// }cout << endl;

        query_ans[q_idx] = getSum(1, 1, n, i, j);
    }
    

    for(int i=1; i<=m; ++i)
    {
        cout << query_ans[i] << "\n";
    }

    return 0;
}
