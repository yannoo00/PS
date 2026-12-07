#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, c, tmp; 
int sum;
vector<int> v;

int main(void)
{
	v.reserve(200000);
	cin >> n >> c; 
	
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		v.push_back(tmp);
	}
	
	sort(v.begin(), v.end());
	
	int hi = v[n-1]-v[0];
	int lo = 1;
	int mid;
	int MAX = 1;
	int last = c-2;
	bool TF = true;
	vector<int>::iterator iter = v.begin();
	
	while(lo <= hi)
	{
		mid = (lo+hi)/2;
		TF = true;
		last = c-2;
		iter = v.begin();

		while( last > 0 )
		{
			iter = lower_bound( v.begin(), v.end(), v[iter-v.begin()] + mid );

			if(iter == v.end())
			{
				TF = false;
				break ;
			}
			else
			{
				last--;
				
			}
		}
		
		if(!TF || *(--v.end()) - *iter < mid )
		{
			hi = mid-1;
		}
		else
		{
			MAX = max(MAX, mid);
			lo = mid+1;
		}
	}
	
	cout << MAX ; 
}
