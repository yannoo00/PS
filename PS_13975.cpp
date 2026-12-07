#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

priority_queue<long long, vector<long long>, greater<long long>> pq;

int file[1000001]; 
int n;

int main(void)
{
	int t;
	cin >> t;
	
	for(int test =0; test<t; test ++)
	{
		cin >> n;
		
		for(int i=0; i<n; i++)
		{
			cin >> file[i];
			pq.push(file[i]);
		}
		
		long long sum = 0;
		long long v1=0, v2=0;
		
		while(!pq.empty())
		{
			v1 = pq.top();	
			pq.pop();
			
			if(pq.empty())
			{
				//sum += v1;
				break;
			}

			v2 = pq.top();
			pq.pop();

			sum += (v1+v2);
			pq.push(v1+v2);
			
		}
		cout << sum << "\n";
	}
}
