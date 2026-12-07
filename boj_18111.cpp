#include <iostream>
#include <algorithm>

using namespace std;

int n, m, b;
int arr[500][500];
int tmp;
int needs;
int sec;
int shortest=2100000000;
int ans_sec;
int ans_high;

int main(void)
{
	cin >> n >> m >> b;
	
	for(int i = 0; i< n; i++)
	{
		for(int j = 0; j<m; j++)
		{
			cin >> arr[i][j];		
		}
	}
	
	for(int i=0; i<=256; i++)
	{
		needs = 0;
		sec = 0;
		
		for(int j=0; j<n; j++)
		{
			for(int k=0; k<m; k++)
			{
				tmp = i - arr[j][k];
				
				if(tmp == 0)
					continue;
				
				else if(tmp > 0)
				{
					needs += tmp;
					sec += tmp*1;
				}
				else if(tmp < 0)
				{
					needs -= tmp*(-1);
					sec += tmp*(-2);
				}
			}
		}
		
		if(needs<=b && sec<=shortest)
		{
			shortest = sec;
			
			ans_sec = sec;
			ans_high = i;
		}
	}
	
	cout<<ans_sec<<" "<<ans_high;
	
}
