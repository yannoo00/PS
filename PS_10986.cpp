#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m; 
long long int ans;
int remnantSum[1000001];
long long int remnantStore[1001];

int main(void)
{
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	
	cin >> n >> m;
	
	int tmp;
	
	for(int i=1; i<=n; i++)
	{
		cin >> tmp;
		
		remnantSum[i] = ((remnantSum[i-1]%m) + (tmp%m)) %m;
		remnantStore[remnantSum[i]]++;
		if(remnantSum[i]==0)
			ans++;
	}
	for(int i=0; i<=1000; i++)
	{
		if(remnantStore[i]>1)
		{
			// n(n-1)/2가지 경우 추가
			ans += ( remnantStore[i] * (remnantStore[i]-1) )/2;
		}
	}
	cout << ans;
}
