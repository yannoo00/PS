#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int a, b, c, d;

int gcd(int i, int j)
{
	 int r = i % j;
	 if(r == 0)
	 {
	 return j;
	 }
	 else
	 {
	 return gcd(j, r);
	 }
}

int main()
{
	 cin >> a >> b >> c >> d;

	 int r1 = gcd(a, b);
	 int r2 = gcd(c, d);

	 a /= r1;
	 b /= r1;

	 c /= r2;
	 d /= r2;

	 int ans_a = a*d + c*b;
	 int ans_b = b*d;
	 int ans_r = gcd(ans_a, ans_b);

	 cout <<  ans_a/ans_r <<" "<< ans_b/ans_r;
}
