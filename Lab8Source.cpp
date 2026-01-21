/*
     Achim Radu George, gr 30422
     For this weeks laboratory, I had to implement operations for disjoint sets and Kruskal's algorithm using those disjoint sets.

     First of all, we had to represent the disjoint sets using trees, so I decided to represent the elements by using nodes. The edge structure contains 3 elements: source node, destination node and weight.

     For the implementation of the base operations for disjoint sets I used the pseudo-code given in the Cormen book (make set,union and find).
     The MAKE SET operation creates a single set by declaring the parent of the node as the node itself (rank set to 0). So,in the beginning each element will be in its own set ( and therefore its own
     representative). The complexity of this operation is, of course ,O(1).
     The FIND SET operation will return the representative of the set in which the element is. The algorithm is recursive, meaning that if the node is its own parent it returns it, and if not it will recurisvely call
     find set on its parent. Every visited node will be attached directly to its root representative => this speeds up future calls.
     Finally, the UNION operation will find the root of 2 nodes , and if they differ, it links them using the LINK function. The LINK function basically merges two sets by rank. It compares the rank of the roots
     and merges them depending on which is larger.

     For the Kruskal algorithm, I also made a graph generation function so that I can guarantee a connected graph that is RANDOM.

     Kruska's algorithm will build the MST of the random connected graph it is given. We firstly initialise all nodes by calling make set,sort edges by weight using quicksort and traverse them. For each edge
     we call find set on both end points. If they are in different sets, we simply add the edge to the MST and call the union function. The algorithm has an early exit condition aswell, which is it stopping once
     n-1 edges have been reached (no point in processing all 4n edges).

     By looking at the generated report, we can see that the MAKE function indeed has O(1) complexity, while Union has O(n) complexity and FIND also has O(n) complexity (union speed is dominated by find). 
     Find is so large cause of the amount of times it is executed during the kruskal algorithm + it is recursive. 


*/



#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Profiler.h"
using namespace std;

Profiler p("DisjointSets");

struct Edge {
    int u, v, w;
};

struct Node {
    int data;
    Node* parent;
    int rank;

};

Node** nodes;

void makeSet(int x, Operation& op) {
    nodes[x] = new Node{ x, nullptr, 0 };
    nodes[x]->parent = nodes[x];
    op.count(4);
}

Node* findSet(Node* x, Operation& op) {
    op.count();
    if (x != x->parent) {
        x->parent = findSet(x->parent, op);
        op.count();
        return x->parent;
    }
    return x;
}

void linkSets(Node* x, Node* y, Operation& op) {
    op.count(4);
    op.count();
    if (x->rank > y->rank) {
        y->parent = x;
        op.count();
    }
    else {
        x->parent = y;
        op.count();
        op.count();
        if (x->rank == y->rank) {
            y->rank++;
            op.count();
        }
    }
}

void unionSet(int x, int y, Operation& opFind, Operation& opUnion) {
    Node* rootX = findSet(nodes[x], opFind);
    Node* rootY = findSet(nodes[y], opFind);
    opUnion.count();
    if (rootX != rootY) {
        linkSets(rootX, rootY, opUnion);
    }
}

int compareEdges(const void* a, const void* b) {
    const Edge* e1 = (const Edge*)a;
    const Edge* e2 = (const Edge*)b;
    if (e1->w < e2->w) return -1;
    if (e1->w > e2->w) return 1;
    return 0;
}

void generateGraph(int numNodes, int numEdges, Edge* edges) {
    srand(time(NULL));
    int index = 0;
    for (int i = 0; i < numNodes - 1; i++) {
        edges[index++] = { i, i + 1, rand() % 50000 + 1 };
    }
    while (index < numEdges) {
        int a = rand() % numNodes;
        int b = rand() % numNodes;
        if (a == b) continue;
        edges[index++] = { a, b, rand() % 50000 + 1 };
    }
}

void kruskal(int numNodes, Edge* edges, int numEdges,Operation& opMake, Operation& opFind, Operation& opUnion,int* mstU, int* mstV, int* mstW, int& mstSize) {

    nodes = new Node * [numNodes];
    for (int i = 0; i < numNodes; i++) {
        makeSet(i, opMake);
    }

    qsort(edges, numEdges, sizeof(Edge), compareEdges);

    mstSize = 0;
    for (int i = 0; i < numEdges && mstSize < numNodes - 1; i++) {
        Node* ru = findSet(nodes[edges[i].u], opFind);
        Node* rv = findSet(nodes[edges[i].v], opFind);
        if (ru != rv) 
         {
                mstU[mstSize] = edges[i].u;
                mstV[mstSize] = edges[i].v;
                mstW[mstSize] = edges[i].w;
                mstSize++;
                unionSet(edges[i].u, edges[i].v, opFind, opUnion);
        }
    }

    for (int i = 0; i < numNodes; i++) {
        delete nodes[i];
    }
    delete[] nodes;
}

