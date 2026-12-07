#include <iostream>
#include <queue>
#include <cmath>

using namespace std;

struct cmp
{
	bool operator()(int a, int b)
	{
		if(abs(a) == abs(b))
			return a > b;
		else
			return abs(a) > abs(b);
	}
};

priority_queue <int, vector<int>, cmp> pq;

int main(void)
{

	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int n = 0;
	int printCount = 0;
	int k;
	
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> k;
		
		if(!k)
		{
			if(pq.empty())
			{
				cout << 0 << endl;
				continue;
			}
			else
			{
				k = pq.top();
				cout << k << endl;
				pq.pop();
			}
		}
			
		else
			pq.push(k);
	}
}
