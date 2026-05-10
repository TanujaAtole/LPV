
#include <omp.h>
#include <iostream>
#include <queue>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

class Node
{
public:
    int value;
    Node *left;
    Node *right;

    Node(int v)
    {
        value = v;
        left = NULL;
        right = NULL;
    }
};

Node *generateTree(vector<int> values)
{
    int length = values.size();

    if (length == 0)
        return NULL;

    vector<Node *> treeNodes(length);

    for (int i = 0; i < length; i++)
    {
        if (values[i] != -1)
            treeNodes[i] = new Node(values[i]);
        else
            treeNodes[i] = NULL;
    }

    int parent = 0;

    for (int child = 1; child < length;)
    {
        if (treeNodes[parent] != NULL)
        {
            treeNodes[parent]->left = treeNodes[child++];

            if (child < length)
                treeNodes[parent]->right = treeNodes[child++];
        }
        parent++;
    }

    return treeNodes[0];
}

void parallelBFS(Node *root)
{
    if (root == NULL)
        return;

    vector<Node *> currentLevel;
    currentLevel.push_back(root);

    cout << "Parallel BFS: ";

    while (!currentLevel.empty())
    {
        vector<Node *> nextLevel;

#pragma omp parallel for
        for (int i = 0; i < currentLevel.size(); i++)
        {
            Node *node = currentLevel[i];

#pragma omp critical
            {
                cout << node->value << " -> ";
            }

#pragma omp critical
            {
                if (node->left != NULL)
                    nextLevel.push_back(node->left);

                if (node->right != NULL)
                    nextLevel.push_back(node->right);
            }
        }

        currentLevel = nextLevel;
    }
}

int main()
{
    int n;

    cout << "Enter number of nodes: ";
    cin >> n;

    vector<int> values(n);

    cout << "Enter node values (-1 for NULL): ";

    for (int i = 0; i < n; i++)
        cin >> values[i];

    Node *root = generateTree(values);

    auto start = high_resolution_clock::now();

    parallelBFS(root);

    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);

    cout << "\nExecution time (BFS): "
         << duration.count()
         << " microseconds\n";

    return 0;
}
