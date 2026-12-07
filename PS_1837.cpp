#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

long long k;
long long arr[1000001];
string p;
vector<long long> prime;

int main()
{
	 cin >> p >> k; //p가 10^100 ...

	 // k보다 작은 소수를 곱해서 p를 만들 수 있는지.
	 // k <= 100만 이므로 100만 이하 소수를 모두 구해두고
	 // 10^100은 string으로 받아서 100만 이하 소수들로 나눠서 나머지가 0이면 답 찾은거
	 // 못찾았으면 GOOD

	 long long len = p.length();
	 long long prev;
	 long long cur;

	 //일단 소수 모음 구현
	 // i*i 에서 overflow 주의
	 for(long long i=2; i<k; i++)
	 {
	 if(!arr[i])
	 {
	 prime.push_back(i);
	 for(long long j=i*i; j<k; j+=i) //i*i부터 시작해서 여기 범위는 전부 전에 체크된 적 없는 아이들(if 검사 또 해줄 필요 없어)
	 {
	 arr[j] = 1;
	 }
	 }
	 }

	 /* 100만 이하의 모든 소수로 p 문자열에 대한 나머지 구하기. 0이 나오면 답 찾았다.
	 예) 123 % 13
	 1 % 13 = 1, prev = 1.
	 (1*10 + 2) % 13 = 12, prev = 12.
	 (12*10 + 3) % 13 = (120 %13 + 3 %13) %13 = 6, prev = 6
	 */
	 for(long long i=0; i<prime.size(); i++) //모든 소수에 대해서 검사
	 {
	 long long cand = prime[i];
	 long long prev = (p[0]-'0')%cand;
	 long long mod = 0;

	 //문자열 길이가 1일 때 오류 발생.
	 for(long long j=1; j<len; j++) //p의 길이만큼 반복(문자 하나씩 처리)
	 {
	 mod = ((prev*10 % cand) + (p[j]-'0')%cand)%cand;
	 prev = mod;
	 }

	 if(prev == 0)
	 {
	 cout <<"BAD "<< cand <<"\n";
	 exit(0);
	 }
	 }
	 cout << "GOOD\n";
}
