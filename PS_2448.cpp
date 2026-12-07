#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

int n, middle_c, copy_times;

char stars[3200][7000];

void drawing(int copy_depth)
{
	 int r = 3*copy_depth; //좌, 우 시작점의 행
	 int left_c = middle_c - (3*copy_depth);
	 int right_c = middle_c + (3*copy_depth);

	 //현재 그려진 삼각형까지(r - 1) 모두 그대로 left, right을 중심으로 옮기기
	 int prev_c_start = middle_c;
	 int prev_c_end = middle_c;
	 for(int i=0; i<r; i++)
	 {
	 int prev_r = i;
	 prev_c_start = middle_c - i;
	 prev_c_end = middle_c + i;

	 int idx= 0;
	 for(int j=prev_c_start; j<=prev_c_end; j++)
	 {
	 stars[r+i][left_c+idx] = stars[prev_r][j];
	 stars[r+i][right_c+idx] = stars[prev_r][j];
	 idx++;
	 }

	 left_c--;
	 right_c--;
	 }

	 if(copy_depth*2 == copy_times) return;
	 else drawing(copy_depth*2);
}

int main()
{  
	 cin >> n;
	 for(int i=0; i<3200; i++)
	 {
	 for(int j=0; j<7000; j++)
	 {
	 stars[i][j]=' ';
	 }
	 }

	 copy_times = n/3;
	 int max_col = (copy_times*5) + (copy_times-1);
	 middle_c = max_col/2;

	 stars[0][middle_c] = '*';
	 stars[1][middle_c-1] = '*'; stars[1][middle_c] = ' '; stars[1][middle_c+1] = '*';
	 stars[2][middle_c-2] = '*'; stars[2][middle_c-1] = '*'; stars[2][middle_c] = '*'; stars[2][middle_c+1] = '*'; stars[2][middle_c+2] = '*';

	 if(copy_times>1) drawing(1);
	 

	 for(int i=0; i<3*copy_times; i++)
	 {
	 for(int j=0; j<max_col; j++)
	 {
	 cout << stars[i][j];
	 }
	 cout <<"\n";
	 }
}
