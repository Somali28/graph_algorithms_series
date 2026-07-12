#include <iostream>
#include <vector>

using namespace std;

class Graph {
    private:
        int numVertices;
        std::vector<std::vector<int>> adjList;

    public:
        Graph(int vertices) {
            numVertices = vertices;
            adjList.resize((numVertices));
        }

        void addEdge(int src, int dest) {
            adjList[src].push_back(dest);
            adjList[dest].push_back(src);
        }

        void DFSutil(int index, std::vector<bool>& visited_arr) {
            visited_arr[index] = true;
            cout << index << " ";

            for(int neighbour: adjList[index]) {
                if(!visited_arr[neighbour])
                    DFSutil(neighbour, visited_arr);
            }
        }

        void DFS(int startIndex) {
            std::vector<bool> visited_arr(numVertices, false);
            DFSutil(startIndex, visited_arr);
        }
};

int main() {
    Graph g(5);

    // Connect the nodes
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 4);

    // Run traversal
    g.DFS(0);
    return 0;
}
