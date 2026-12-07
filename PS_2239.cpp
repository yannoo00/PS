#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

int arr[9][9];
vector<pair<int, int>> loca;

void Recursion(int idx)
{
	if(idx == loca.size())
	{
		for(int i=0; i<9; i++)
		{
			for(int j= 0; j<9; j++)
				cout <<  arr[i][j];		
			cout << "\n";
		}
		exit(0);
	}
		
	vector<int> v;
	int candidate[10] = { 0, };

	
	int r = loca[idx].first;
	int c = loca[idx].second;

	
	for(int k = 0; k <9; k++)
	{	
		if(arr[r][k]!=0 && k != c)
			candidate[arr[r][k]]=1;
		if(arr[k][c]!=0 && k != r)
			candidate[arr[k][c]]=1;
	
	}
	for(int l = (r/3)*3; l<(r/3)*3+3; l++)
	{
		for(int m = (c/3)*3; m<(c/3)*3+3; m++)
		{
			if(arr[l][m]!=0)
			{
				if(r==l && c==m)
					continue;
				candidate[arr[l][m]]=1;
		
			}
		}
	} //행, 열, 3x3에 있는 숫자들은 1로 표시해준다.

	for(int k=1; k<10; k++)
	{
		if(candidate[k] == 0)
			v.emplace_back(k); // k 는 후보 숫자(작은 숫자부터 먼저 push)
	}// 1로 표시되지 않은 숫자들은 후보로 포함한다.

	
	for(int k=0; k < v.size(); k++)
	{
		arr[r][c] = v[k]; //후보 숫자들을 하나씩 집어넣고 재귀함수를 호출한다.
		Recursion(idx+1);
		//////////////
		arr[r][c] = 0;
		//////////////
	}
}

int main(void)
{
	int input;
	
	for(int i=0; i<9; i++)
	{
		cin >> input;
		
		for(int j= 8; j>=0; j--)
		{
			arr[i][j] = input % 10;
			input /= 10;
		}
	}	
	for(int i=0; i<9; i++)
	{
		for(int j= 0; j<9; j++)
		{
			if(!arr[i][j])
			{
				loca.push_back({i, j});	//i, j 는 비어있는 칸의 좌표
			}
		}
	}
	
//cout<<"size : "<<loca.size()<<"\n";

	Recursion(0);	
	
}
