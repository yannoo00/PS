#include <iostream>

using namespace std;

int MAX = -9999;
int n;
int arr[100001];

int main(void)
{ 
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	
	
	cin >> n;	
	
	int t;
	
	for(int i= 0; i<n;i++)
	{
		cin >> t;
		
		arr[i] = t;
		
		if( t > MAX)
			MAX = t;		
	}
	
	//카데인 알고리즘
	int temp_max = arr[0];
	
	for(int i=1; i<n; i++)
	{	
		temp_max += arr[i];
		
		if(temp_max < arr[i])
			temp_max = arr[i];
		
		if(MAX < temp_max)
			MAX = temp_max;
	}
	//////////////////////////
	cout << MAX;
}
