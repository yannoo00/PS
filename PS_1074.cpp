#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

unsigned long long last;

int main(void)
{
	int N, r, c;
	cin >> N >> r >> c;
	
	int r_low = 0; //0행
	int r_high = pow(2,N)-1; //2^n-1 행
	int r_mid; //가운데 행
	
	int c_low = 0;
	int c_high = pow(2,N)-1;
	int c_mid;
	
	last = pow(2,N) * pow(2,N) -1; //2^n * 2^n -1(시작이 0)
	
	unsigned long long first = 0 ;
	unsigned long long temp;
	int n = N;
	int ans;
	
	while(n>=2)
	{
		temp = pow(2,n)*pow(2,n);
		n--; //2^n , 2^(n-1), ... 
		
		r_mid = (r_low + r_high)/2;
		c_mid = (c_low + c_high)/2;
	
		
		if(r > r_mid && c > c_mid ) 
		{
			first += (temp)/4*3;
			//last = still
			r_low = r_mid + 1;
			c_low = c_mid + 1;
		}
		
		else if(r > r_mid && c <= c_mid) 
		{  
			first += (temp)/4*2;
			last = first + pow(2,n) * pow(2,n)-1;  
			r_low = r_mid + 1;
			c_high = c_mid;
		}
		
		else if(r <= r_mid && c > c_mid)
		{
			first += (temp)/4*1;
			last = first + pow(2,n) * pow(2,n)-1;
			r_high = r_mid;
			c_low = c_mid+1;
		}
		
		else if(r <= r_mid && c <= c_mid)
		{
			//first = still
			last = first + pow(2,n) * pow(2,n)-1;
			r_high = r_mid;
			c_high = c_mid;
		}
//cout <<"first: " << first <<"\n";			
	}
			//[low][low] = first;
	if(r_low==r && c_low==c)
		ans = first;	
	else if(r_low==r && c_high==c)
		ans = first+1;
	else if(r_high == r && c_low==c)
		ans = first+2;
	else if(r_high==r && c_high==c)
		ans = first+3;
			
//cout<<r_low<<" "<<r_high<<" "<<c_low<<" "<<c_high<<"\n";
			
	cout << ans;
}
