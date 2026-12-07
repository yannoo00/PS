#include <iostream>
#include <string.h>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>

using namespace std;

const long long INF = 1000000007;

struct Matrix
{
	 long long m[8][8] =
	 {//  0  1  2  3  4  5  6  7
	 {0, 1, 1, 0, 0, 0, 0, 0 },
	 {1, 0, 1, 1, 0, 0, 0, 0 },
	 {1, 1, 0, 1, 1, 0, 0, 0 },
	 {0, 1, 1, 0, 1, 1, 0, 0 },
	 {0, 0, 1, 1, 0, 1, 1, 0 },
	 {0, 0, 0, 1, 1, 0, 0, 1 },
	 {0, 0, 0, 0, 1, 0, 0, 1 },
	 {0, 0, 0, 0, 0, 1, 1, 0 },
	 };

	 Matrix operator * (const Matrix & m1) // 자기 자신과 m1을 곱한 새로운 matrix 리턴
	 {
	 Matrix ret;

	 for(int i=0; i<8; ++i)
	 {
	 for(int j=0; j<8; ++j)
	 {
	 long long sum = 0;

	 for(int k=0; k<8; ++k)
	 {
	 sum = (sum + ((m[i][k] * m1.m[k][j]) %INF)) %INF;
	 }

	 ret.m[i][j] = sum;
	 }
	 }

	 return ret;
	 }

};

int main()
{  
	 ios::sync_with_stdio(false);
	 cin.tie(nullptr);

	 int n;

	 cin >> n;

	 // M^n 의 matrix[0][0] 구하기
	 Matrix result;
	 Matrix temp;

	 for(int i=0; i<8; ++i)
	 {
	 for(int j=0; j<8; ++j)
	 {
	 if(i ==j )
	 result.m[i][j] = 1;
	 else
	 result.m[i][j] = 0;
	 }
	 }
	 
	 while(n)
	 {
	 if(n & 1) //n이 홀수면
	 {
	 result = result * temp;
	 }

	 temp = temp*temp;

	 n >>= 1;
	 }

	 cout << result.m[0][0]; // 0출 0도착

	 return 0;
}
