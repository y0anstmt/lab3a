#include <iostream>
#include <fstream>
#include <vector>
#include <climits>
using namespace std;

#define INF INT_MAX

int main(int argc, char* argv[]) {

    if (argc < 3) {
        cout << "Usage: program <input.txt> <output.txt>\n";
        return 1;
    }
    ifstream fin(argv[1]);
    ofstream fout(argv[2]);
    int n, m, start;
    fin >> n >> m >> start;
    vector<vector<int>> graph(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++)
        graph[i][i] = 0;
    for (int i = 0; i < m; i++) {
        int x, y, w;
        fin >> x >> y >> w;
        graph[x][y] = w;
    }
    vector<int> dist(n, INF);
    vector<int> used(n, 0);
    vector<int> parent(n, -1);
    dist[start] = 0;
    for (int step = 0; step < n - 1; step++) {
        int k = -1;
        int mini = INF;
        for (int i = 0; i < n; i++) {
            if (!used[i] && dist[i] < mini) {
                mini = dist[i];
                k = i;
            }
        }
        if (k == -1) break;
        used[k] = 1;
        for (int j = 0; j < n; j++) {
            if (!used[j] && graph[k][j] < INF) {
                if (dist[j] > dist[k] + graph[k][j]) {
                    dist[j] = dist[k] + graph[k][j];
                    parent[j] = k;
                }
            }
        }
    }
    for (int d : dist) {
        if (d==INF) {
            fout<<"INF ";
        }
        else {
            fout<<d<<" ";
        }
    }

    fin.close();
    fout.close();
    return 0;
}