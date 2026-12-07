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

int n;
string s;
double alphabet[26]; // A, B, C, ...
stack<char> stk;
vector<double> v;

int getPriority(char oper)
{
	 if(oper == '-' || oper == '+') return 0;

	 return 1;
}

int main(void)
{   
	 cin >> n >> s;
	 int len = s.length();
	 int k{0};
	 for(int i=0; i<n; ++i)
	 {
	 cin >> alphabet[i];
	 }

	 for(int i=0; i<len; ++i)
	 {
	 //내가 연산자면
	 if(s[i]<'0')
	 {
	 double b = v.back();
	 v.pop_back();
	 double a = v.back();
	 v.pop_back();
	 
	 if(s[i]=='-')
	 {
	 v.push_back(a-b);
	 }
	 else if(s[i]=='+')
	 {
	 v.push_back(a+b);
	 }
	 else if(s[i]=='*')
	 {
	 v.push_back(a*b);
	 }
	 else if(s[i]=='/')
	 {
	 v.push_back(a/b);
	 }
	 }
	 //내가 숫자면
	 else
	 {
	 //   cout<<"pushed\n";
	 v.push_back(alphabet[s[i]-'A']);
	 }
	 }

	 cout<<fixed;
	 cout.precision(2);

	 cout << v[0];

	 return 0;
}
