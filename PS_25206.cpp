#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

int main(void)
{
	string name;
	float point;
	string grade;
	
	float point_sum = 0;
	float grade_sum = 0;
	
	for(int i=0;i<20;i++)
	{
		cin >> name >> point >> grade;
		
		if(grade[0]-64 == 6) //F
			point_sum += point;
		else if(grade[0]-64 == 16) //P
			continue;
		
		else
		{
			point_sum += point;
			
			float temp;
			temp = (5 - (grade[0]-64));
			
			if(grade[1]-48 != 0)
				temp += 0.5;
			
			grade_sum += point * temp; 
		}
//cout <<"point : " <<point <<"\n";
		
//cout << grade_sum << "\n";
	}	
	
	float ans = grade_sum/point_sum;
	cout << ans;
}
