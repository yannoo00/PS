#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>

using namespace std;

int n;

string kanto[13];

int main(void)
{
	kanto[0]="-";
	for(int i=1; i<=12; i++)
	{
		string blank = "";
		for(int j=0; j<kanto[i-1].length(); j++)
			blank += " " ;
		
		kanto[i] = kanto[i-1] + blank + kanto[i-1];
		
	}
	
	while(true)
	{
		cin >> n;
		if(cin.eof()) break;
			
		cout << kanto[n] << endl;
	}
}
