#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using namespace std;

int n, tmp;
vector<int> inorder;
vector<int> postorder;

void PrintPre(int in1, int in2, int post1, int post2) //[in1, in2)구간을 탐색.
{
	int num = in2 - in1; //현재 탐색 대상인 노드의 개수
	int root = postorder[post2-1]; //후위순회 결과의 마지막 노드 = 탐색 대상 구간의 루트 노드
	int inRootIdx;
	
	if(num == 1)
	{
		cout << postorder[post2-1]<<' ';
		return ;
	}
	
	for(int i=in1; i<in2; i++)
	{
		if(inorder[i] == root)
		{
			inRootIdx  = i;
			break;
		}
	}
	
	int leftSize = inRootIdx - in1;
	int rightSize = num - leftSize - 1;
	
	cout << root << ' ';
	if(leftSize > 0)
		PrintPre(in1, in1+leftSize, post1, post1+leftSize); // Left subtree
	if(rightSize > 0)
		PrintPre(in1+leftSize+1, in2, post1+leftSize, post2-1); // Right subtree
	return;
}

int main(void)
{
	cin >> n;
	
	for(int i=0; i<n; i++)
	{
		cin >> tmp;
		inorder.push_back(tmp);
	}
	for(int j=0; j<n; j++)
	{
		cin >> tmp;
		postorder.push_back(tmp);
	}
	
	PrintPre(0, n, 0, n);
}
