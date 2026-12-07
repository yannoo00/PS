#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

vector<pair<int,int>> pair_vec;
vector<int> number_guide;

vector<int> row_vec;   //*** 재귀함수 안에서 선언했을 때는 시간초과 받음 *** vector<int> column_vec;
vector<int> box_vec; 

int arr[9][9]; //스도쿠 배열
//int 

void Recursion(int pair_idx, int depth)
{
	if(depth == pair_vec.size()) //같아지면 모든 칸을 채운 것 -> 가능한 후보로 모든 칸을 채울 수 밖에 없으므로 출력하면 끝
	{
		for(int i = 0; i< 9; i++)
		{
			for(int j =0; j<9; j++)
			{
				cout << arr[i][j]<<" ";
			}
			cout << "\n";
		}
		
		exit(0);
	}
	
	int row = pair_vec[pair_idx].first;
	int column = pair_vec[pair_idx].second;
		
	row_vec.clear();
	column_vec.clear();
	box_vec.clear();
	
	vector<int> final_vec(10);
	
	for(int i =0; i< 9; i++)
	{
		if(i==column)
			continue;
		
		if(arr[row][i]!=0) //존재하는 수를 후보에서 제외하기 위해 vector에 담아준다.
		{
			row_vec.emplace_back(arr[row][i]);
		}
	}
	
	sort(row_vec.begin(), row_vec.end());
	auto iter1 = set_difference(number_guide.begin(), number_guide.end(), row_vec.begin(),row_vec.end(), final_vec.begin());
	final_vec.erase(iter1, final_vec.end()); // row에서 후보 숫자들 저장
	
	for(int i =0; i< 9; i++)
	{
		if(i==row)
			continue;
		
		if(arr[i][column]!=0) //존재하는 수를 후보에서 제외하기 위해 vector에 담아준다.
		{
			column_vec.emplace_back(arr[i][column]);
		}
	}
	
	sort(column_vec.begin(), column_vec.end());
	auto iter2 = set_difference( final_vec.begin(), final_vec.end(), column_vec.begin(), column_vec.end(), final_vec.begin());
	final_vec.erase(iter2, final_vec.end()); 
	/// row, column의 후보들 저장완료
	
	int box_row = row/3;
	int box_column = column/3;
	
	for(int i=box_row*3; i<box_row*3+3; i++)
	{
		for(int j=box_column*3; j<box_column*3+3; j++)
		{
			if(i==row && j==column)
				continue;
			
			if(arr[i][j]!=0)
			{
				box_vec.emplace_back(arr[i][j]);
			}
		}		
	}
	
	sort(box_vec.begin(), box_vec.end());
	auto iter3= set_difference(final_vec.begin(), final_vec.end(), box_vec.begin(), box_vec.end(), final_vec.begin());
	final_vec.erase(iter3, final_vec.end());

	
	
	for(int i = 0; i < final_vec.size(); i++)
	{
		
		arr[row][column] = final_vec[i];
		
		Recursion(pair_idx+1, depth+1);
		
		arr[row][column] = 0;
		
	}
}

int main(void)
{	
	for(int i=1;i<10;i++)
		number_guide.emplace_back(i);
	
	for(int i = 0; i < 9; i++)
	{
		for(int j = 0; j< 9 ; j++)
		{
			cin >> arr[i][j];   
			if(arr[i][j] == 0)
				pair_vec.emplace_back(make_pair(i,j)); //0의 좌표를 저장
		}
	}
	
	
	Recursion(0,0);

}
