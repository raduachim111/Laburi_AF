/*
Achim Radu George, gr 30422

For this weeks laboratory I had to implement multi-way trees in three different representation + binary search tree  traversal.

For the traversal , I first create a binary tree from an array recursively by choosing the middle element as a root and then building left/right subtrees.For the recursive and iterative traversals, I chose 
preorder ( root - left - right).For the iterative variant, my algorithm will visit a node ,push it onto a stack and moves left as much as it can (I use a stack so I can avoid recursion). After no children are left
the algorithm backtracks and continues with the right subtree.

Representation P1 is very simple: We use a parent vector where -1 is the root. The pretty print is quite basic aswell,as it just prints node indexes with indentation that is proportional to the depth 
and then recursively prints all nodes that have the current node as a parent.Each element of the array is compared to u+1 (the array is 1-based).

The transformation from R1 to R2 is quite basic:We use a node structure, and all nodes of the multi-way tree are initialised with a key (their index) and no children. We will also use a child vector. We then
go through  the parent array from R1 once. If we find -1, that is the root. If not, the node is added to the children array of its parent. The transformation is in linear time because each node is processed
EXACTLY once => therefore O(n).

The final transformation (R2 to R3) is done like this: We create a node structure for R3 (as visible in the code) . If the node from R2has no children , then the first child and sibling are null. If the node
from R2 does have children, the first child becomes the pointer fc (first child), and the remaining children will be linked with the help of the right sibling ppointer. The linear time can be easily proven
by the fact that each of the nodes from R2 is visited once => O(n) complexity!



*/




#include <iostream>
using namespace std;

const int MAXN = 100;

int P[MAXN];

struct R2Node {
    int key;
    int ch[MAXN];
    int c;
};

struct R3Node {
    int key;
    R3Node* fc;
    R3Node* rs;
};

struct BTNode {
    int key;
    BTNode* l;
    BTNode* r;
};

R2Node T2[MAXN];

void printR1(int u, int level, int n) {
    for (int i = 0; i < level; i++) 
        cout << "   ";
    cout << u + 1 << "\n";
    for (int i = 0; i < n; i++) {
        if (P[i] == u + 1) {
            printR1(i, level + 1, n);
        }
    }
}


int makeR2(int n) {
    int i, p, root;
    root = -1;
    for (i = 0; i < n; i++) {
        T2[i].key = i;
        T2[i].c = 0;
    }

    for (i = 0; i < n; i++) {
        if (P[i] == -1) {
            root = i;
        }
        else {
            p = P[i] - 1;
            T2[p].ch[T2[p].c] = i;
            T2[p].c++;
        }
    }
    return root;
}

void printR2(int x, int level) {
    for (int i = 0; i < level; i++) {
        cout << "   ";
    }
    cout << T2[x].key + 1 << "\n";
    for (int i = 0; i < T2[x].c; i++) {
        printR2(T2[x].ch[i], level + 1);
    }
}

R3Node* makeR3(int x) {
    int i;
    R3Node* node;
    R3Node* current;

    node = new R3Node;
    node->key = x;
    node->fc = 0;
    node->rs = 0;

    if (T2[x].c == 0) return node;

    node->fc = makeR3(T2[x].ch[0]);
    current = node->fc;

    for (i = 1; i < T2[x].c; i++) {
        current->rs = makeR3(T2[x].ch[i]);
        current = current->rs;
    }

    return node;
}

void printR3(R3Node* r, int level) {
    for (int i = 0; i < level; i++) cout << "   ";
    cout << r->key + 1 << "\n";
    R3Node* c = r->fc;
    while (c) {
        printR3(c, level + 1);
        c = c->rs;
    }
}

BTNode* makeBT(int a[], int s, int e) {
    int m;
    BTNode* x;
    if (s > e) return 0;

    m = (s + e) / 2;
    x = new BTNode;
    x->key = a[m];
    x->l = makeBT(a, s, m - 1);
    x->r = makeBT(a, m + 1, e);
    return x;
}

void recBT(BTNode* r) {
    if (!r) return;
    cout << r->key << " ";
    recBT(r->l);
    recBT(r->r);
}

void itBT(BTNode* r) {
    int top;
    BTNode* current;
    BTNode* st[MAXN];

    top = 0;
    current = r;

    while (current || top > 0) {
        while (current) {
            cout << current->key << " ";
            st[top++] = current;
            current = current->l;
        }
        current = st[--top];
        current = current->r;
    }
}

int main() {
    int n = 9, n2 = 7;
    int temp[9] = { 2,7,5,2,7,7,-1,5,2 };
    int arr[7] = { 1,2,3,4,5,6,7 };
    cout << "\nOriginal Array: \n";
    for (int i = 0; i < n2; i++)
        cout << arr[i] << " ";


    BTNode* bt = makeBT(arr, 0, 6);

    cout << "\nRecursive Preorder: ";
    recBT(bt);
    cout << "\nIterative Preorder: ";
    itBT(bt);
    cout << "\n";
    for (int i = 0; i < n; i++) 
        P[i] = temp[i];
    cout << "R1:\n";
    for (int i = 0; i < n; i++)
    {
        if (P[i] == -1)
            printR1(i, 0, n);
    }
    int root = makeR2(n);

    cout << "\nR2:\n";
    printR2(root, 0);

    R3Node* r3 = makeR3(root);
    cout << "\nR3:\n";
    printR3(r3, 0);


}