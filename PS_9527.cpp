#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>
#include <stack>
#include <iomanip>

using namespace std;

long long a, b;
long long cnt ;
int pow_max;

long long comb[55][55];

long long Calc(int n, long long already_one)
{
	 long long ret = 0;
	 for(long long i=0; i<=n; ++i)
	 {
	 ret += comb[n][i] * (i + already_one);
	 }
	 return ret;
}

int main(void)
{   
	 cin.tie(NULL);
	 ios::sync_with_stdio(false);

	 for(int i=0; i<=54; ++i)
	 {
	 comb[i][0] = 1;
	 comb[i][1] = i;
	 comb[i][i] = 1;
	 }
	 for(int i=2; i<=54; ++i)
	 {
	 for(int j=2; j<i; ++j)
	 {
	 comb[i][j] = comb[i-1][j] + comb[i-1][j-1];
//cout<<comb[i][j] <<" ";            
	 }
//cout<<endl;
	 }

	 cin >> a >> b;
	 a;

	 long long startA = 0;
	 long long one = 1;
	 while(true)
	 {
	 if((one<<startA) > a) break;
	 ++startA;
	 }
	 --startA;

	 long long startB = 0;
	 while(true)
	 {
	 if((one<<startB) > b) break;
	 ++startB;
	 }
	 --startB;
//cout<<"startB: " <<startB<<endl;

	 long long sumA = 0;
	 long long fixedA = 0;
	 for(long long i=startA; i>=0; --i)
	 {
	 if((one<<i) & a)
	 {
	 int n = i; //i칸을 1로 채우는 경우 계산해주기
	 sumA += Calc(n, fixedA++);
	 }
	 }
	 sumA += fixedA;
//cout<<fixed<<endl;    
//cout << sumA << endl;

	 // B까지의 1의 개수 찾기
	 long long sumB = 0;
	 long long fixedB = 0;
	 for(long long i=startB; i>=0; --i)
	 {
	 if((one<<i) & b)
	 {
	 int n = i;
	 sumB += Calc(n, fixedB++);
	 }
	 }
	 sumB += fixedB;
//cout << fixed <<endl;
//cout << sumB <<endl;

	 cout << sumB - sumA + fixedA;

	 return 0;
}
