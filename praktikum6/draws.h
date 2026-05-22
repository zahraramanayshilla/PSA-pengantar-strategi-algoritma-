#ifndef DRAWS_H
#define DRAWS_H

#include <GL/glut.h>
#include <vector>
#include <cmath>
using namespace std;

// Struktur Vec3 untuk menyimpan posisi dan warna (x, y, z)
class Vec3
{
public:
    float x, y, z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    float getX() const { return x; }
    float getY() const { return y; }
    float getZ() const { return z; }
};

// Struktur untuk node dalam graph
struct Node
{
    Vec3 position;
    Vec3 color;
    float radius;

    Node() : position(0, 0, 0), color(1, 1, 1), radius(10) {}
    Node(Vec3 pos, Vec3 col, float r) : position(pos), color(col), radius(r) {}

    float getX() const { return position.x; }
    float getY() const { return position.y; }
};

// Class Graph untuk menyimpan graf
class Graph
{
private:
    vector<Node> nodes;
    vector<vector<int>> adjacencyList;
    bool isDirected;
    int numNodes;
    int numLevels;

public:
    Graph() : isDirected(true), numNodes(0), numLevels(0) {}

    void setIsDirected(bool directed) { isDirected = directed; }
    void setNumLevels(int levels) { numLevels = levels; }
    void setNumNodes(int n)
    {
        if (n < 0)
            return;
        numNodes = n;
        nodes.resize(numNodes);
        adjacencyList.clear();
        adjacencyList.resize(numNodes);
    }

    void addNode(int idx, int level, float scale)
    {
        if (idx < 0)
            return;
        if (idx >= numNodes)
        {
            setNumNodes(idx + 1);
        }
        float x = (idx - numNodes / 2.0f) * 30.0f;
        float y = (level - numLevels / 2.0f) * 30.0f;
        float radius = 10.0f * scale;
        nodes[idx] = Node(Vec3(x, y, 0), Vec3(0.5f, 0.7f, 1.0f), radius);
    }

    void setNodePosition()
    {
        // No-op jika posisi sudah diatur melalui addNode().
        // Ditambahkan agar panggilan dari main() tetap valid.
    }

    void addEdge(int u, int v)
    {
        if (u < 0 || v < 0)
            return;
        if (u >= numNodes || v >= numNodes)
            return;
        adjacencyList[u].push_back(v);
        if (!isDirected && v < numNodes)
        {
            adjacencyList[v].push_back(u);
        }
    }

    int getNumNodes() const { return numNodes; }

    vector<Node> &getNodePosition() { return nodes; }
    const vector<Node> &getNodePosition() const { return nodes; }

    bool getIsDirected() const { return isDirected; }

    vector<int> *getAdjacencyList() { return adjacencyList.data(); }
    vector<int> *getAdjNodes() { return adjacencyList.data(); }
};

// Fungsi untuk menggambar lingkaran (simpul)
void drawCircle(float x, float y, float radius, Vec3 color)
{
    glColor3f(color.x, color.y, color.z);
    glBegin(GL_TRIANGLE_FAN);

    float segments = 30;
    for (int i = 0; i <= segments; i++)
    {
        float angle = 2.0f * 3.14159f * i / segments;
        float px = x + radius * cos(angle);
        float py = y + radius * sin(angle);
        glVertex3f(px, py, 0);
    }
    glEnd();
}

// Fungsi untuk menggambar garis dengan anak panah (edge)
void drawLine(vector<Node> &nodes, int from, int to, Vec3 color,
              float radius, float lineWidth, bool isDirected)
{
    glLineWidth(lineWidth);
    glColor3f(color.x, color.y, color.z);

    Vec3 fromPos = nodes[from].position;
    Vec3 toPos = nodes[to].position;

    // Gambar garis
    glBegin(GL_LINES);
    glVertex3f(fromPos.x, fromPos.y, fromPos.z);
    glVertex3f(toPos.x, toPos.y, toPos.z);
    glEnd();

    // Jika directed graph, gambar anak panah
    if (isDirected)
    {
        float dx = toPos.x - fromPos.x;
        float dy = toPos.y - fromPos.y;
        float dz = toPos.z - fromPos.z;
        float distance = sqrt(dx * dx + dy * dy + dz * dz);

        if (distance > 0)
        {
            dx /= distance;
            dy /= distance;
            dz /= distance;

            // Posisi anak panah di dekat node tujuan
            float arrowPos = distance - radius;
            float arrowX = fromPos.x + dx * arrowPos;
            float arrowY = fromPos.y + dy * arrowPos;

            // Gambar segitiga untuk anak panah
            float arrowSize = 5.0f;
            glBegin(GL_TRIANGLES);
            glVertex3f(arrowX, arrowY, 0);
            glVertex3f(arrowX - dx * arrowSize - dy * arrowSize * 0.5f,
                       arrowY - dy * arrowSize + dx * arrowSize * 0.5f, 0);
            glVertex3f(arrowX - dx * arrowSize + dy * arrowSize * 0.5f,
                       arrowY - dy * arrowSize - dx * arrowSize * 0.5f, 0);
            glEnd();
        }
    }
}

// Fungsi untuk menggambar teks
void drawText(Vec3 position, Vec3 color, const char *text,
              float radius, float scale)
{
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glColor3f(color.x, color.y, color.z);
    glRasterPos2f(0, 0);

    for (const char *c = text; *c != '\0'; c++)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
    glPopMatrix();
}

// Fungsi untuk menggambar semua node
void drawNodes()
{
    extern Graph graph;
    vector<Node> &nodes = graph.getNodePosition();

    for (int i = 0; i < graph.getNumNodes(); i++)
    {
        drawCircle(nodes[i].position.x, nodes[i].position.y,
                   10.0f, nodes[i].color);

        // Gambar label node
        char label[10];
        sprintf_s(label, sizeof(label), "%d", i);
        Vec3 labelPos(nodes[i].position.x - 2, nodes[i].position.y - 2, 0);
        drawText(labelPos, Vec3(1, 1, 1), label, 10, 1.0f);
    }
}

// Fungsi untuk menggambar semua edge
void drawEdges()
{
    extern Graph graph;
    vector<Node> &nodes = graph.getNodePosition();
    vector<int> *adjList = graph.getAdjacencyList();

    for (int i = 0; i < graph.getNumNodes(); i++)
    {
        for (int j = 0; j < adjList[i].size(); j++)
        {
            int to = adjList[i][j];
            Vec3 color(0.5f, 0.5f, 0.5f);
            drawLine(nodes, i, to, color, 10.0f, 1.0f, graph.getIsDirected());
        }
    }
}

#endif // DRAWS_H
