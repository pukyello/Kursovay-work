#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

const int MAX_V = 50;
const int MAX_NAME = 20;
const int MAX_W = 1023;

struct EdgeArray {
    char from[MAX_NAME];
    char to[MAX_NAME];
    int weight;
};

struct Node {
    char vertex[MAX_NAME];
    int weight;
    Node* next;

    Node() {
        weight = 0;
        next = nullptr;
        vertex[0] = '\0';
    }
};

class Stack {
    struct StackNode {
        char vertex[MAX_NAME];
        StackNode* next;
    };
    StackNode* top;

public:
    Stack() { top = nullptr; }

    ~Stack() { clear(); }

    void push(const char* v) {
        StackNode* node = new StackNode;
        strcpy(node->vertex, v);
        node->next = top;
        top = node;
    }

    bool pop(char* out) {
        if (!top) return false;
        StackNode* temp = top;
        strcpy(out, top->vertex);
        top = top->next;
        delete temp;
        return true;
    }

    bool empty() { return top == nullptr; }

    void clear() {
        char temp[MAX_NAME];
        while (pop(temp));
    }
};

class Queue {
    struct QueueNode {
        char vertex[MAX_NAME];
        QueueNode* next;
    };
    QueueNode* front;
    QueueNode* rear;

public:
    Queue() { front = rear = nullptr; }

    ~Queue() { clear(); }

    void enqueue(const char* v) {
        QueueNode* node = new QueueNode;
        strcpy(node->vertex, v);
        node->next = nullptr;

        if (!rear) {
            front = rear = node;
        }
        else {
            rear->next = node;
            rear = node;
        }
    }

    bool dequeue(char* out) {
        if (!front) return false;
        QueueNode* temp = front;
        strcpy(out, front->vertex);
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return true;
    }

    bool empty() { return front == nullptr; }

    void clear() {
        char temp[MAX_NAME];
        while (dequeue(temp));
    }
};

class DSU {
    int parent[MAX_V];
    int rank[MAX_V];
    int size;

public:
    DSU(int n) {
        size = n;
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    bool unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx == ry) return false;

        if (rank[rx] < rank[ry]) {
            parent[rx] = ry;
        }
        else if (rank[rx] > rank[ry]) {
            parent[ry] = rx;
        }
        else {
            parent[ry] = rx;
            rank[rx]++;
        }
        return true;
    }
};

class Graph {
    char vertices[MAX_V][MAX_NAME];
    int matrix[MAX_V][MAX_V];
    int vertexCount;
    Node* adjList[MAX_V];
    EdgeArray* edges;
    int edgeCount;

    static const int MAX_EDGES = MAX_V * (MAX_V - 1) / 2;
    int incidence[MAX_V][MAX_EDGES];

    int findIdx(const char* v) {
        for (int i = 0; i < vertexCount; i++) {
            if (strcmp(vertices[i], v) == 0) return i;
        }
        return -1;
    }

    void addNode(int idx, const char* nb, int w) {
        Node* node = new Node;
        strcpy(node->vertex, nb);
        node->weight = w;
        node->next = adjList[idx];
        adjList[idx] = node;
    }

    bool checkVertexUnique(const char* v) {
        for (int i = 0; i < vertexCount; i++) {
            if (strcmp(vertices[i], v) == 0) return false;
        }
        return true;
    }

    void buildEdges() {
        delete[] edges;
        int maxEdges = vertexCount * (vertexCount - 1) / 2;
        if (maxEdges == 0) {
            edges = nullptr;
            edgeCount = 0;
            return;
        }

        edges = new EdgeArray[maxEdges];
        edgeCount = 0;

        for (int i = 0; i < vertexCount; i++) {
            for (int j = i + 1; j < vertexCount; j++) {
                if (matrix[i][j] > 0) {
                    strncpy(edges[edgeCount].from, vertices[i], MAX_NAME - 1);
                    edges[edgeCount].from[MAX_NAME - 1] = '\0';

                    strncpy(edges[edgeCount].to, vertices[j], MAX_NAME - 1);
                    edges[edgeCount].to[MAX_NAME - 1] = '\0';

                    edges[edgeCount].weight = matrix[i][j];
                    edgeCount++;
                }
            }
        }
    }

