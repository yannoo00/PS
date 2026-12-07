#include <iostream>

using namespace std;

int main(void)
{
	
	int n;
	int a1, a2;
	int c;
	
	cin >> a1 >> a0 >> c >> n;
	
	int ans = 1;
	
	if(c-a1<0)
		cout <<0;
	
	else if(a0 <= (c-a1)*n)
		cout <<1;
	else
		cout <<0;

}
