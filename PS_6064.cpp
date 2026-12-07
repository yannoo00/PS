#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int M, N, x, y, k;

int gcd(int a, int b)
{
	 if( b == 0 ) return a;
	 else return gcd(b, a%b);
}

int main()
{  
	 cin >> k;
	 for(int test = 0; test < k; test++)
	 {
	 cin >> M >> N >> x >> y;

	 int result = -1;
	 {
	 int LCM = ((M) * (N)) / gcd((M), (N));

	 for(int i = x; i<= LCM; i+= M)
	 {
	 /////////////////
	 int ny = i % N;//
	 if(!ny) ny = N;//
	 ///////////////// 3 3  4 4  5 5  6 6  7 7 (10 12)

	 if(ny == y)
	 {
	 result = i;
	 break;
	 }
	 }
	 cout << result << '\n';
	 }
	 }
}
