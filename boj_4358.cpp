#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

/* 1만 종이면 1만개짜리 map을 만들어서 key를 나무 이름으로 하고 검사하기
*/

map<string, double> treeMap;
string s;

int main()
{
	double cnt = 0;
	while(true)
	{
		//if(cin.eof()) break;

		getline(cin, s);
		if(s.empty()) break;

		treeMap[s]++;
		
		cnt++;
	}

	cout << fixed;
	cout.precision(4);

	for(auto iter = treeMap.begin(); iter!=treeMap.end(); iter++)
	{
		cout<< iter->first <<" " <<iter->second/cnt*100 << "\n";
	}
}
