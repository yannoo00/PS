#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, m;
vector<int> v;
int tmp, sum;

int main(void)
{
	cin >> n >> m;
	v.reserve(100001);
	
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		sum+=tmp;
		v.push_back(tmp);
	}
	
	int MIN = 1999999999;
	int lo = 1;
	int hi = sum;
	int mid, last_idx;
	int accumulate = 0;
	int starting = 0;
	int section = 1;
	
	while(lo <= hi)
	{
		section = 1;
		starting = 0;
		last_idx = 0;
		mid = (lo+hi)/2;
			
		while(section <= m)
		{
			accumulate = 0;

			for(int i=starting; i<n; i++)
			{	
				accumulate += v[i];
				if(accumulate > mid)
				{
					last_idx = i-1;
					break;
				}
				else
				{
					last_idx = i;		
				}
			}
			starting = last_idx+1;
			section++;
		}
		
		if(last_idx == n-1)
		{
			hi = mid-1;
			MIN = min(MIN, mid);
		}
		else
		{
			lo = mid+1;
		}
	}
	
	cout << MIN;
}