    void buildIncidence() {
        for (int i = 0; i < vertexCount; i++) {
            for (int j = 0; j < MAX_EDGES; j++) {
                incidence[i][j] = 0;
            }
        }

        for (int j = 0; j < edgeCount; j++) {
            int idx1 = findIdx(edges[j].from);
            int idx2 = findIdx(edges[j].to);
            if (idx1 != -1 && j < MAX_EDGES) incidence[idx1][j] = 1;
            if (idx2 != -1 && j < MAX_EDGES) incidence[idx2][j] = 1;
        }
    }

public:
    Graph() {
        vertexCount = 0;
        edgeCount = 0;
        edges = nullptr;

        for (int i = 0; i < MAX_V; i++) {
            for (int j = 0; j < MAX_EDGES; j++) {
                incidence[i][j] = 0;
            }
        }

        for (int i = 0; i < MAX_V; i++) {
            vertices[i][0] = '\0';
            adjList[i] = nullptr;
            for (int j = 0; j < MAX_V; j++) {
                matrix[i][j] = 0;
            }
        }
    }

    ~Graph() {
        for (int i = 0; i < vertexCount; i++) {
            Node* cur = adjList[i];
            while (cur) {
                Node* temp = cur;
                cur = cur->next;
                delete temp;
            }
        }
        delete[] edges;
    }

    bool load(const char* file) {
        ifstream f(file);
        if (!f.is_open()) {
            cout << "Error: Cannot open file " << file << endl;
            return false;
        }

        char line[256];

        if (!f.getline(line, 256)) {
            cout << "Error: File is empty" << endl;
            f.close();
            return false;
        }

        char* tok = strtok(line, " \t");
        vertexCount = 0;

        while (tok && vertexCount < MAX_V) {
            if (strlen(tok) >= MAX_NAME) {
                cout << "Error: Vertex name too long: " << tok << endl;
                f.close();
                return false;
            }

            if (!checkVertexUnique(tok)) {
                cout << "Error: Duplicate vertex: " << tok << endl;
                f.close();
                return false;
            }

            strcpy(vertices[vertexCount], tok);
            vertexCount++;
            tok = strtok(nullptr, " \t");
        }

        if (vertexCount == 0) {
            cout << "Error: No vertices found" << endl;
            f.close();
            return false;
        }

        for (int i = 0; i < vertexCount; i++) {
            if (!f.getline(line, 256)) {
                cout << "Error: Missing row " << i + 1 << " in matrix" << endl;
                f.close();
                return false;
            }

            tok = strtok(line, " \t");
            for (int j = 0; j < vertexCount; j++) {
                if (!tok) {
                    cout << "Error: Not enough numbers in row " << i + 1 << endl;
                    f.close();
                    return false;
                }

                int w = atoi(tok);
                if (w < 0 || w > MAX_W) {
                    cout << "Error: Weight " << w << " out of range [0, " << MAX_W << "] at ["
                        << i << "," << j << "]" << endl;
                    f.close();
                    return false;
                }

                matrix[i][j] = w;

                if (i != j && matrix[i][j] != 0 && matrix[i][j] < 1) {
                    cout << "Error: Weight must be 0 or >= 1 at [" << i << "," << j << "]" << endl;
                    f.close();
                    return false;
                }

                tok = strtok(nullptr, " \t");
            }
        }

        for (int i = 0; i < vertexCount; i++) {
            for (int j = i + 1; j < vertexCount; j++) {
                if (matrix[i][j] != matrix[j][i]) {
                    cout << "Error: Matrix not symmetric at [" << i << "," << j << "] vs ["
                        << j << "," << i << "]" << endl;
                    f.close();
                    return false;
                }
            }
        }

        f.close();

        for (int i = 0; i < vertexCount; i++) {
            adjList[i] = nullptr;
        }

        for (int i = 0; i < vertexCount; i++) {
            for (int j = 0; j < vertexCount; j++) {
                if (matrix[i][j] > 0) {
                    addNode(i, vertices[j], matrix[i][j]);
                }
            }
        }

        buildEdges();
        buildIncidence();

        return true;
    }

    void dfs(const char* start, char result[][MAX_NAME], int& cnt) {
        bool visited[MAX_V] = { false };
        Stack st;
        int idx = findIdx(start);
        if (idx == -1) {
            cout << "DFS Error: Vertex " << start << " not found" << endl;
            cnt = 0;
            return;
        }

        cnt = 0;
        st.push(start);
        visited[idx] = true;

        char cur[MAX_NAME];
        while (!st.empty()) {
            st.pop(cur);
            strcpy(result[cnt], cur);
            cnt++;

            int curIdx = findIdx(cur);
            Node* nb = adjList[curIdx];
            while (nb) {
                int nbIdx = findIdx(nb->vertex);
                if (nbIdx != -1 && !visited[nbIdx]) {
                    visited[nbIdx] = true;
                    st.push(nb->vertex);
                }
                nb = nb->next;
            }
        }
    }

