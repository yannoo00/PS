#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

long long MAX;
int n, csize;
long long alphabet[26];
bool found[26];
bool used[10];
vector<int> cand;
vector<string> words;

void Recursion(int idx) //cand[idx]에 0~9 중 하나를 할당. 
{
	//모든 cand에 값을 할당했다면 합을 구하기
	if(idx == csize) 
	{
		long long ans = 0;
		for(int i=0; i<n; i++) // 모든 단어에 대해서 체크 (최대 10개 단어)
		{
			long long val = 0;
			long long k =1;
			int len = words[i].length();
			for(int j=len-1; j>=0; j--) //단어의 길이만큼(8). 맨 뒤의 단어부터 추가
			{
				val += alphabet[words[i][j]-'A'] * k; //숫자를 문자로 바꿔서 저장, temp는 숫자 문자열이 됨
				k *= 10;
			}
			ans += val; 
		}
		MAX = max(MAX, ans);
		return;
	}

	//cand[idx+1]에 used=false인 1~9를 하나씩 할당해본다.
	//현재 할당가능한 숫자 목록을 전역 vector에 유지하는게 낫지 않을까? -> 사용한 숫자를 pop하는 연산 어떻게 할건데. 
		//pop하는게 어렵다면 사용한 숫자를 push한다면?
	//여기서 10개 다 순회하지 않고, 사용가능한 것들에 대해서만 순회하려면 어떻게하지?
	//사용한 것들을 하나씩 빼면서 recursion 호출하면 되겠지.

	for(int i=9; i>=10-csize; i--) 
	{
//cnt++;
		if(used[i] == false)
		{
			used[i] = true;
			alphabet[cand[idx]] = i; //cand[idx](알파벳 번호)에게 i를 할당
			Recursion(idx+1);
			//alphabet[cand[idx]] = 0;
			used[i] = false;
		}	
	}
}

int main()
{
	cin >> n;

	string s;
	for(int i=0; i<n; i++)
	{
		cin >> s;
		words.push_back(s);
		for(int j=0; j<s.length(); j++)
		{
			found[s[j]-'A'] = true; //찾은 문자
		}
	}

	//한 알파벳에 한 숫자를 할당 가능
	//할당 가능한 숫자: 9개, 8개, 7개, 6개, ... 10! ~= 360만가지의 할당 경우의 수 (10개 줄세우기)
	//단어들 순회하며 계산하기는 80
	//그럼 80 * 360만 = 3억?
	// 실제로는 10, 9, 8, 7... 이 아니라 그냥 10번씩 매번 계산중 = 10^10,,,
	
	for(int i=0; i<26; i++)
	{
		if(found[i]) //입력으로 들어온 적 있는 문자라면 
		{
			cand.push_back(i); //값을 할당해줘야 하는 후보로 push
		}
	}

	csize = cand.size();

	Recursion(0);

	cout << MAX;

//cout<<"cnt:"<<cnt;
}
