#include <iostream>
using namespace std;
int n;
char vertex[20];
int G[20][20];
string color[20];
int d[20], f[20], parent[20];
int time_ = 0;
void DFS_VISIT(int u)
{
    color[u] = "GRAY";
    time_++;
    d[u] = time_;
    for(int v = 0; v < n; v++)
    {
        if(G[u][v] == 1)
        {
            if(color[v] == "WHITE")
            {
                cout << vertex[u] << " & " << vertex[v] << " : Tree edge\n";
                parent[v] = u;
                DFS_VISIT(v);
            }
            else if(color[v] == "GRAY")
            {
                cout << vertex[u] << " & " << vertex[v] << " : Back edge (B)\n";
            }
            else
            {
                if(d[u] < d[v])
                    cout << vertex[u] << " & " << vertex[v] << " : Forward edge (F)\n";
                else
                    cout << vertex[u] << " & " << vertex[v] << " : Cross edge (C)\n";
            }
        }
    }
    color[u] = "BLACK";
    time_++;
    f[u] = time_;
}
void DFS(int startIndex)
{
    for(int i = 0; i < n; i++)
    {
        color[i] = "WHITE";
        parent[i] = -1;
    }
    time_ = 0;
    if(color[startIndex] == "WHITE")
        DFS_VISIT(startIndex);
    for(int i = 0; i < n; i++)
    {
        if(color[i] == "WHITE")
            DFS_VISIT(i);
    }
}
int main()
{
    cout << "Hamim, Enter your desired number of vertices: ";
    cin >> n;
    cout << "Hamim, Enter your intend vertex names: ";
    for(int i = 0; i < n; i++)
        cin >> vertex[i];
    cout << "Hamim, This is the time to enter your desired adjacency matrix:\n";
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            cin >> G[i][j];
    char source;
    cout << "For the last time, Enter source vertex: ";
    cin >> source;
    int s = -1;
    for(int i = 0; i < n; i++)
    {
        if(vertex[i] == source)
        {
            s = i;
            break;
        }
    }
    if(s == -1)
    {
        cout << "Invalid source vertex.";
        return 0;
    }
    cout << "Edge classification:\n";
    DFS(s);
    cout << "DFS finish order: ";
    for(int t = 1; t <= 2*n; t++)
        for(int i = 0; i < n; i++)
            if(f[i] == t)
                cout << vertex[i] << " ";
    cout << "\n\n";
    cout << "Vertex\tColor\tDiscovery\tFinish\tParent\n";
    for(int i = 0; i < n; i++)
    {
        cout << vertex[i] << "\t";
        cout << color[i] << "\t";
        cout << d[i] << "\t\t";
        cout << f[i] << "\t";
        if(parent[i] == -1)
            cout << "NIL";
        else
            cout << vertex[parent[i]];
        cout << endl;
    }
    return 0;
}
