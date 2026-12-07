#include <iostream>
#include <cmath>

using namespace std;

int main(void)
{
	int a, b, c;
	
	while(true)
	{
		
		cin >> a >> b >>c;
		
		int origin_a = a;
		int origin_b = b;
		int origin_c = c;
		
		if( ( a == -1 && b == -1) && (c == -1))
			return 0;

		if((a<=0 || b<=0) || (c<=0))
		{
			cout << "w("<< origin_a <<", "<< origin_b <<", "<< origin_c << ") = " << 1<<"\n";
			continue;
		}

		else if((a>20||b>20)||(c>20))
		{
			a=20, b=20, c=20;
		}

		int arr[21][21][21];

		arr[0][0][0] = 1;

		for(int i=0; i<21; i++) //하나라도 0이면 값은 1
		{
			for(int j=0; j<21; j++)
			{
				arr[0][i][j] = 1;
			}
		}

		for(int i=0; i<21; i++) //하나라도 0이면 값은 1
		{
			for(int j=0; j<21; j++)
			{
				arr[i][0][j] = 1;
			}
		}	

		for(int i=0; i<21; i++) //하나라도 0이면 값은 1
		{
			for(int j=0; j<21; j++)
			{
				arr[i][j][0] = 1;
			}
		}		

		for(int i=0; i<21; i++) //하나라도 0이면 값은 1
		{
			arr[0][0][i] = 1;
		}	
		for(int i=0; i<21; i++) //하나라도 0이면 값은 1
		{
			arr[i][0][0] = 1;
		}	
		for(int i=0; i<21; i++) //하나라도 0이면 값은 1
		{
			arr[0][i][0] = 1;
		}	

		for(int i=1; i<21; i++)
		{
			for(int j = 1; j<21; j++)
			{
				for(int k =1; k<21; k++)
				{
					if(i<j && j<k)
						arr[i][j][k] = arr[i][j][k-1] + arr[i][j-1][k-1] - arr[i][j-1][k];
					else
						arr[i][j][k] = arr[i-1][j][k] + arr[i-1][j-1][k] + arr[i-1][j][k-1] - arr[i-1][j-1][k-1];
				}
			}
		}

		cout << "w("<< origin_a <<", "<< origin_b <<", "<< origin_c << ") = " << arr[a][b][c]<<"\n";		
	}

}
