#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int l, c; //암호는 l개로 구성, 최소 한 개의 모음 포함 (a, e, i, o, u), 두 개의 자음으로 구성.

//암호는 오름차순 정렬
//사전순으로 가능한 암호 모두 출력 

char input;
bool alphabet[26];
vector<char> characters;

void Recursion(int idx, int cnt)
{
	 if(cnt == l)
	 {
	 vector<char> ans;
	 int vowel {0}, consonant{0};
	 for(int i=0; i<26; i++)
	 {
	 if(alphabet[i]) //체크된 알파벳을 푸시
	 {
	 char next_char = 'a'+i;
	 if(next_char=='a' || next_char=='e' || next_char=='i' ||next_char =='o' ||next_char=='u')
	 vowel++;
	 else
	 consonant++;
	 
	 ans.push_back(next_char);
	 }
	 }
	 if(vowel>=1 && consonant>=2) //최소 개수 조건 만족했다면
	 {
	 for(int i=0; i<l; i++)
	 {
	 cout << ans[i];
	 }
	 cout<<"\n";
	 }
	 return;
	 }

	 for(int i=idx+1; i<c; i++)
	 {
	 alphabet[characters[i]-'a'] = true;
	 Recursion(i, cnt+1);
	 alphabet[characters[i]-'a'] = false;
	 }
}

int main()
{  
	 ios::sync_with_stdio(false);
	 cin.tie(NULL);

	 cin >> l >> c;
	 for(int i=0; i<c; i++)
	 {
	 cin >> input;
	 characters.push_back(input);
	 }
	 sort(characters.begin(), characters.end());
	 
	 
	 for(int i=0; i<=c-l; i++)
	 {
	 alphabet[characters[i]-'a'] = true;
	 Recursion(i, 1);
	 alphabet[characters[i]-'a'] = false;
	 }
}
