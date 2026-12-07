#include <iostream>

using namespace std;

int arr[1001];

int n, k;
int cnt = 0;
int out = 0;
int idx;

int main(void)
{
	
	ios_base::sync_with_stdio(false); cin.tie(NULL);	
	
	int n, k;
	
	cin >> n >> k ;
	
	if(n==1 && k==1)
	{
		cout<< "<"<< 1 <<">";
		return 0;
	}
	
	cout << "<" << k <<", ";
	arr[k] = 1;
	
	idx = k;
	
	while(true)
	{
		idx++;
		
		if(idx > n)
			idx = 1;
		
		if(arr[idx]==0)
		{
			cnt++;
		
			if(cnt == k)
			{
				cnt = 0;
				cout << idx ;
				arr[idx] = 1;
				out++;
				
				if(out == n-1)
					break;
				
				cout<<", ";
			}
		}

	}
	cout << ">";
}
