#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

string s;

int numbers[50];
int oper[50];
int sum;

int main(void)
{
	cin >> s;

	string tmp = "";
	
	int idx =  0;
	int numberIdx = 0;
	
	while(idx<s.length())
	{		
		if(s[idx]-'0' < 0)
		{	
			numbers[numberIdx++] = stoi(tmp);	
			tmp = "";
			
			if(s[idx]=='+')
				oper[numberIdx] = 1; //ex : 인덱스 3인 숫자의 부호는 oper의 인덱스 3에 들어있다.
			else
				oper[numberIdx] = -1;
		}	
		else
		{
			tmp += s[idx];
		}
		idx++;	
	}
	numbers[numberIdx] = stoi(tmp);
	
	
	sum += numbers[0];
	
	idx = 1;
	bool open = false;
	int temp = 0;
	while(numbers[idx]!=0)
	{
		if(open && oper[idx]==1)
		{
			temp += numbers[idx];
		}	
		else if(open && oper[idx]== -1)
		{
			sum -= temp;
			temp = numbers[idx];
		}	
		else if(!open && oper[idx]== -1)
		{
			open =true;
			temp = numbers[idx];
		}
		else if(!open && oper[idx] == 1)
		{
			sum+=numbers[idx];
		}
		
		idx++;
	}
	sum -= temp;
	
	cout << sum;
}
