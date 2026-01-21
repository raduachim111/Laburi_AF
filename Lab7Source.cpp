/*
Achim Radu George, gr 30422

For this weeks laboratory, we had to implement an OST. This is basically a normal BST, but with extra data that allows us to operations differently.

The base functions I used were the node create, size getter and size updater functions. (Had to use 2 different size getters for operation computing).

The building function is pretty straight forward: I build a balanced BST with keys (the build range function does most of the work - it chooses the middle of the range as root, then builds left-right subtrees
recurisvely) - the divie and conquer aproach made this simple.The complexity is O(N) because values are processed once.

The select fuctions returns the node that is the i-th smallest element. The function basically calculates the size of left subtree, then we check if i is bigger than the size of the left subtree + 1 - if true,
we found our node. if i is < rank, we recurse left, if not the subtract the rank and go right. Complexity here is based on the height of the tree.

Finally, the deletion function - I split this into two different function - delete by key (for index basec deletion, just a basic BST delete algorithm) and OS_DELETE - I sued this as a wrapper that find 
the node of the given index using my select function, then removes it by key. 

The graph generated basically shows what ive mentioned before - build is O(n) complexity, select is O(n) per select  - which ofc will come out as O(nlogn) over ALL selects and then finally deletion will also be 
O(n log n) - the number of operations is quite a bit higher cause it does way more work - key comparisons, index changing and size updating. The randomness for select and build is guaranteed by using the 
fillrandomarray function - we take the indexes from this randomly generated unsorted array.
*/




#include <iostream>
#include <ctime>
#include <cstdlib>
#include "Profiler.h"

using namespace std;
Profiler p("Lab7");
Operation opA = p.createOperation("fdsf", 0);
Operation opAA = p.createOperation("sdfa", 0);
struct Node {
    int key;
    int size;
    Node* left;
    Node* right;
};

