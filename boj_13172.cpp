#include <iomanip>
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

long long a, b, m;
const long long P = 1000000007;
long long ans;

long long Multiply(long long target, long long upper)
{
	 if(upper == 1) return target;
	 
	 else
	 {
	 long long x = Multiply(target, upper/2);
	 if(upper%2 == 0)
	 {
	 return ((x%P) * (x%P)) %P ;
	 }
	 else
	 {
	 return (((x%P) * (x%P))%P * (target%P)) %P;
	 }
	 }
}

long long gcd(long long x, long long y)
{
	 long long r{0};
	 while(true)
	 {
	 r = x % y;
	 if(!r) break;
	 x = y;
	 y = r;
	 }
	 return y;
}

int main()
{
	 cin >> m;

	 for(int i=0; i<m; i++)
	 {
	 cin >> a >> b;       // 평균 기대값 = (a/b)
	 
	 long long g = gcd(a, b);
	 a /= g;
	 b /= g;
//cout << "a: " <<a<< " b: "<<b <<endl;
	 //a가 주사위 개수, b가 총합이다. 따라서 평균 기대값은 b/a다.
	 //문제의 안내를 따르면 기대값이 a/b 꼴일 때  (a × b^-1) mod 1,000,000,007를 출력하라고 했으므로(a, b 반대)
	 // (b % p) * ( a^(p-2) % p ) % p 구해서 답에 더하면 됨
	 ans =  (ans + ((b%P) * (Multiply(a, P-2) %P )) %P) %P;
	 }

	 cout << ans;
}
