#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> v;
vector<int> request;

int n, m, sum, tmp;

int main(void)
{
	cin >> n;
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		sum +=tmp;
		request.push_back(tmp);
		v.push_back(sum);
	}
	cin >> m;
	
	sort(request.begin(), request.end());
	
	if(sum <= m)
	{
		cout << request[n-1];
		return 0;
	}
	int lo=1;
	int hi=request[n-1];
	int mid;
	
	int cost_sum;
	int MAX = 0;
	int tmp_mx = 0;

	while(lo<=hi)
	{
		tmp_mx = 0;
		cost_sum = 0;
		mid = (lo+hi)/2;
		
		for(auto i : request)
		{
			if(mid > i)   // 중간 금액이 더 크다면
			{
				cost_sum +=	i;
				tmp_mx = max(tmp_mx, i);
			}
			else
			{
				cost_sum += mid;
				tmp_mx = max(tmp_mx, mid);
			}	
		}
		
		if(cost_sum == m)
		{
			cout << max(MAX, tmp_mx);
			return 0;
		}
		
		if(cost_sum > m)
			hi = mid-1;
		else
		{
			MAX = max(MAX, tmp_mx);
			lo = mid+1;
		}
	}
	cout << MAX;
}