    void bfs(const char* start, char result[][MAX_NAME], int& cnt) {
        bool visited[MAX_V] = { false };
        Queue q;
        int idx = findIdx(start);
        if (idx == -1) {
            cout << "BFS Error: Vertex " << start << " not found" << endl;
            cnt = 0;
            return;
        }

        cnt = 0;
        q.enqueue(start);
        visited[idx] = true;

        char cur[MAX_NAME];
        while (!q.empty()) {
            q.dequeue(cur);
            strcpy(result[cnt], cur);
            cnt++;

            int curIdx = findIdx(cur);
            Node* nb = adjList[curIdx];
            while (nb) {
                int nbIdx = findIdx(nb->vertex);
                if (nbIdx != -1 && !visited[nbIdx]) {
                    visited[nbIdx] = true;
                    q.enqueue(nb->vertex);
                }
                nb = nb->next;
            }
        }
    }

    void showIncidenceMatrix() {
        cout << "\nIncidence Matrix (" << vertexCount << " vertices × " << edgeCount << " edges):" << endl;
        cout << "   ";
        for (int j = 0; j < edgeCount; j++) {
            cout << "E" << j << " ";
        }
        cout << endl;

        for (int i = 0; i < vertexCount; i++) {
            cout << vertices[i] << ": ";
            for (int j = 0; j < edgeCount; j++) {
                cout << incidence[i][j] << "  ";
            }
            cout << endl;
        }
    }

    void sortEdges() {
        for (int i = 0; i < edgeCount - 1; i++) {
            for (int j = 0; j < edgeCount - i - 1; j++) {
                if (edges[j].weight > edges[j + 1].weight) {
                    EdgeArray temp = edges[j];
                    edges[j] = edges[j + 1];
                    edges[j + 1] = temp;
                }
            }
        }
    }

    void showSortedEdges() {
        if (edgeCount == 0) {
            cout << "No edges in graph." << endl;
            return;
        }

        cout << "\nAll edges sorted by weight:" << endl;
        for (int i = 0; i < edgeCount; i++) {
            cout << "  " << edges[i].from << " - " << edges[i].to
                << " (weight: " << edges[i].weight << ")" << endl;
        }
    }

    EdgeArray* getSortedEdges() {
        sortEdges();
        return edges;
    }

    int getVertexCount() { return vertexCount; }
    int getEdgeCount() { return edgeCount; }
    const char* getVertex(int i) {
        if (i >= 0 && i < vertexCount) return vertices[i];
        return nullptr;
    }

    void showMatrix() {
        cout << "\nAdjacency Matrix:" << endl;
        cout << "    ";
        for (int i = 0; i < vertexCount; i++) {
            cout << vertices[i] << "  ";
        }
        cout << endl;

        for (int i = 0; i < vertexCount; i++) {
            cout << vertices[i] << ": ";
            for (int j = 0; j < vertexCount; j++) {
                cout << matrix[i][j];
                if (j < vertexCount - 1) cout << "  ";
            }
            cout << endl;
        }
    }

    void showAdjacencyLists() {
        cout << "\nAdjacency Lists:" << endl;
        for (int i = 0; i < vertexCount; i++) {
            cout << vertices[i] << ": ";
            Node* cur = adjList[i];
            while (cur) {
                cout << cur->vertex << "(" << cur->weight << ") ";
                cur = cur->next;
            }
            cout << endl;
        }
    }
};

class Kruskal {
    Graph* g;
    char indexMap[MAX_V][MAX_NAME];

    void buildIndexMap() {
        for (int i = 0; i < g->getVertexCount(); i++) {
            strcpy(indexMap[i], g->getVertex(i));
        }
    }

    int fastFindIdx(const char* v) {
        for (int i = 0; i < g->getVertexCount(); i++) {
            if (strcmp(indexMap[i], v) == 0) return i;
        }
        return -1;
    }

public:
    Kruskal(Graph* graph) {
        g = graph;
        buildIndexMap();
    }

