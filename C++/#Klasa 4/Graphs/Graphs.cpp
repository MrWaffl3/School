#include <iostream>
#include <vector>
#include <stack>

using namespace std;

void DFS(int node, const vector<vector<int>> &graph, vector<bool> &visited, int &iter)
{
    iter++;

    visited[node] = true;

    cout << node << " ";

    for (int neighbor : graph[node])
    {
        if (!visited[neighbor])
        {
            DFS(neighbor, graph, visited, iter);
        }
    }
}

void DFSIterative(int start, const vector<vector<int>> &graph, int &iter)
{
    vector<bool> visited(graph.size(), false);
    stack<int> st;

    st.push(start);

    while (!st.empty())
    {
        int node = st.top();
        st.pop();

        if (visited[node])
            continue;

        visited[node] = true;

        iter++;

        cout << node << " ";

        for (int i = graph[node].size() - 1; i >= 0; i--)
        {
            int neighbor = graph[node][i];

            if (!visited[neighbor])
            {
                st.push(neighbor);
            }
        }
    }
}

int main()
{
    vector<vector<int>> graph = {
        {1, 2, 5}, // 0
        {0, 2, 3}, // 1
        {0, 1, 4}, // 2
        {1, 5, 6}, // 3
        {2, 7},    // 4
        {0, 3, 8}, // 5
        {3, 7, 9}, // 6
        {4, 6, 8}, // 7
        {5, 7, 9}, // 8
        {6, 8}     // 9
    };

    cout << "Recursive DFS: ";
    vector<bool> visited(graph.size(), false);
    int iter = 0;
    DFS(0, graph, visited, iter);
    cout << "\nIterations: " << iter << "\n\n";

    cout << "Iterative DFS: ";
    int iter2 = 0;
    DFSIterative(0, graph, iter2);
    cout << "\nIterations: " << iter2 << endl;
}