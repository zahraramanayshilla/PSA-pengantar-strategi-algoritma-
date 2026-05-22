// praktikum6_PostTest.cpp (Versi Visual / GUI)
#include <windows.h>
#include <iostream>
#include <list>
#include <vector>
#include "draws.h" // header untuk menggambar graf dengan OpenGL

using namespace std;

// deklarasi global Graph
Graph graph;
char markText[10];
vector<int> *pathResult;
vector<int> pathSequence;

// fungsi menggambar hasil pencarian
void drawResult()
{
    glPushMatrix();
    float radius = 15.0f;
    for (int i = 0; i < graph.getNumNodes(); i++)
    {
        for (int j = 0; j < pathResult[i].size(); j++)
        {
            int nodeIdx = pathResult[i].at(j);
            Vec3 color(1.0f, 0.0f, 1.0f);
            drawLine(graph.getNodePosition(), i, nodeIdx, color,
                     radius, 2.0f, graph.getIsDirected());
        }
    }
    for (int i = 0; i < pathSequence.size(); i++)
    {
        int nodeIdx = pathSequence.at(i);
        if (i == 0)
            sprintf(markText, "%s", "start");
        else
            sprintf(markText, "%d", i);
        Vec3 position(
            graph.getNodePosition()[nodeIdx].getX() + 2.0f * radius,
            graph.getNodePosition()[nodeIdx].getY() + 2.0f * radius,
            0.0f);
        Vec3 color(1.0f, 0.0f, 1.0f);
        drawText(position, color, markText, radius, 2.0f);
    }
    glPopMatrix();
}

void displayGraph()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0.0f, 0.0f, 500.0f,
              0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f);
    drawNodes();
    if (!pathSequence.empty())
        drawResult();
    drawEdges();
    glutSwapBuffers();
}

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

void initView()
{
    glEnable(GL_DEPTH_TEST);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void reshapeView(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 2000.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void idleFunc()
{
    glutPostRedisplay();
}

void keyboardFunc(unsigned char key, int x, int y)
{
    if (key == 27) // ESC key
        exit(0);
}

// ================= BFS =================
void BFS(Graph graph, int startIdx)
{
    bool *visited = new bool[graph.getNumNodes()];
    for (int i = 0; i < graph.getNumNodes(); i++)
        visited[i] = false;

    list<int> queue;
    visited[startIdx] = true;
    queue.push_back(startIdx);

    pathSequence.clear();
    pathResult = new vector<int>[graph.getNumNodes()];

    while (!queue.empty())
    {
        startIdx = queue.front();
        cout << startIdx << " ";
        pathSequence.push_back(startIdx);
        queue.pop_front();

        for (int i = 0; i < graph.getAdjNodes()[startIdx].size(); i++)
        {
            int nodeIdx = graph.getAdjNodes()[startIdx].at(i);
            if (!visited[nodeIdx])
            {
                visited[nodeIdx] = true;
                queue.push_back(nodeIdx);
                pathResult[startIdx].push_back(nodeIdx);
            }
        }

        if (queue.empty())
        {
            int j = 0;
            while (visited[j] && j < graph.getNumNodes())
                j++;
            if (!visited[j] && j < graph.getNumNodes())
            {
                visited[j] = true;
                queue.push_back(j);
            }
        }
    }
}

// ================= DFS =================
void DFSRecursive(Graph graph, int startIdx, int endIdx, bool visited[])
{
    visited[startIdx] = true;
    cout << startIdx << " ";
    pathSequence.push_back(startIdx);

    for (int i = 0; i < graph.getAdjNodes()[startIdx].size(); i++)
    {
        int nodeIdx = graph.getAdjNodes()[startIdx].at(i);
        if (!visited[nodeIdx])
        {
            DFSRecursive(graph, nodeIdx, startIdx, visited);
            pathResult[startIdx].push_back(nodeIdx);
        }
    }

    if (startIdx == endIdx)
    {
        int j = 0;
        while (visited[j] && j < graph.getNumNodes())
            j++;
        if (!visited[j] && j < graph.getNumNodes())
            DFSRecursive(graph, j, j, visited);
    }
}

void DFS(Graph graph, int startIdx)
{
    bool *visited = new bool[graph.getNumNodes()];
    for (int i = 0; i < graph.getNumNodes(); i++)
        visited[i] = false;

    pathSequence.clear();
    pathResult = new vector<int>[graph.getNumNodes()];
    DFSRecursive(graph, startIdx, startIdx, visited);
}

// ================= MAIN =================
int main(int argc, char **argv)
{
    graph.setIsDirected(true);
    graph.setNumLevels(4);
    graph.setNumNodes(7);

    // Tambahkan nodes sesuai layout visual
    graph.addNode(0, 0, 1.1f);
    graph.addNode(1, 0, 0.95f);
    graph.addNode(2, 1, 0.9f);
    graph.addNode(3, 1, 1.05f);
    graph.addNode(4, 3, 1.1f);
    graph.addNode(5, 2, 0.85f);
    graph.addNode(6, 3, 0.95f);

    // Tambahkan edges (Gambar 6.4)
    graph.addEdge(0, 1);
    graph.addEdge(0, 3);
    graph.addEdge(2, 0);
    graph.addEdge(2, 3);
    graph.addEdge(2, 4);
    graph.addEdge(2, 6);
    graph.addEdge(3, 1);
    graph.addEdge(4, 5);
    graph.addEdge(4, 6);
    graph.addEdge(5, 2);
    graph.addEdge(6, 3);

    graph.setNodePosition();

    int startIdx = 0;

    cout << "--- POST TEST ---\n";
    cout << "BFS mulai dari node " << startIdx << ":\n";
    BFS(graph, startIdx);
    cout << "\n\n";

    cout << "DFS mulai dari node " << startIdx << ":\n";
    DFS(graph, startIdx);
    cout << "\n";

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Zahra Ramanayshilla - POST TEST PRAKTIKUM 6 (BFS & DFS)");
    initView();
    glutDisplayFunc(displayGraph);
    glutReshapeFunc(reshapeView);
    glutKeyboardFunc(keyboardFunc);
    glutIdleFunc(idleFunc);
    glutMainLoop();
    return 0;
}
