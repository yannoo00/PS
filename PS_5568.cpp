#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

int n, k, cSize;
int target=2;
map<string, int> cardMap;
map<string, int> resultMap;
vector<string> cards;
vector<int> cand;
/* chosen == target일 때까지 탐색
*/
void Recursion(int idx, int chosen)
{
	if(chosen == target)
	{
		string cur ="";
		for(int i=0; i<cand.size(); i++) //cand에는 문자열 벡터의 인덱스 번호
		{
//cout << "cand: "<< cand[i] <<" ";
			string t = cards[cand[i]]; //문자열 벡터에서 한 문자열 꺼냄
			for(int j=0; j<t.length(); j++) //해당 문자열을 cur에 더하기
			{
				cur += t[j];
			}
		}
//cout<<endl;
		resultMap[cur]++;
		return;
	}

	for(int i=0; i<cSize; i++)
	{
		string cur = cards[i];

		if(cardMap[cur] > 0)
		{
			cardMap[cur]--;
			cand.push_back(i);

			Recursion(idx+1, chosen+1);

			cardMap[cur]++;
			cand.pop_back();
		}

	}
}

int main()
{
	cin >> n >> k;

	for(int i=0; i<n; i++)
	{
		string tmp;
		cin >> tmp;

		cards.push_back(tmp);
		cardMap[tmp]++;
	}
	sort(cards.begin(), cards.end());
	cards.erase(unique(cards.begin(), cards.end()), cards.end());
	cSize = cards.size();

//cout<<endl;

	target = k;
	Recursion(-1, 0);

	int cnt =0;
	for(auto iter=resultMap.begin(); iter!=resultMap.end(); iter++)
	{
		cnt++;
	}
	cout << cnt;

}

/* 직접 만들어지는 경우를 구할 필요는 없고 경우의 수만 세면 됨
k=2~4
1, 2, 12, 1 

어떤 값이 몇 개 있는지 체크 ?

결과가 같더라도 조합하는 정수가 다르면 다른 것으로 인정 
=> "k가지 숫자 조합을 만드는 경우의 수" * "각 숫자 조합에서 나열하는 경우의 수"

중복이 있는 수열에서 수 뽑기
1 2 3 4 인덱스로 뽑기가 아니라 숫자로 뽑기.

nCk 로 

1 1 1 2 3 이 있을 떄 
 1,1,1,2,3 =>

*/
