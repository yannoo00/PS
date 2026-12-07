#include <iostream>

using namespace std;

long long Pado[101];

int main(void)
{
	Pado[1] = 1;
	Pado[2] = 1;
	Pado[3] = 1;
	Pado[4] = 2;
	Pado[5] = 2;
	for(int i= 6; i<101; i++)
	{
		Pado[i] = Pado[i-5]+Pado[i-1];
	}
	
	int n=0;
	
	int k=0;
	cin >> k;
	
	for(int i=0; i<k; i++)
	{
		cin >> n;

		cout << Pado[n]<<"\n";		
	}
	
}
