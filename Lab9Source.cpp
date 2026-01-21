/*
* Achim Radu George gr 30422
* For this laboratory, I had to implement operations based on the BFS algorithm. The functions we're already given, all I had to do was fill in the code while follwoing given restrictions.
* 
* First, the get neighbour function will determine all valid neighbours of a cell. Very very basic, if cell isn't a wall and its within bounds, then it is a valid neighbour. Time complexity will be O(1).
* 
* The BFS algorithm I implemented is the one found in the Cormen textbook. I utilise a queue, and it starts from a source node and colors it grey. After this, my algorithm will repeatedly extract nodes,
* visit their neighbours and builds parent pointers.One nodes are fully explored, they are colored BLACK. The time complexity of BFS will be O(V+E) (vertices and edges).
* 
* For the pretty print, all I did was trasnform the parrent array into a multi-way tree and printed it with indentation (I used the MST assigment for less work).
* 
* For the performance,the charts show linear behaviour: BFS will grow linearly with the number of edges and vertices, which confirms the O(V+E) complexity I menionted above.
* 
* I did also implement a few helper functions: Queue implementations for my BFS algorithm (as shown in Cormen textbook) - BFS uses FIFO queue.
* 
* The Auxiliary Node structure and the tree print function were used to pretty print my multi-way tree,since the parent array provided wouldnt have been enough.I basically reconstruct the children list from
* the parrent array , and then I use the printing function for the actual pretty print. 
* 
* The generate graph is basically the same exact thing as the last assignment:generate random graphs that MUST be connected. It works exactly as the one in the last assignment.
* 

* 
*/



#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include "bfs.h"

#define MAX_QUEUE_SIZE (MAX_ROWS * MAX_COLS)

