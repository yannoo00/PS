#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <deque>

using namespace std;

priority_queue<int, vector<int>, greater<>> pq;

int main(void)
{       
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int sum = 0;
    for(int i=0; i<n; ++i)
    {
        int tmp;
        cin >> tmp;
        sum += tmp;

        pq.push(tmp);
    }

    int ans = 0;
    while(!pq.empty())
    {
        int first = pq.top();
        pq.pop();

        if(pq.empty()) break;

        int second = pq.top();
        pq.pop();

        ans += (first + second);
        pq.push(first + second);
    }


    cout << ans;

    return 0;
}
