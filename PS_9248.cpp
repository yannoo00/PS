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

string s;

int suffixArray[500001];
int inverseSuffixArray[500001];

int LCP[500001];

vector<int> r(500001);
vector<int> nr(500001);

int main(void)
{   
	 cin.tie(nullptr);
	 ios::sync_with_stdio(false);

	 cin >> s;
	 int len = s.length();

	 for(int i=0; i<len; ++i)
	 {
	 suffixArray[i] = i;
	 r[i] = s[i]; //문자를 그대로 순위 값으로 활용
	 }
	 
	 //Get Suffix Array
	 for(int t=1; t<len; t<<=1) //t를 두 배씩 증가시키면서 확인
	 {
	 auto cmp = [&](int i, int j)
	 {
	 return r[i]<r[j] || (r[i]==r[j] && r[i+t]<r[j+t]);
	 };

	 sort(suffixArray, suffixArray+len, cmp);

	 nr[suffixArray[0]] = 1;
	 for(int i=1; i<len; ++i)
	 {
	 nr[suffixArray[i]] = nr[suffixArray[i-1]] + cmp(suffixArray[i-1], suffixArray[i]); //직전 접미사와 내가 다르면 같은 순위 아님. 따라서 순위+1
	 }
	 r = nr; //벡터 복사
	 }

////////////////////////////////////////////////////////////////////////////////////////
	 //Get LCP array
	 for(int i=0; i<len; ++i) inverseSuffixArray[suffixArray[i]] = i; //invereSuffixArray에는 idx i번째 접미사의 문자열 순서상 번호 저장

	 for(int k=0, i=0; i<len; ++i)
	 {
	 if(!inverseSuffixArray[i]) continue; //문자열 순서상 맨 처음 부분 문자열은 LCP가 존재하지 않으므로 건너뛰기 위함
	 
	 //접미사 배열 상에서 이웃한 두 접미사의 최장 공통 접두사 길이를 저장한다.
	 for(int j=suffixArray[inverseSuffixArray[i]-1]; s[i+k] == s[j+k]; ++k); //문자가 달라지는 지점까지 k를 증가시킨다
	 
	 LCP[inverseSuffixArray[i]] = (k? k-- : 0);
	 }

	 
	 for(int i=0; i<len; ++i)
	 {
	 cout << suffixArray[i]+1 << " ";
	 }
	 cout<<"\nx ";
	 for(int i=1; i<len; ++i)
	 {
	 cout << LCP[i] << " ";
	 }
	 cout << endl;

	 return 0;
}
