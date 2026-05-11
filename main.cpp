#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int N = 6;

string places[N] = {
    "Gate",
    "Library",
    "Clinic",
    "Cafeteria",
    "Lab",
    "Classroom"
};

vector<int> graph[N];

void addEdge(int a, int b) {
    graph[a].push_back(b);
    graph[b].push_back(a);
}

void showGraph() {

    cout << "\nGraph Connections:\n";

    for (int i = 0; i < N; i++) {

        for (int j = 0; j < graph[i].size(); j++) {

            if (i < graph[i][j]) {

                cout << places[i]
                     << " <--> "
                     << places[graph[i][j]]
                     << endl;
            }
        }
    }
}
void shortestPath(int start, int finish) {

    bool visited[N] = {false};
    int parent[N];

    for (int i = 0; i < N; i++)
        parent[i] = -1;

    queue<int> q;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {

        int current = q.front();
        q.pop();

        for (int i = 0; i < graph[current].size(); i++) {

            int next = graph[current][i];

            if (!visited[next]) {

                visited[next] = true;
                parent[next] = current;

                q.push(next);
            }
        }
    }

    vector<int> path;

    for (int v = finish; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    cout << "\nShortest Path:\n";

    for (int i = path.size() - 1; i >= 0; i--) {

        cout << places[path[i]];

        if (i != 0)
            cout << " -> ";
    }

    cout << endl;
}

int main() {

    addEdge(0, 1); // Gate - Library
    addEdge(1, 2); // Library - Clinic
    addEdge(1, 3); // Library - Cafeteria
    addEdge(3, 4); // Cafeteria - Lab
    addEdge(2, 5); // Clinic - Classroom
    addEdge(4, 5); // Lab - Classroom

    int choice, start, finish;

    do {

        cout << "\n--- Campus Graph System ---\n";

        cout << "1. Show Graph Connections\n";
        cout << "2. Find Shortest Path\n";
        cout << "3. Exit\n";

        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) {

            showGraph();
        }

        else if (choice == 2) {

            cout << "\nPlaces:\n";

            for (int i = 0; i < N; i++) {
                cout << i << " = " << places[i] << endl;
            }

            cout << "\nEnter start index: ";
            cin >> start;

            cout << "Enter destination index: ";
            cin >> finish;

            shortestPath(start, finish);
        }

    } while (choice != 3);

    return 0;
}
