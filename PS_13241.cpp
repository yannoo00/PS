#include <iostream>
#include <algorithm>

using namespace std;

int main(void)
{
	 long long int a, b;
	 cin >> a >> b;
	 
	 long long int x = max(a,b);
	 long long int y = min(a,b);
	 
	 long long int temp;
	 long long int k;
	 
	 while(true)
	 {
	 temp = x%y;
	 if(temp == 0)
	 {
	 k = y;
	 break;
	 }
	 else
	 {
	 x = y;
	 y = temp;
	 }
	 
	 //  cout <<"ok\n";
	 }
	 
	 long long int ans = a*b/k;
	 cout << ans;
	 
	 return 0;
}