void printAllRepresentatives(int n, Operation& opF) {
    for (int i = 0; i < n; i++) {
        Node* rep = findSet(nodes[i], opF);
        cout << "Representative of element " << i << " is: " << rep->data << "\n";
    }
}

void demo() {
    cout << "\nDisjoint sets demo\n";
    const int demoSize = 10;
    Operation opMakeDemo = p.createOperation("MAKE_demo", demoSize);
    Operation opFindDemo = p.createOperation("FIND_demo", demoSize);
    Operation opUnionDemo = p.createOperation("UNION_demo", demoSize);

    nodes = new Node * [demoSize];
    for (int i = 0; i < demoSize; i++) makeSet(i, opMakeDemo);

    cout << "\nRepresentatives before any union operations\n";
    printAllRepresentatives(demoSize, opFindDemo);

    cout << "\n Union operations \n";
    cout << "Performing Union(1, 5)\n"; unionSet(1, 5, opFindDemo, opUnionDemo);
    printAllRepresentatives(demoSize, opFindDemo);
    cout << "\nPerforming Union(1, 7)\n"; unionSet(1, 7, opFindDemo, opUnionDemo);
    printAllRepresentatives(demoSize, opFindDemo);
    cout << "\nPerforming Union(2, 4)\n"; unionSet(2, 4, opFindDemo, opUnionDemo);
    printAllRepresentatives(demoSize, opFindDemo);
    cout << "\nPerforming Union(0, 9)\n"; unionSet(0, 9, opFindDemo, opUnionDemo);
    printAllRepresentatives(demoSize, opFindDemo);
    cout << "\nPerforming Union(7, 4)\n"; unionSet(7, 4, opFindDemo, opUnionDemo);
    printAllRepresentatives(demoSize, opFindDemo);

    for (int i = 0; i < demoSize; i++) delete nodes[i];
    delete[] nodes;

    cout << "\nKruskal's Demo\n";
    const int numNodes = 5;
    const int numEdges = 9;
    Edge edges[numEdges];
    srand(time(NULL));
    edges[0] = { 0,1, rand() % 10000 + 1 };
    edges[1] = { 0,2, rand() % 10000 + 1 };
    edges[2] = { 1,2, rand() % 10000 + 1 };
    edges[3] = { 1,3, rand() % 10000 + 1 };
    edges[4] = { 2,3, rand() % 10000 + 1 };
    edges[5] = { 2,4, rand() % 10000 + 1 };
    edges[6] = { 3,4, rand() % 10000 + 1 };
    edges[7] = { 1,4, rand() % 10000 + 1 };
    edges[8] = { 0,4, rand() % 10000 + 1 };

    cout << "\nGraph edges:\n";
    for (int i = 0; i < numEdges; i++)
        cout << "(" << edges[i].u << ", " << edges[i].v << "), weight: " << edges[i].w << "\n";

    int mstU[5], mstV[5], mstW[5], mstSize = 0;
    Operation opMakeSmall = p.createOperation("MAKE_kruskal_demo", numNodes);
    Operation opFindSmall = p.createOperation("FIND_kruskal_demo", numNodes);
    Operation opUnionSmall = p.createOperation("UNION_kruskal_demo", numNodes);

    kruskal(numNodes, edges, numEdges, opMakeSmall, opFindSmall, opUnionSmall, mstU, mstV, mstW, mstSize);

    cout << "\nMinimum Spanning Tree (MST) edges:\n";
    for (int i = 0; i < mstSize; i++)
        cout << "(" << mstU[i] << ", " << mstV[i] << "), weight: " << mstW[i] << "\n";
}

void perf() {
    int mstSize;
    const int RUNS = 5;

    for (int n = 100; n <= 10000; n += 100) {
        int m = 4 * n;
        Operation opMakeN = p.createOperation("MAKE", n);
        Operation opFindN = p.createOperation("FIND", n);
        Operation opUnionN = p.createOperation("UNION", n);

        Edge* edges = (Edge*)malloc(sizeof(Edge) * m);
        int* mstU = (int*)malloc(sizeof(int) * n);
        int* mstV = (int*)malloc(sizeof(int) * n);
        int* mstW = (int*)malloc(sizeof(int) * n);

        for (int run = 0; run < RUNS; run++) {
            generateGraph(n, m, edges);
            kruskal(n, edges, m, opMakeN, opFindN, opUnionN, mstU, mstV, mstW, mstSize);
        }

        free(edges); free(mstU); free(mstV); free(mstW);
    }

    p.divideValues("MAKE", RUNS);
    p.divideValues("FIND", RUNS);
    p.divideValues("UNION", RUNS);
    p.createGroup("TOTAL OP", "MAKE", "FIND", "UNION");
    p.showReport();
}

int main() {
    srand(time(NULL));
    demo();
    //perf();
    return 0;
}