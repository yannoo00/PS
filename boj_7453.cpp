#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int n;
long long arr[4000][4];

vector<long long> a;
vector<long long> b;
vector<long long> c;
vector<long long> d;

vector<long long> ab;
vector<long long> cd;

int main()
{
	cin >> n;
	for(int i=0; i<n; i++)
	{
		cin >> arr[i][0] >> arr[i][1] >> arr[i][2] >> arr[i][3];	
		a.push_back(arr[i][0]);
		b.push_back(arr[i][1]);
		c.push_back(arr[i][2]);
		d.push_back(arr[i][3]);
	}
	
	//두 배열끼리 더했을 때 가능한 모든 경우 저장
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			ab.push_back( a[i] + b[j] );
			cd.push_back( c[i] + d[j] );
		}
	}
	sort(ab.begin(), ab.end());
	sort(cd.begin(), cd.end());
	

	// n*n-1만큼 돌면서 다른 배열에서 짝 찾기 -> n이 1일 때 주의할 것 
	long long ans = 0;
	long long target = 0;
	for(int i=0; i < ab.size(); i++)
	{
		target = ab[i] * -1;
		
		//lowerbound - uppperbound. 만약 찾는 값이 없으면 (n+1)-(n+1)이니까 어차피 0
		if(binary_search(cd.begin(), cd.end(), target))
		{
			ans += upper_bound(cd.begin(), cd.end(), target) - lower_bound(cd.begin(), cd.end(), target);
		}
	}

	cout << ans;
}
