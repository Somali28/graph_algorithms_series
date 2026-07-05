#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Graph {
    private:
        int numVertices;
        std::vector<std::vector<int>> adjList;

    public:
        Graph(int vertices) {
            numVertices = vertices;
            adjList.resize(vertices);
        }

        void addEdge(int src, int dest) {
            adjList[src].push_back(dest);
            adjList[dest].push_back(src);
        }

        void BFS(int start_index) {
            std::vector<bool> visited_arr(numVertices, false);
            std::queue<int> q;

            visited_arr[start_index] = true;
            q.push(start_index);

            std::cout << "BFS Starting index :" << start_index << std::endl;

            while(!q.empty()) {
                int currentVertex = q.front();
                q.pop();
                std::cout << currentVertex << " ";
                for (int neighbour : adjList[currentVertex]) {
                    if(!visited_arr[neighbour]) {
                        visited_arr[neighbour] = true;
                        q.push(neighbour);
                    }
                }
            }
            std::cout << std::endl;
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
    g.BFS(0);
    return 0;
}
