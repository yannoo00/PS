#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

string s;
int n, l, r;
char target;

int alphabet[26][200001];

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL);
	
	cin >> s;
	cin >> n;
	
	for(int i=0; i<26; i++)
	{
		for(int j=0; j<s.length(); j++)
		{
			alphabet[i][j] = alphabet[i][j-1];
			if(s[j]-97 == i)
				alphabet[i][j]++;
		}
	}
	
	for(int i=0; i<n; i++)
	{
		cin >> target >> l >> r;
		if(l>0)
			cout << alphabet[target-97][r]-alphabet[target-97][l-1] <<"\n";
		else
			cout << alphabet[target-97][r] <<"\n";
	}
}
