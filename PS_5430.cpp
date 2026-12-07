#include <iostream>
#include <algorithm>
#include <vector>
#include <deque>
#include <string>

using namespace std;

int n, k;
//string num;	

deque<int> D;

int main(void)
{

	ios::sync_with_stdio(false); cin.tie(NULL);
	
	int T; cin >> T;
	
	for(int i=0; i<T; i++)
	{
		D.clear(); int R = -1;
		
		string num;
		string p;
		string bracket;
		
		cin >> p;
		cin >> n;
		cin >> bracket;
		
		int idx = 1;
		while(idx < bracket.size()-1)
		{
			if(bracket[idx]==',')
			{
				k = stoi(num);
				D.push_back(k);
				
				num.clear();
			}
			else
			{
				num.push_back(bracket[idx]);
				
			}

			if(idx == bracket.size()-2)
			{
				k = stoi(num);
				D.push_back(k);
			}	

			idx++;
		}
		
		
//cout << "numbers:";
//for(int j =0; j<D.size(); j++)
//{
//	cout<<D[j]<<",";
//}
//cout <<"\n";
		
		bool error = 0;
		
		for(int l = 0; l < p.size(); l++)
		{
			if(p[l]=='R')
			{
				R *= -1;
			}	
			else
			{
				if(D.empty())
				{
					cout << "error\n";
					error = 1;
					break;
				}
				else
				{
					if(R==1)
					{
						D.pop_back();
					}
					else
					{
						D.pop_front();
					}
				}
			}
		}
		
		if(error)
			continue;
		
		cout <<"[";
		if(D.size()>0)
		{
			if(R==1)
			{
				cout <<D[D.size()-1];
				for(int j=D.size()-2; j>=0; j--)
				{
					cout <<"," << D[j];
				}
			}
			else
			{
				cout<<D[0];
				for(int j=1; j<D.size(); j++)
				{
					cout  <<"," << D[j];
				}
			}
		}
		cout <<"]\n";
		
		
		
	}//test case
}
