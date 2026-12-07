#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n = 50000;
int idx;
vector<int> oneVec;
vector<int> twoVec;
int arr[50001];

int main()
{  
	 cin >> idx;

	 for(int i=1; i<=sqrt(50000); i++)
	 {
	 arr[i*i] = 1;
	 oneVec.push_back(i*i);
	 }

	 for(int i=0; i<oneVec.size(); i++)
	 {
	 //calc sum with oneVec(self)

	 for(int j=i; j<oneVec.size(); j++)
	 {
	 if(oneVec[i]+oneVec[j]<=50000 && !arr[oneVec[i]+oneVec[j]])
	 {
	 arr[oneVec[i] + oneVec[j]] = 2;
	 twoVec.push_back(oneVec[i]+oneVec[j]);
	 }
	 }
	 }

	 for(int i=0; i<oneVec.size(); i++)
	 {
	 for(int j=0; j<twoVec.size(); j++)
	 {
	 if(oneVec[i]+twoVec[j]<=50000&& !arr[oneVec[i]+twoVec[j]])
	 arr[oneVec[i]+twoVec[j]] = 3;
	 }
	 }

	 if(!arr[idx])
	 cout << 4;
	 else
	 cout<<arr[idx];
}
