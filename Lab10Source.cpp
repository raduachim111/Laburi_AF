/*
For this laboratory, we had to implement DFS , Tarjan' algorithm and topoligcal sort.

I implemented DFS by using the pseudocode found in Cormen, which uses recursion and a color system as a way to mark already visited nodes. The algorithm explores the graph as deep as possible , then it backtracks
The algorithm will record the find and finish times [ (d) and (f) so we can use these later for topoligcail sort]. The complexity is O(V+E), which is proven by the generated reports.

Topological sort basically runs DFS on a graph (MUST CONTAIN NO CYCLES) . When a node is visited (black), it's added to an array. The topological order will just be the array printed backwards (nodes sorted
by finish time in descending order,).

Tarjan's algorithm was implemnted solely by using the pseudocode given in the lab itself. This algoritmh is used for finding SCC's in a directed graph . It will trak the order of discovery and the highest reachable
ancestor. It also uses stack to keep track of current path being explored. The algorithm will use DFS A SINGLE TIME, which means the time complexity will be O(V+E).

The generated reports basically just prove the inear behaviour of DFS I mentioned above [O(V+E) complexity, all nodes are processed once)]. 

*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "Profiler.h"

#define COLOR_WHITE 0
#define COLOR_GRAY 1
#define COLOR_BLACK 2

struct Node {
    int id;
    int color;
    int d;
    int f;
    int index;
    int lowlink;
    int onStack;
    struct Node* parent;
    struct Node** adj;
    int adjSize;
};

struct Graph {
    int nrNodes;
    Node** v;
};

Profiler p("DFS_Lab");

int dfs_timer;
int tarjan_stack_ptr;

void addEdge(Graph* g, int u, int v) {
    g->v[u]->adjSize++;
    g->v[u]->adj = (Node**)realloc(g->v[u]->adj, g->v[u]->adjSize * sizeof(Node*));
    g->v[u]->adj[g->v[u]->adjSize - 1] = g->v[v];
}

void print_graph(Graph* g) {
    for (int i = 0; i < g->nrNodes; i++) {
        printf("%d: ", g->v[i]->id);
        for (int j = 0; j < g->v[i]->adjSize; j++)
            printf("%d ", g->v[i]->adj[j]->id);
        printf("\n");
    }
}

void free_graph(Graph* g) {
    for (int i = 0; i < g->nrNodes; i++) {
        if (g->v[i]->adj) free(g->v[i]->adj);
        free(g->v[i]);
    }
    free(g->v);
}

void generate_random_graph(Graph* graph, int nrEdges) {
    int edges_added = 0;
    while (edges_added < nrEdges) {
        int u = rand() % graph->nrNodes;
        int v = rand() % graph->nrNodes;
        if (u != v) {
            bool exists = false;
            for (int j = 0; j < graph->v[u]->adjSize; j++) {
                if (graph->v[u]->adj[j]->id == v) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                addEdge(graph, u, v);
                edges_added++;
            }
        }
    }
}

void dfs_visit(Node* x, Operation* op = NULL) {
    if (op) op->count(1);
    x->color = COLOR_GRAY;
    dfs_timer++;
    x->d = dfs_timer;

    for (int y = 0; y < x->adjSize; y++) {
        if (op) op->count(2);
        Node* m = x->adj[y];
        if (op) op->count(1);
        if (m->color == COLOR_WHITE) {
            if (op) op->count(1);
            m->parent = x;
            dfs_visit(m, op);
        }
    }
    if (op) op->count(1);
    if (op) op->count(1);
    x->color = COLOR_BLACK;
    dfs_timer++;
    x->f = dfs_timer;
}

void dfs(Graph* graph, Operation* op = NULL) {
    dfs_timer = 0;
    for (int i = 0; i < graph->nrNodes; i++) {
        if (op) op->count(3);
        graph->v[i]->color = COLOR_WHITE;
        graph->v[i]->parent = NULL;
    }
    if (op) op->count(1);
    for (int i = 0; i < graph->nrNodes; i++) {
        if (op) op->count(2);
        if (graph->v[i]->color == COLOR_WHITE) {
            dfs_visit(graph->v[i], op);
        }
    }
    if (op) op->count(1);
}

void topological_sort_demo(Graph* graph) {
    dfs(graph, NULL);
    Node* result[100];
    for (int i = 0; i < graph->nrNodes; i++) result[i] = graph->v[i];
    for (int i = 0; i < graph->nrNodes - 1; i++) {
        for (int j = i + 1; j < graph->nrNodes; j++) {
            if (result[i]->f < result[j]->f) {
                Node* aux = result[i];
                result[i] = result[j];
                result[j] = aux;
            }
        }
    }
    printf("Topological Order: ");
    for (int i = 0; i < graph->nrNodes; i++) printf("%d ", result[i]->id);
    printf("\n");
}

void strong_connect(Node* v, int* index, Node* stack[]) {
    v->index = *index;
    v->lowlink = *index;
    (*index)++;
    stack[tarjan_stack_ptr++] = v;
    v->onStack = 1;

    for (int i = 0; i < v->adjSize; i++) {
        Node* w = v->adj[i];
        if (w->index == -1) {
            strong_connect(w, index, stack);
            if (w->lowlink < v->lowlink) v->lowlink = w->lowlink;
        }
        else if (w->onStack) {
            if (w->index < v->lowlink) v->lowlink = w->index;
        }
    }

    if (v->lowlink == v->index) {
        printf("SCC: ");
        Node* w;
        do {
            w = stack[--tarjan_stack_ptr];
            w->onStack = 0;
            printf("%d ", w->id);
        } while (w != v);
        printf("\n");
    }
}

void tarjan(Graph* graph) {
    int index = 0;
    tarjan_stack_ptr = 0;
    Node* stack[1000];
    for (int i = 0; i < graph->nrNodes; i++) {
        graph->v[i]->index = -1;
        graph->v[i]->onStack = 0;
    }
    for (int i = 0; i < graph->nrNodes; i++) {
        if (graph->v[i]->index == -1) strong_connect(graph->v[i], &index, stack);
    }
}
void prettyprintrec(Node* u, int level, Graph* g) {
    for (int i = 0; i < level; i++)
        printf("  ");
    printf("%d\n", u->id);

    for (int i = 0; i < g->nrNodes; i++) {
        if (g->v[i]->parent == u) {
            prettyprintrec(g->v[i], level + 1, g);
        }
    }
}

void print_dfs(Graph* g) {
    for (int i = 0; i < g->nrNodes; i++) {
        if (g->v[i]->parent == NULL) {
            prettyprintrec(g->v[i], 0, g);
        }
    }
}
void demo() {
    
    Graph g;
    g.nrNodes = 6;
    g.v = (Node**)malloc(g.nrNodes * sizeof(Node*));
    for (int i = 0; i < g.nrNodes; i++) {
        g.v[i] = (Node*)calloc(1, sizeof(Node));
        g.v[i]->id = i;
    }
    addEdge(&g, 0, 1); addEdge(&g, 0, 2); addEdge(&g, 1, 3);
    addEdge(&g, 2, 3); addEdge(&g, 3, 4); addEdge(&g, 5, 0);
    printf("Adjacency list:\n");
    print_graph(&g);
    dfs(&g, NULL);
    for (int i = 0; i < g.nrNodes; i++)
        printf("Node %d d: %d f: %d\n", g.v[i]->id, g.v[i]->d, g.v[i]->f);
    printf("\nDFS Tree\n");
    print_dfs(&g);
    topological_sort_demo(&g);
    printf("\nTarjan\n");
    Graph g_scc;
    g_scc.nrNodes = 8;
    g_scc.v = (Node**)malloc(g_scc.nrNodes * sizeof(Node*));
    for (int i = 0; i < g_scc.nrNodes; i++) {
        g_scc.v[i] = (Node*)calloc(1, sizeof(Node));
        g_scc.v[i]->id = i;
    }

    addEdge(&g_scc, 0, 1);
    addEdge(&g_scc, 1, 2);
    addEdge(&g_scc, 2, 0);
    addEdge(&g_scc, 3, 4);
    addEdge(&g_scc, 4, 5);
    addEdge(&g_scc, 5, 3);
    addEdge(&g_scc, 6, 7);

    printf("Adjacency List \n");
    print_graph(&g_scc);

    tarjan(&g_scc);

    free_graph(&g_scc);
}


void performance() {
    int n, i;
    for (n = 1000; n <= 4500; n += 100) {
        Operation op = p.createOperation("dfs_edges", n);
        Graph graph;
        graph.nrNodes = 100;
        graph.v = (Node**)malloc(graph.nrNodes * sizeof(Node*));
        for (i = 0; i < graph.nrNodes; i++) {
            graph.v[i] = (Node*)calloc(1, sizeof(Node));
            graph.v[i]->id = i;
        }
        generate_random_graph(&graph, n);
        dfs(&graph, &op);
        free_graph(&graph);
    }
    int fixed_edges = 4500;
    for (n = 100; n <= 200; n += 10) {
        Operation op = p.createOperation("dfs_vertices", n);
        Graph graph;
        graph.nrNodes = n;
        graph.v = (Node**)malloc(graph.nrNodes * sizeof(Node*));
        for (i = 0; i < graph.nrNodes; i++) {
            graph.v[i] = (Node*)calloc(1, sizeof(Node));
            graph.v[i]->id = i;
        }
        generate_random_graph(&graph, fixed_edges);
        dfs(&graph, &op);
        free_graph(&graph);
    }
   
    p.showReport();
}

int main() {
    srand(time(NULL));
    demo();
    //performance();
    return 0;
}