Node* create_node(int key)
{
    Node* n;
    n = new Node;
    n->key = key;
    n->size = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

int get_size(Node* r, Operation& op)
{
    if (r == NULL)
        return 0;
    op.count();
    return r->size;
}

int get_size_noop(Node* r)
{
    if (r == NULL) return 0;
    return r->size;
}

void update_size(Node* r, Operation& op)
{
    if (r == NULL) return;
    int leftSize = get_size(r->left, op);
    int rightSize = get_size(r->right, op);
    op.count();
    r->size = 1 + leftSize + rightSize;
}

Node* build_range(int left, int right, Operation& opBuild)
{
    if (left > right)
        return NULL;

    int mid = (left + right) / 2;
    Node* root = create_node(mid);
    root->left = build_range(left, mid - 1, opBuild);
    root->right = build_range(mid + 1, right, opBuild);
    update_size(root, opBuild);
    return root;
}

Node* BUILD_TREE(int n, Operation& opBuild)
{
    if (n <= 0) return NULL;
    return build_range(1, n, opBuild);
}

Node* OS_SELECT(Node* root, int i, Operation& opSel)
{
    while (root != NULL)
    {
        int leftSize = get_size(root->left, opSel);
        opSel.count();
        int rank = leftSize + 1;

        if (i == rank)
            return root;
        if (i < rank)
            root = root->left;
        else
        {
            i -= rank;
            root = root->right;
        }
    }
    return NULL;
}

Node* find_min(Node* r)
{
    while (r->left != NULL)
        r = r->left;
    return r;
}

Node* delete_min(Node* r, Operation& opDel)
{
    opDel.count();
    if (r->left == NULL)
    {
        opDel.count();
        Node* temp = r->right;
        delete r;
        return temp;
    }
    r->left = delete_min(r->left, opDel);
    update_size(r, opDel);
    return r;
}

Node* delete_by_key(Node* root, int key, Operation& opDel)
{
    opDel.count();
    if (root == NULL)
        return NULL;

    opDel.count();
    if (key < root->key)
        root->left = delete_by_key(root->left, key, opDel);
    else
    {
        opDel.count();
        if (key > root->key)
            root->right = delete_by_key(root->right, key, opDel);
        else
        {
            opDel.count();
            if (root->left == NULL)
            {
                opDel.count();
                Node* temp = root->right;
                delete root;
                return temp;
            }
            if (root->right == NULL)
            {
                opDel.count();
                Node* temp = root->left;
                delete root;
                return temp;
            }
            Node* temp = find_min(root->right);
            opDel.count();
            root->key = temp->key;
            root->right = delete_by_key(root->right, temp->key, opDel);
        }
    }
    update_size(root, opDel);
    return root;
}

Node* OS_DELETE(Node* root, int i, int& deletedKey, Operation& opSel, Operation& opDel)
{
    Node* target = OS_SELECT(root, i, opSel);
    if (target == NULL)
    {
        deletedKey = -1;
        return root;
    }
    deletedKey = target->key;
    return delete_by_key(root, target->key, opDel);
}
void print_tree(Node* root, int level)
{
    int i;

    if (root == NULL)
        return;

    print_tree(root->right, level + 1);

    for (i = 0; i < level; i++)
        cout << "    ";

    cout << root->key << "(sz=" << root->size << ")\n";

    print_tree(root->left, level + 1);
}

void inorder(Node* r)
{
    if (r == NULL) return;

    inorder(r->left);
    cout << r->key << "(" << r->size << ") ";
    inorder(r->right);
}
void free_tree(Node* r)
{
    if (r == NULL) return;
    free_tree(r->left);
    free_tree(r->right);
    delete r;
}

void demo()
{
    Node* root;
    int i;
    int index;
    int deletedKey;

    

    root = BUILD_TREE(11,opA);

    cout << "\nINITIAL TREE:\n";
    print_tree(root, 0);

    
    cout << "\n\n";

    int selectIndices[] = { 4, 7, 10 };
    int numSelects = sizeof(selectIndices) / sizeof(selectIndices[0]);

    cout << "SELECTIONS:\n";
    for (int k = 0; k < numSelects; k++)
    {
        int index = selectIndices[k];
        Node* res = OS_SELECT(root, index,opAA);

        if (res != NULL)
            cout << "The " << index << "th smallest element is " << res->key << "\n";
        else
            cout << "Element with index " << index << " does not exist\n";
    }

    cout << "\nDELETIONS:\n";

    int indicesToDelete[] = { 2, 2, 4 };
    int numDeletes = sizeof(indicesToDelete) / sizeof(indicesToDelete[0]);

    for (int k = 0; k < numDeletes; k++)
    {
        int index = indicesToDelete[k];

        root = OS_DELETE(root, index, deletedKey, opA, opA);

        cout << "Deleted index " << index << " -> key " << deletedKey << "\n";
        print_tree(root, 0);
        cout << "\n";
    }
}

void perf()
{
    const int STEP = 100;
    const int MAXN = 10000;
    const int RUNS = 5;

    for (int n = STEP; n <= MAXN; n += STEP)
    {
        Operation opBuild = p.createOperation("BUILD", n);
        Operation opSelect = p.createOperation("SELECT", n);
        Operation opDelete = p.createOperation("DELETE", n);

        for (int run = 0; run < RUNS; run++)
        {
            int* arr = new int[n];
            FillRandomArray(arr, n, 1, n, false, 0);

            int pos = 0;
            Node* root = BUILD_TREE(n, opBuild);

            for (int i = n; i >= 1; i--)
            {
                int remaining = get_size_noop(root);

                int k = (arr[pos] % remaining) + 1;
                pos++;

                Node* target = OS_SELECT(root, k, opSelect);
                
                root = delete_by_key(root, target->key, opDelete);
            }

            delete[] arr;
            free_tree(root);
        }
    }

    p.createGroup("ALL", "BUILD", "DELETE", "SELECT");
    p.showReport();
}

int main()
{
    demo();
    //perf();
    return 0;
}