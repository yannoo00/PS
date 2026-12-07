#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
char tree[26][3];

void InOrder(int node)
{
	if (tree[node][1] != '.')
		InOrder(tree[node][1]-'A');

	cout << tree[node][0];

	if (tree[node][2] != '.')
		InOrder(tree[node][2]-'A');
}

void PreOrder(int node)
{
	cout << tree[node][0];
	
	if(tree[node][1]!='.')
		PreOrder(tree[node][1] - 'A');
	if(tree[node][2]!='.')
		PreOrder(tree[node][2] - 'A');
}

void PostOrder(int node)
{
	if (tree[node][1] != '.')
		PostOrder(tree[node][1] - 'A');
	if (tree[node][2] != '.')
		PostOrder(tree[node][2] - 'A');
	cout << tree[node][0];
}

int main()
{
	cin >> n;

	char alphabet;
	char root;

	for (int i = 0; i < n; i++)
	{
		cin >> alphabet;
		tree[alphabet - 'A'][0] = alphabet;
		if (i == 0) root = alphabet;
		for (int j = 1; j < 3; j++)
		{
			cin >> tree[alphabet-'A'][j];
		}
	}

	PreOrder(root-'A');
	cout << "\n";
	InOrder(root - 'A');
	cout << "\n";
	PostOrder(root - 'A');

}
