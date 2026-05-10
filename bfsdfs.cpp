

#include<iostream>
#include<vector>
#include<queue>

using namespace std;

// BFS Function
void bfs(vector<vector<int>>& g, int start)
{
    vector<bool> visited(g.size(), false);
    queue<int> q;

    q.push(start);
    visited[start] = true;

    cout << "\nBFS Traversal: ";

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int i = 0; i < g[node].size(); i++)
        {
            int neigh = g[node][i];

            if (!visited[neigh])
            {
                visited[neigh] = true;
                q.push(neigh);
            }
        }
    }

    cout << endl;
}

// DFS Function
void dfs(vector<vector<int>>& g, int node, vector<bool>& visited)
{
    visited[node] = true;

    cout << node << " ";

    for (int i = 0; i < g[node].size(); i++)
    {
        int neigh = g[node][i];

        if (!visited[neigh])
        {
            dfs(g, neigh, visited);
        }
    }
}

int main()
{
    int n, e;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<int>> g(n);

    cout << "\nEnter edges (u v):\n";

    for (int i = 0; i < e; i++)
    {
        int u, v;

        cin >> u >> v;

        g[u].push_back(v);
        g[v].push_back(u);
    }

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    int choice;

    do
    {
        cout << "\n========== MENU ==========\n";
        cout << "1. BFS Traversal\n";
        cout << "2. DFS Traversal\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                bfs(g, start);
                break;

            case 2:
            {
                vector<bool> visited(n, false);

                cout << "\nDFS Traversal: ";
                dfs(g, start, visited);
                cout << endl;

                break;
            }

            case 3:
                cout << "\nExiting Program...\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 3);

    return 0;
}