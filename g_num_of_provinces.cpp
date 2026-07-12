#include <iostream>
#include <vector>

using namespace std;

class Graph {
    private:
        int numVertices;
        std::vector<vector<int>> adjList;

    public:
        Graph(int vertices) {
            numVertices = vertices;
            adjList.resize(numVertices);
        }

        void addEdge(int src, int dest) {
            adjList[src].push_back(dest);
            adjList[dest].push_back(src);
        }

        void DFSUtil(int index, std::vector<bool>& visited_arr) {
            visited_arr[index] = true;

            for(int neighbours : adjList[index]) {
                if(!visited_arr[neighbours]) {
                    DFSUtil(neighbours, visited_arr);
                }
            }
        }
};

int count_provinces(Graph& g, int numVertices) {

    std::vector<bool> visited_arr(numVertices, false);
    int new_province = 0;

    for(int i = 0; i < numVertices; i++) {
        if(!visited_arr[i]) {
            g.DFSUtil(i, visited_arr);
            new_province++;
        }
    }
    return new_province;
}

int main() {
    int totalVertices = 7;
    Graph g(totalVertices);

    // Connect the nodes
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 4);
    g.addEdge(5, 6);

    // Run traversal
    int num_of_provinces = count_provinces(g, totalVertices);
    std::cout << num_of_provinces << endl;
    return 0;
}
