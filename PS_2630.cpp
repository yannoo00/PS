#include <iostream>
#include <algorithm>

using namespace std;

int sum1;
int sum0;
int temp_sum;
bool check=false;
int bef;
int arr[129][129];

void Recursion(int r_s, int r_e, int c_s, int c_e)
{
	check = false;

	if(r_s>=r_e || c_s>=c_e)
	{
		r_s = r_e;
		c_s = c_e;
	}
	
//cout <<r_s<<" "<<r_e<<" "<<c_s<<" "<<c_e<<"\n";	
	int r_mid = (r_s + r_e)/2;
	int c_mid = (c_s + c_e)/2;
	
	bef = arr[r_s][c_s];
	temp_sum=0;
	
	for(int i=r_s; i<=r_e; i++)
	{
		for(int j=c_s; j<=c_e; j++)
		{	
			if(bef!=arr[i][j])
			{
				check = true;
				break;
			}
			bef= arr[i][j];
			
			temp_sum+=arr[i][j];
		}
		
		if(check)
			break;
	}
//cout<<"OK ";	
	if(check)
	{
		Recursion(r_s, r_mid, c_mid+1, c_e);
		Recursion(r_s, r_mid, c_s, c_mid);
		Recursion(r_mid+1, r_e, c_mid+1, c_e);
		Recursion(r_mid+1, r_e, c_s, c_mid);
	}
	else
	{
		if(!temp_sum)
			sum0++;
		else
			sum1++;
		
		return;
	}
}

int main(void)
{
	int n;
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		for(int j=0; j<n; j++)
			cin >> arr[i][j];
	}
	
	Recursion(0, n-1, 0, n-1);
	
	cout << sum0<<"\n"<< sum1;
}
