#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

int n;
int a, b;
int cnt;
bool a_check = true, b_check = true;

int arr[1000001];
bool check = true;

int main()
{   
	 cin.tie(NULL);
	 ios_base::sync_with_stdio(false);
   
	 int t;
	 cin >> t;
	
	for(int i=2; i <= sqrt(1000000); i++)
	{
		if(arr[i]==0)
		{
			for(int j = i ; j *i  <= 1000000; j++)
			{
				arr[j *i] = 1;
			}
		}
		
	}
		
	for(int i=0;i<t;i++)
	 {
	 cnt = 0;
	 cin >> n;
	 
	 if(n==2)
	 {
	 cout << 0<<"\n";
	 continue;
	 }
	 else if(n==4)
	 {
	 cout << 1 <<"\n";
	 continue;
	 }
	 
		for(int j = 3; j<=n/2; j+=2)
		{
			if(!arr[j] && !arr[n-j])
				cnt++;
		}		
	 cout << cnt <<"\n";
	 }
	 
   
	 
	 return 0;
}
