#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <vector>
using namespace std;

const int N = 12;

string cities[N] = {
    "Addis Ababa",
    "Hawassa",
    "Arba Minch",
    "Bahir Dar",
    "Dessie",
    "Gondar",
    "Jimma",
    "Tepi",
    "Bale",
    "Dire Dawa",
    "Harar",
    "Jijiga"
};

int matrix[N][N] = {0};
vector<int> adjList[N];


// ADD EDGE

void addEdge(int source, int destination) {

    matrix[source][destination] = 1;
    adjList[source].push_back(destination);
}


// DISPLAY ADJACENCY MATRIX

void displayMatrix() {

    cout << "\nAdjacency Matrix:\n";

    for (int i = 0; i < N; i++) {

        for (int j = 0; j < N; j++) {
            cout << matrix[i][j] << " ";
        }

        cout << endl;
    }
}


// DISPLAY ADJACENCY LIST

void displayList() {

    cout << "\nAdjacency List:\n";

    for (int i = 0; i < N; i++) {

        cout << cities[i] << ": ";

        for (int j = 0; j < static_cast<int>(adjList[i].size()); j++) {
            cout << cities[adjList[i][j]] << " -> ";
        }

        cout << "NULL" << endl;
    }
}


// BFS USING ADJACENCY MATRIX

bool BFS(int source, int destination) {

    bool visited[N] = {false};
    queue<int> q;

    q.push(source);
    visited[source] = true;

    while (!q.empty()) {

        int curr = q.front();
        q.pop();

        if (curr == destination) {
            return true;
        }

        for (int i = 0; i < N; i++) {

            if (matrix[curr][i] == 1 && !visited[i]) {
                q.push(i);
                visited[i] = true;
            }
        }
    }

    return false;
}


// DFS USING ADJACENCY LIST

bool DFS(int source, int destination) {

    bool visited[N] = {false};
    stack<int> st;

    st.push(source);
    visited[source] = true;

    while (!st.empty()) {

        int curr = st.top();
        st.pop();

        if (curr == destination) {
            return true;
        }

        for (int i = 0; i < static_cast<int>(adjList[curr].size()); i++) {

            int neighbor = adjList[curr][i];

            if (!visited[neighbor]) {
                st.push(neighbor);
                visited[neighbor] = true;
            }
        }
    }

    return false;
}

// MAIN FUNCTION

int main() {

    // Create graph
    addEdge(0, 1);
    addEdge(0, 3);
    addEdge(0, 6);
    addEdge(0, 8);
    addEdge(0, 9);

    addEdge(1, 2);

    addEdge(3, 4);
    addEdge(3, 5);

    addEdge(4, 0);
    addEdge(5, 0);
    addEdge(6, 7);
    addEdge(9, 10);
    addEdge(10, 11);
    addEdge(11, 9);
    addEdge(11, 10);

    displayMatrix();
    displayList();

    int source, destination;

    cout << "\nAvailable Cities:\n";

    for (int i = 0; i < N; i++) {
        cout << i << ". " << cities[i] << endl;
    }

    cout << "Enter source city number: ";
    cin >> source;

    cout << "Enter destination city number: ";
    cin >> destination;

    if (!cin || source < 0 || source >= N ||
        destination < 0 || destination >= N) {

        cout << "Invalid input";
        return 0;
    }

    // Search using BFS

    if (BFS(source, destination)) {
        cout << "BFS: There is a path." << endl;
    }
    else {
        cout << "BFS: There is no path." << endl;
    }

    // Search using DFS

    if (DFS(source, destination)) {
        cout << "DFS: There is a path." << endl;
    }
    else {
        cout << "DFS: There is no path." << endl;
    }

    return 0;
}
//get string not index 
//advanced searching and sorting algorithms 