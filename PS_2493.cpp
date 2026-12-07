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
typedef pair<int, int> pii;

int n;
int arr[500001];
int ans[500001];

vector<pii> sorted_arr;
set<int> towers;


int main(void)
{   
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for(int i=1; i<=n; ++i)
    {
        cin >> arr[i];
        sorted_arr.push_back({-arr[i], i});
    }
    // 타워 높이 내림차순 정렬
    sort(sorted_arr.begin(), sorted_arr.end());


    //가장 큰 타워는 정답이 0
    towers.insert(sorted_arr[0].second); // set에는 index만 넣는다
    ans[sorted_arr[0].second] = 0;

    // 큰 순서로 set에 insert
    for(int i=1; i<n; ++i)
    {
        int val = -sorted_arr[i].first;
        int idx = sorted_arr[i].second;

        //내 idx보다 더 큰 idx중 가장 작은 애를 찾으면, 그 앞 애가 내 신호를 수신함
        auto iter = towers.upper_bound(idx);

        // 근데 내 idx 보다 더 큰 애가 begin이면 나보다 작은 idx가 나보다 더 큰 탑 중에는 없다는 것. 고로 내 답은 0.
        if(iter == towers.begin())
        {
            ans[idx] = 0;
            towers.insert(idx);
            continue;
        }
        
        //나보다 크고 idx가 나보다 앞에 있는 애들 중 가장 뒤에 있는 애.
        ans[idx] = *(--iter);

        towers.insert(idx);
    }

    for(int i=1; i<=n; ++i) cout << ans[i] << " ";


    return 0;
}
