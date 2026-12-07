#include <iostream>
#include <string.h>
#include <vector>
#include <queue>

using namespace std;

int n, k, ans, MAX, teachable;
bool alphabet[26];
bool pushed[26];

vector<string> words; //단어 50개, 길이 18.
vector<char> cand;

void Recursion(int idx, int picked)
{
	 if(picked == teachable)
	 {
	 ans = 0;
	 for(int i=0; i<words.size(); i++)
	 {
	 bool isReadable = true;
	 for(int j=4; j<words[i].length()-4; j++)
	 {
	 if(!alphabet[words[i][j]-'a'])
	 {
	 isReadable = false;
	 break;
	 }
	 }
	 if(isReadable)
	 {
	 ans++;
	 }
	 }
	 if(MAX < ans) MAX = ans;
	 }

	 for(int i=idx+1; i<cand.size(); i++)
	 {
	 alphabet[cand[i]-'a'] = true;
	 Recursion(i, picked+1);
	 alphabet[cand[i]-'a'] = false;
	 }
}

int main()
{  
	 cin >> n >> k;
	 

	 alphabet['a'-'a'] = true;
	 alphabet['n'-'a'] = true;
	 alphabet['t'-'a'] = true;
	 alphabet['i'-'a'] = true;
	 alphabet['c'-'a'] = true;
	 teachable = k-5;

	 //모든 언어는 anta, tica가 포함됨.
	 //a, n, t, i, c 5가지는 알아야지 하나의 단어라도 읽을 수 있다.
	 //앞 4자리, 뒤4자리는 빼고 단어 읽어도 됨.

	 for(int i=0; i<n; i++)
	 {
	 string s;
	 cin >> s;
	 words.push_back(s);
	 for(int i=4; i<s.length()-4; i++)
	 {
	 if(!alphabet[s[i]-'a'] && !pushed[s[i]-'a']) //안타티카에 해당하지 않고 이미 후보로 선정되지 않은 글자
	 {
	 cand.push_back(s[i]);
	 pushed[s[i]-'a'] = true;
	 }
	 }
	 }

	 if(k<5) //안타티카도 못읽으면 아무것도 못읽어
	 {
	 cout << 0;
	 return 0;
	 }
	 if(teachable > cand.size()) //배워야하는 글자보다 가르칠 수 있는 글자가 많다면
	 {
	 cout << n;
	 return 0;
	 }
	 //cand에서 하나씩 true 하면서 읽을 수 있는 단어 개수 세기
	 Recursion(-1, 0);

	 cout<<MAX;
}
