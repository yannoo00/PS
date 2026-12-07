#include <iostream>
#include <algorithm>

using namespace std;

int tree[100001];

int main(void)
{
	int n;
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> tree[i];
	}
	
	sort(tree,tree+n);
	
	int d1, d2, a, b, k;
	int key;
	
	d1 = tree[1]-tree[0]; d2 = tree[2]-tree[1];
	while(true)
	{
		k = d1%d2;
		if(k==0)
		{
			key = d2;
			break;
		}
		
		d1 = d2;
		d2 = k;
	}
	
	
	for(int i=3; i<n-1; i++)
	{
		d1 = key;
		d2 = tree[i+1]-tree[i];
		
		a=d1, b=d2;
		while(true)
		{
			k = a%b;
			
			if(k == 0)
			{
				key = b;
				break;
			}
			
			a = b;
			b = k;
		}
	}
	
	//key가 최대공약수
	int ans = 0;
	for(int i=0; i<n-1; i++)
	{
		ans += (tree[i+1]-tree[i])/key-1;
	}
	
	cout << ans;
}
