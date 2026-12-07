#include <iostream>
#include <set>

using namespace std;

set<int> box;
string s;
int k=0;

int main(void)
{
	ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	

	
	int n=0;
	cin >> n;
	
	//unordered_set<int> setting ={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20};
	
	for(int i= 0; i<n; i++)
	{
		cin >> s;
		char c = s[1];
			
		if(c=='d')
		{
			cin >> k;
			box.insert(k);
		}
		
		else if(c=='e')
		{
			cin >> k;
			box.erase(k);
		}
		
		else if(c=='h')
		{
			cin >> k;
			
			if(box.find(k)==box.end())
				cout<<0<<"\n";
			else
				cout<<1<<"\n";
		}
		
		else if(c=='o')
		{
			cin >> k;
			
			if(box.find(k)==box.end())
				box.insert(k);
			else
				box.erase(k);
		}
		
		else if(c=='l')
		{
			//for(int i=0;i<20;i++)
				//box.insert(i+1);
			box = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20};		
		}
		
		else if(c=='m')
		{
			box.clear();
		}
	}
}
