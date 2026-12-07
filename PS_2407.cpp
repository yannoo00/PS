#include <iostream>
#include <string>

using namespace std;

string arr[101][101];

int main(void)
{
	
	int n, m;
	cin >> n >> m;
	
	
	for(int i=1;i<=100;i++)
	{
		arr[i][0] = "1";
		arr[i][1] = to_string(i);
		arr[i][i] = "1";
		
	}	
	
	for(int i=1; i<=100; i++)
	{
		for(int j=2; j<=i-1; j++)
		{
			int n1=0, n2=0, idx=0, p=0, s1=0, s2=0;

			s1 = arr[i-1][j].length();
			s2 = arr[i-1][j-1].length();
			
						
			while(s1 || s2 || p)
			{
				if(s1)
					n1 = arr[i-1][j][(s1--) - 1]-'0';
				if(s2)
					n2 = arr[i-1][j-1][(s2--) - 1]-'0';
				
				int k = (n1+n2+p) %10;

				arr[i][j].insert(0, to_string(k));

				if(n1+n2+p > 9)
					p = 1;
				else
					p = 0;
				
				n1 = 0; n2 = 0;
			}
			
		}
	}
	
	cout << arr[n][m];
	
}
