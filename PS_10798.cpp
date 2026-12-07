#include <iostream>
#include <string>

using namespace std;

int main(void)
{
	char arr[5][15] = {0,};
	
	for(int i=0; i<5; i++)
	{
		for(int j= 0; j<16; j++)
		{
			char ch = cin.get();
			
			if(ch =='\n')
				break;
			else
				arr[i][j]=ch;
		}
	}
	
	cin.clear();
	for(int i=0; i<15; i++)
	{
		for(int j= 0; j<5; j++)
		{
			if(arr[j][i]!=0)
				cout << arr[j][i];
		}
	}
}
