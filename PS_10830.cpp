#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int matrix[5][5];
int initial[5][5];
int ans[5][5];
int n;
long long int b;
int modular = 1000;

void Multiply()
{
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			for(int k=0; k<n; k++)
			{
				ans[i][k] = (ans[i][k] % modular + ((matrix[i][j] % modular) * (matrix[j][k] % modular)) % modular) % modular;
			}
		}
	}
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			matrix[i][j] = ans[i][j];
			ans[i][j] = 0;
		}
	}
}

void Oneply()
{
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			for(int k=0; k<n; k++)
			{
				ans[i][k] = ((ans[i][k] % modular) + ((matrix[i][j] % modular) * (initial[j][k] % modular)) % modular) % modular;
			}
		}
	}
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			matrix[i][j] = ans[i][j];
			ans[i][j]= 0;
		}
	}
}

void Divide(long long int factor)
{	
	if(factor == 2)
	{
		Multiply();
	}
	
	else if(factor % 2 == 1) 
	{
		Divide(factor-1);
		Oneply();
	}
		
	else
	{
		Divide(factor/2);
		Multiply();
	}
}

int main(void)
{
	cin >> n >> b;
	
	int tmp;
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			cin >> tmp;
			
			matrix[i][j] = tmp % 1000;
			initial[i][j] = matrix[i][j];
		}
	}

	if(b==1)
	{
		for(int i= 0; i<n; i++)
		{
			for(int j=0; j<n; j++)
			{
				cout << initial[i][j] << " ";
			}
			cout << "\n";
		}
		return 0;
	}	
	
	if(b%2==1)
	{
		Divide(b-1);	
		Oneply();
	}
	else
	{
		Divide(b);
	}
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
		{
			cout << matrix[i][j] <<" ";
		}
		cout << "\n";
	}
	
}