typedef struct {
    Node* items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void enqueue(Queue* q, Node* node) {
    if ((q->rear + 1) % MAX_QUEUE_SIZE == q->front) {
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->items[q->rear] = node;
}

Node* dequeue(Queue* q) {
    if (q->front == q->rear) {
        return NULL;
    }
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return q->items[q->front];
}

int is_empty(Queue* q) {
    return q->front == q->rear;
}

int get_neighbors(const Grid* grid, Point p, Point neighb[])
{
    int dr[] = { -1, 1, 0, 0 };
    int dc[] = { 0, 0, -1, 1 };
    int count = 0;

    for (int i = 0; i < 4; ++i) {
        int nr = p.row + dr[i];
        int nc = p.col + dc[i];

        if (nr >= 0 && nr < grid->rows && nc >= 0 && nc < grid->cols) {

            if (grid->mat[nr][nc] == 0) {
                neighb[count].row = nr;
                neighb[count].col = nc;
                count++;
            }
        }
    }
    return count;
}

void grid_to_graph(const Grid* grid, Graph* graph)
{
    Node* nodes[MAX_ROWS][MAX_COLS];
    int i, j, k;
    Point neighb[4];

    graph->nrNodes = 0;
    for (i = 0; i < grid->rows; ++i) {
        for (j = 0; j < grid->cols; ++j) {
            if (grid->mat[i][j] == 0) {
                nodes[i][j] = (Node*)calloc(1, sizeof(Node));

                nodes[i][j]->position.row = i;
                nodes[i][j]->position.col = j;
                ++graph->nrNodes;
            }
            else {
                nodes[i][j] = NULL;
            }
        }
    }
    graph->v = (Node**)malloc(graph->nrNodes * sizeof(Node*));
    k = 0;
    for (i = 0; i < grid->rows; ++i) {
        for (j = 0; j < grid->cols; ++j) {
            if (nodes[i][j] != NULL) {
                graph->v[k++] = nodes[i][j];
            }
        }
    }

    for (i = 0; i < graph->nrNodes; ++i) {
        graph->v[i]->adjSize = get_neighbors(grid, graph->v[i]->position, neighb);
        if (graph->v[i]->adjSize != 0) {
            graph->v[i]->adj = (Node**)malloc(graph->v[i]->adjSize * sizeof(Node*));
            k = 0;
            for (j = 0; j < graph->v[i]->adjSize; ++j) {
                if (neighb[j].row >= 0 && neighb[j].row < grid->rows &&
                    neighb[j].col >= 0 && neighb[j].col < grid->cols &&
                    grid->mat[neighb[j].row][neighb[j].col] == 0) {

                    graph->v[i]->adj[k++] = nodes[neighb[j].row][neighb[j].col];
                }
            }
            if (k < graph->v[i]->adjSize) {
                graph->v[i]->adjSize = k;
                graph->v[i]->adj = (Node**)realloc(graph->v[i]->adj, k * sizeof(Node*));
            }
        }
    }
}

void free_graph(Graph* graph)
{
    if (graph->v != NULL) {
        for (int i = 0; i < graph->nrNodes; ++i) {
            if (graph->v[i] != NULL) {
                if (graph->v[i]->adj != NULL) {
                    free(graph->v[i]->adj);
                    graph->v[i]->adj = NULL;
                }
                graph->v[i]->adjSize = 0;
                free(graph->v[i]);
                graph->v[i] = NULL;
            }
        }
        free(graph->v);
        graph->v = NULL;
    }
    graph->nrNodes = 0;
}

void bfs(Graph* graph, Node* s, Operation* op)
{
    if (op != NULL) op->count(graph->nrNodes);
    for (int i = 0; i < graph->nrNodes; ++i) {
        graph->v[i]->color = COLOR_WHITE;
        graph->v[i]->dist = INT_MAX;
        graph->v[i]->parent = NULL;
    }

    s->color = COLOR_GRAY;
    s->dist = 0;

    Queue q = { 0 };
    enqueue(&q, s);
    if (op != NULL) op->count();

    while (!is_empty(&q)) {
        Node* u = dequeue(&q);
        if (op != NULL) op->count();

        for (int i = 0; i < u->adjSize; ++i) {
            Node* v = u->adj[i];

            if (op != NULL) op->count();

            if (v->color == COLOR_WHITE) {
                if (op != NULL) op->count(3);

                v->color = COLOR_GRAY;
                v->dist = u->dist + 1;
                v->parent = u;
                enqueue(&q, v);

                if (op != NULL) op->count();
            }
        }
        u->color = COLOR_BLACK;
    }
}

typedef struct {
    int parent_index;
    int nr_children;
    int* children_indices;
    Point position;
} TreeAuxNode;

void print_tree_recursive(TreeAuxNode nodes[], int node_index, int depth) {
    if (node_index == -1) return;

    for (int i = 0; i < depth; ++i) {
        printf("  ");
    }
    printf("(%d, %d)\n", nodes[node_index].position.row, nodes[node_index].position.col);

    for (int i = 0; i < nodes[node_index].nr_children; ++i) {
        print_tree_recursive(nodes, nodes[node_index].children_indices[i], depth + 1);
    }
}

void print_bfs_tree(Graph* graph)
{
    int n = 0;
    int* p = NULL;
    Point* repr = NULL;

    int* transf = (int*)malloc(graph->nrNodes * sizeof(int));
    for (int i = 0; i < graph->nrNodes; ++i) {
        if (graph->v[i]->color == COLOR_BLACK) {
            transf[i] = n;
            ++n;
        }
        else {
            transf[i] = -1;
        }
    }
    if (n == 0) {
        free(transf);
        return;
    }

    int err = 0;
    p = (int*)malloc(n * sizeof(int));
    repr = (Point*)malloc(n * sizeof(Point));

    TreeAuxNode* nodes = (TreeAuxNode*)calloc(n, sizeof(TreeAuxNode));

    int root_index = -1;

    for (int i = 0; i < graph->nrNodes && !err; ++i) {
        if (graph->v[i]->color == COLOR_BLACK) {
            int current_idx = transf[i];

            if (current_idx < 0 || current_idx >= n) {
                err = 1;
            }
            else {
                repr[current_idx] = graph->v[i]->position;
                nodes[current_idx].position = graph->v[i]->position;

                if (graph->v[i]->parent == NULL) {
                    p[current_idx] = -1;
                    root_index = current_idx;
                }
                else {
                    int parent_idx = -1;
                    for (int j = 0; j < graph->nrNodes; ++j) {
                        if (graph->v[i]->parent == graph->v[j]) {
                            if (transf[j] >= 0 && transf[j] < n) {
                                parent_idx = transf[j];
                                break;
                            }
                        }
                    }
                    if (parent_idx != -1) {
                        p[current_idx] = parent_idx;
                        nodes[parent_idx].nr_children++;
                    }
                    else {
                        err = 1;
                    }
                }
            }
        }
    }

    if (!err) {
        for (int i = 0; i < n; ++i) {
            if (nodes[i].nr_children > 0) {
                nodes[i].children_indices = (int*)malloc(nodes[i].nr_children * sizeof(int));
                nodes[i].nr_children = 0;
            }
        }

        for (int i = 0; i < n; ++i) {
            if (p[i] != -1) {
                int parent_idx = p[i];
                nodes[parent_idx].children_indices[nodes[parent_idx].nr_children] = i;
                nodes[parent_idx].nr_children++;
            }
        }

        if (root_index != -1) {
            print_tree_recursive(nodes, root_index, 0);
        }
    }

    free(transf);
    free(p);
    free(repr);
    for (int i = 0; i < n; ++i) {
        if (nodes[i].children_indices != NULL) {
            free(nodes[i].children_indices);
        }
    }
    free(nodes);
}

void generate_connected_graph(Graph* graph, int nrEdges) {
    if (graph->nrNodes == 0) return;

    for (int i = 0; i < graph->nrNodes; ++i) {
        if (graph->v[i]->adj != NULL) {
            free(graph->v[i]->adj);
        }
        graph->v[i]->adj = NULL;
        graph->v[i]->adjSize = 0;
    }

    int current_edges = 0;
    int max_possible_edges = graph->nrNodes * (graph->nrNodes - 1);
    if (nrEdges > max_possible_edges) nrEdges = max_possible_edges;

    int has_edge[201][201] = { 0 };

    for (int i = 0; i < graph->nrNodes - 1; ++i) {
        int u = i;
        int v = i + 1;

        if (u != v && has_edge[u][v] == 0) {
            has_edge[u][v] = has_edge[v][u] = 1;
            current_edges++;
        }
    }

    srand(time(NULL));
    while (current_edges < nrEdges) {
        int u = rand() % graph->nrNodes;
        int v = rand() % graph->nrNodes;

        if (u != v && has_edge[u][v] == 0) {
            has_edge[u][v] = has_edge[v][u] = 1;
            current_edges++;
        }
    }

    for (int i = 0; i < graph->nrNodes; ++i) {
        int count = 0;
        for (int j = 0; j < graph->nrNodes; ++j) {
            if (has_edge[i][j]) {
                count++;
            }
        }
        graph->v[i]->adjSize = count;
        if (count > 0) {
            graph->v[i]->adj = (Node**)malloc(count * sizeof(Node*));
            int k = 0;
            for (int j = 0; j < graph->nrNodes; ++j) {
                if (has_edge[i][j]) {
                    graph->v[i]->adj[k++] = graph->v[j];
                }
            }
        }
    }
}

void performance()
{
    int n, i;
    Profiler p("bfs");

    for (n = 1000; n <= 4500; n += 100) {
        Operation op = p.createOperation("bfs-edges", n);
        Graph graph;
        graph.nrNodes = 100;

        graph.v = (Node**)malloc(graph.nrNodes * sizeof(Node*));
        for (i = 0; i < graph.nrNodes; ++i) {

            graph.v[i] = (Node*)calloc(1, sizeof(Node));
        }

        generate_connected_graph(&graph, n);

        bfs(&graph, graph.v[0], &op);

        free_graph(&graph);
    }

    int fixed_edges = 4500;

    for (n = 100; n <= 200; n += 10) {
        if (fixed_edges > (long long)n * (n - 1) / 2) continue;

        Operation op = p.createOperation("bfs-vertices", n);
        Graph graph;
        graph.nrNodes = n;

        graph.v = (Node**)malloc(graph.nrNodes * sizeof(Node*));
        for (i = 0; i < graph.nrNodes; ++i) {
            graph.v[i] = (Node*)calloc(1, sizeof(Node));
        }

        generate_connected_graph(&graph, fixed_edges);

        bfs(&graph, graph.v[0], &op);

        free_graph(&graph);
    }

    p.createGroup("BFS_TOTAL_EDGES", "bfs-edges");
    p.createGroup("BFS_TOTAL_VERTICES", "bfs-vertices");

    p.showReport();
}

int shortest_path(Graph* graph, Node* start, Node* end, Node* path[])
{
    if (start == end) {
        path[0] = start;
        return 1;
    }

    bfs(graph, start, NULL);

    if (end->parent == NULL && end != start) {
        return -1;
    }

    Node* current = end;
    int path_length = 0;

    Node* temp_path[1000];

    while (current != NULL) {
        if (path_length >= 1000) return -1;
        temp_path[path_length++] = current;
        current = current->parent;
    }

    if (temp_path[path_length - 1] != start) {
        return -1;
    }

    for (int i = 0; i < path_length; ++i) {
        path[i] = temp_path[path_length - 1 - i];
    }

    return path_length;
}