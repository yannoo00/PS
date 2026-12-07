#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
#include <cmath>
#include <math.h>
#include <algorithm>
#include <queue>

using namespace std;

int row, col;
int MAX = 0;

int arr[9][9];
string s;
bool checked = false;

int diff[9]={0,1,2,3,4,5,6,7,8};

bool SquareNum(int n)
{
	 for(int i=0; i<=int(sqrt(n)); i++)
	 {
	 if(i*i == n)
	 {
	 checked = true;
	 return true;
	 }
	 }
	 return false;
}

int main()
{   
	 cin >> row >> col;
	 
	 for(int i=0; i<row; i++)
	 {
	 cin >> s;
	 for(int j=0; j<col; j++)
	 {
	 int tmp;
	 tmp = s[j]-'0';
	 arr[i][j] = tmp;

	 if(SquareNum(tmp) && MAX < tmp)
	 MAX = tmp;
	 }
	 }

	 for(int i=0; i<row; i++)
	 {
	 for(int j=0; j<col; j++)
	 {
	 //++ 등차수열
	 string tmp = "";
	 tmp += (arr[i][j]+'0');
	 for(int k=0; k<9; k++)
	 {
	 for(int l=0; l<9; l++)
	 {
	 tmp = "";
	 tmp += (arr[i][j]+'0');
	 int nxt_r = i;
	 int nxt_c = j;

	 while(true)
	 {
	 nxt_r += diff[k];
	 nxt_c += diff[l];

	 if(k==0 && l==0) break;
	 if(nxt_r >= row || nxt_c >= col || nxt_r<0 || nxt_c<0) break;
	 
	 //문자를 붙여서 숫자 만든 후 완전제곱수 검사, true면 MAX와 비교
	 tmp += (arr[nxt_r][nxt_c]+'0');
	 int test =  stoi(tmp);
	 if(SquareNum(test))
	 {
	 if(MAX < test)
	 MAX = test;
	 }
	 }
	 }
	 }
	 
	 //-- 등차수열
	 for(int k=0; k<9; k++)
	 {
	 for(int l=0; l<9; l++)
	 {
	 tmp = "";
	 tmp += (arr[i][j]+'0');
	 int nxt_r = i;
	 int nxt_c = j;
	 while(true)
	 {
	 nxt_r -= diff[k];
	 nxt_c -= diff[l];

	 if(k==0 && l==0) break;
	 if(nxt_r >= row || nxt_c >= col || nxt_r<0 || nxt_c<0) break;
	 
	 //문자를 붙여서 숫자 만든 후 완전제곱수 검사, true면 MAX와 비교
	 tmp += (arr[nxt_r][nxt_c]+'0');
	 int test = stoi(tmp);
	 //cout<<"test: "<<test<<endl;
	 if(SquareNum(test))
	 {
	 if(MAX < test)
	 MAX = test;
	 }
	 //cout<<"result: "<<SquareNum(test)<<endl;
	 }
	 }
	 }

	 //+- 등차수열
	 for(int k=0; k<9; k++)
	 {
	 for(int l=0; l<9; l++)
	 {
	 tmp = "";
	 tmp += (arr[i][j]+'0');
	 int nxt_r = i;
	 int nxt_c = j;
	 while(true)
	 {
	 nxt_r += diff[k];
	 nxt_c -= diff[l];

	 if(k==0 && l==0) break;
	 if(nxt_r >= row || nxt_c >= col || nxt_r<0 || nxt_c<0) break;
	 
	 //문자를 붙여서 숫자 만든 후 완전제곱수 검사, true면 MAX와 비교
	 tmp += (arr[nxt_r][nxt_c]+'0');
	 int test = stoi(tmp);
	 //cout<<"test: "<<test<<endl;
	 if(SquareNum(test))
	 {
	 if(MAX < test)
	 MAX = test;
	 }
	 //cout<<"result: "<<SquareNum(test)<<endl;
	 }
	 }
	 }

	 //-+ 등차수열
	 for(int k=0; k<9; k++)
	 {
	 for(int l=0; l<9; l++)
	 {
	 tmp = "";
	 tmp += (arr[i][j]+'0');
	 int nxt_r = i;
	 int nxt_c = j;

	 while(true)
	 {
	 nxt_r -= diff[k];
	 nxt_c += diff[l];

	 if(k==0 && l==0) break;
	 if(nxt_r >= row || nxt_c >= col || nxt_r<0 || nxt_c<0) break;
	 
	 //문자를 붙여서 숫자 만든 후 완전제곱수 검사, true면 MAX와 비교
	 tmp += (arr[nxt_r][nxt_c]+'0');
	 int test = stoi(tmp);
	 //cout<<"test: "<<test<<endl;
	 if(SquareNum(test))
	 {
	 if(MAX < test)
	 MAX = test;
	 }
	 //cout<<"result: "<<SquareNum(test)<<endl;
	 }
	 }
	 }
	 }
	 }
	 if(checked)
	 cout << MAX;
	 else
	 cout << -1;
}
