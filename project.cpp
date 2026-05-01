#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int N, E;

vector<pair<int,int>> adj[100];

int dist[100];
int prev_node[100];
bool visited[100];

void dijkstra(int source)
{
    for (int i = 0; i <= N; i++)
    {
        dist[i] = INT_MAX;
        prev_node[i] = -1;
        visited[i] = false;
    }

    dist[source] = 0;

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    pq.push(make_pair(0, source));

    while (!pq.empty())
    {
        int u = pq.top().second;
        pq.pop();

        if (visited[u])
            continue;

        visited[u] = true;

        for (int i = 0; i < adj[u].size(); i++)
        {
            int v = adj[u][i].first;
            int w = adj[u][i].second;

            if (dist[u] != INT_MAX && dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                prev_node[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
}

void printPath(int node)
{
    if (node == 0)
    {
        cout << 0;
        return;
    }

    if (prev_node[node] == -1)
    {
        return;
    }

    printPath(prev_node[node]);
    cout << " -> " << node;
}

int main()
{
    cout << "=== Delivery Route Planner ===" << endl;
    cout << "Using Dijkstra's Algorithm" << endl;
    cout << "==============================" << endl << endl;

    cout << "Enter number of customers (N) and roads (E): ";
    cin >> N >> E;

    cout << endl;
    cout << "Enter each road as: from_node  to_node  distance" << endl;

    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cout << "Road " << i + 1 << ": ";
        cin >> u >> v >> w;

        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    dijkstra(0);

    cout << endl;
    cout << "=== Delivery Results ===" << endl << endl;

    for (int i = 1; i <= N; i++)
    {
        if (dist[i] == INT_MAX)
        {
            cout << "Customer " << i << ": Not reachable" << endl;
        }
        else
        {
            cout << "Customer " << i << ": ";
            cout << "Minimum Distance = " << dist[i] << ", ";
            cout << "Path = ";
            printPath(i);
            cout << endl;
        }
    }

    cout << endl;
    return 0;
}