    void findMST(char edges[][2][MAX_NAME], int& cnt, int& total) {
        EdgeArray* sorted = g->getSortedEdges();
        int vCount = g->getVertexCount();
        int eCount = g->getEdgeCount();

        if (vCount == 0) {
            cnt = 0;
            total = 0;
            return;
        }

        if (eCount == 0) {
            cnt = 0;
            total = 0;
            return;
        }

        DSU dsu(vCount);
        cnt = 0;
        total = 0;

        for (int i = 0; i < eCount; i++) {
            if (cnt >= vCount - 1) break;

            int idx1 = fastFindIdx(sorted[i].from);
            int idx2 = fastFindIdx(sorted[i].to);

            if (idx1 == -1 || idx2 == -1) {
                continue;
            }

            if (dsu.unite(idx1, idx2)) {
                char first[MAX_NAME], second[MAX_NAME];
                if (strcmp(sorted[i].from, sorted[i].to) < 0) {
                    strcpy(first, sorted[i].from);
                    strcpy(second, sorted[i].to);
                }
                else {
                    strcpy(first, sorted[i].to);
                    strcpy(second, sorted[i].from);
                }

                strcpy(edges[cnt][0], first);
                strcpy(edges[cnt][1], second);
                cnt++;
                total += sorted[i].weight;
            }
        }

        for (int i = 0; i < cnt - 1; i++) {
            for (int j = 0; j < cnt - i - 1; j++) {
                int cmp = strcmp(edges[j][0], edges[j + 1][0]);
                if (cmp > 0 || (cmp == 0 && strcmp(edges[j][1], edges[j + 1][1]) > 0)) {
                    char t1[MAX_NAME], t2[MAX_NAME];
                    strcpy(t1, edges[j][0]);
                    strcpy(t2, edges[j][1]);
                    strcpy(edges[j][0], edges[j + 1][0]);
                    strcpy(edges[j][1], edges[j + 1][1]);
                    strcpy(edges[j + 1][0], t1);
                    strcpy(edges[j + 1][1], t2);
                }
            }
        }
    }
};

int main() {
    cout << "=== Kruskal's Algorithm for MST ===" << endl;
    cout << "===================================" << endl;

    Graph g;

    if (!g.load("graph.txt")) {
        cout << "\nCreating example graph.txt file..." << endl;
        ofstream f("graph.txt");
        if (f.is_open()) {
            f << "A B C" << endl;
            f << "0 3 1" << endl;
            f << "3 0 2" << endl;
            f << "1 2 0" << endl;
            f.close();
            cout << "File created. Please run program again." << endl;
        }
        else {
            cout << "Error: Cannot create graph.txt file" << endl;
        }
        cout << "Press Enter to exit...";
        cin.get();
        return 0;
    }

    cout << "\n=== Graph Information ===" << endl;
    cout << "Number of vertices: " << g.getVertexCount() << endl;
    cout << "Number of edges: " << g.getEdgeCount() << endl;

    g.showMatrix();
    g.showAdjacencyLists();
    g.showIncidenceMatrix();
    g.showSortedEdges();

    if (g.getVertexCount() > 0) {
        const char* start = g.getVertex(0);

        char dfs[MAX_V][MAX_NAME];
        int dfsCnt = 0;
        g.dfs(start, dfs, dfsCnt);

        cout << "\nDFS from " << start << ": ";
        for (int i = 0; i < dfsCnt; i++) {
            cout << dfs[i];
            if (i < dfsCnt - 1) cout << " -> ";
        }
        cout << endl;

        char bfs[MAX_V][MAX_NAME];
        int bfsCnt = 0;
        g.bfs(start, bfs, bfsCnt);

        cout << "BFS from " << start << ": ";
        for (int i = 0; i < bfsCnt; i++) {
            cout << bfs[i];
            if (i < bfsCnt - 1) cout << " -> ";
        }
        cout << endl;
    }

    cout << "\n=== Finding Minimum Spanning Tree (Kruskal) ===" << endl;
    cout << "=================================================" << endl;

    Kruskal k(&g);
    char mst[MAX_V][2][MAX_NAME];
    int mstCnt = 0;
    int totalWeight = 0;

    k.findMST(mst, mstCnt, totalWeight);

    cout << "\n=== Minimum Spanning Tree Result ===" << endl;
    cout << "=====================================" << endl;

    if (mstCnt > 0) {
        cout << "MST contains " << mstCnt << " edges:" << endl;
        cout << "-------------------------" << endl;
        for (int i = 0; i < mstCnt; i++) {
            cout << "  Edge " << i + 1 << ": " << mst[i][0] << " - " << mst[i][1] << endl;
        }
        cout << "-------------------------" << endl;
        cout << "Total weight of MST: " << totalWeight << endl;

        if (mstCnt < g.getVertexCount() - 1) {
            cout << "\nNote: Graph may be disconnected (MST incomplete)" << endl;
        }
    }
    else {
        cout << "No MST found! Possible reasons:" << endl;
        cout << "1. Graph has no edges" << endl;
        cout << "2. Graph is disconnected" << endl;
        cout << "3. Graph has only one vertex" << endl;
    }

    cout << "\n=== Program completed successfully ===" << endl;
    cout << "Press Enter to exit...";
    cin.get();

    return 0;
}