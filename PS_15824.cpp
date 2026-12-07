//boj 15824
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <map>

using namespace std;

int n;
long long ans;
long long MOD = 1000000007;

vector<int> arr;

int main()
{   
	 cin >> n;
	 for(int i=0; i<n; i++)
	 {
	 int tmp;
	 cin >> tmp;
	 arr.push_back(tmp);
	 }
	 
	 sort(arr.begin(), arr.end());

	 long long sum = 0;
	 long long times = 1;

	 for(int i=0; i<=(n-2); i++) //두 수 사이의 거리가 (0부터 n-2일 때까지).
	 {
	 //맨 앞과 맨 뒤의 차이를 더해줌
	 sum = (sum - arr[i] + MOD*3 )%MOD;  //+MOD는 음수가 발생하는 것을 방지하기 위함
	 sum = (sum + arr[n-1-i])%MOD;
	 ans = ( ans + (sum * times)%MOD )%MOD;
	 times = (times*2)%MOD;
	 }

	 cout << ans;
}
