#include <iostream>

using namespace std;

int r_cnt=0;
int dc_cnt=0;
int arr[40];

int fib(int n) 
{
	 if (n == 1 || n == 2)
	{
		r_cnt++;
		return 1;  
	}
	 
	 else
		return (fib(n - 1) + fib(n - 2));
}

int fibonacci(int n) 
{
	 arr[1] = 1;
	arr[2] = 1;
	 for(int i = 3; i <= n; i++)
	{
		arr[i] = arr[i-1] + arr[i-2];
		dc_cnt++;
	}
	 
	 return arr[n];
}

int main(void)
{
	int n;
	cin >> n;
	
	fib(n);
	fibonacci(n);
	
	cout << r_cnt<<" "<<dc_cnt;
}
