/*
Achim Radu George, gr 30422
For this labroratory I had to implement two merging algorithms: one for merging 2 lists, and another for merging k lists (while maintaining O(nlogk) complexity
For us to maintain this complexity, it is obvious that we need to utilise a min heap.
We will use a node structure which represents a node in a linked list and heapnode which will be used for the min heap (which is used when merging k lists)

Merging two lists is simple:compare the head values of the two lists, smaller value becomes part of the merge lists and we recurse the rest of the list.

The most important function here is the generatelists function, which will generate us k lists with n total elements. By using base and extra, we will make sure that all lists will
have an almost exact amount of elements, even if n is not divisible by k (n=100,k =3 => 33 33 34 elements). We then generate a random array so that we make sure we are in the average case.
We distribute the numbers and sort the temporary array by using bubble sort.Finally, we create a linked list from the resulting sorted array.

The heapify function is the basic heapify method used in previous labs . It helps us maintain the min-heap property.

We then merge the K lists by using the heap. The heap will be initialised by using the first node of each of the lists. The minheap is built based on the node values. We then just repeatedly 
extract the minimum node from the heap,adds it to the resulting linked list , replaces it with the next node from the same list. Of course, after this we must heapify to maintain the
required min-heap propery. 






*/




#include <iostream>
#include <cstdlib>
#include "Profiler.h"

using namespace std;
Profiler p("merging");

Operation opA = p.createOperation("mergek.comp", 0);
Operation opAA = p.createOperation("mergek.assign", 0);


struct Node
{
    int value;
    Node* next;
};

struct HeapNode
{
    Node* node;
    int listindex;
};

Node* newnode(int val)
{
    Node* temp = new Node;
    temp->value = val;
    temp->next = 0;
    return temp;
}


void printlist(Node* head)
{
    while (head)
    {
        cout << head->value << " ";
        head = head->next;
    }
    cout << endl;
}


void generatelists(Node* lists[], int k, int n)
{
    int base = n / k;
    int extra = n % k;
    int size;
    int arr[10001];
    FillRandomArray(arr, n, 10, 50000, false, UNSORTED);

    int pos = 0;
    int i, j, a,b;
    for (i = 0; i < k; i++)
    {
        size = base;
        if (i < extra)
            size++;

        lists[i] = 0;
        Node* tail = 0;

        int tempArr[1000];
        for (j = 0; j < size; j++)
        {
            tempArr[j] = arr[pos];
            pos++;
        }
        for (a = 0; a < size - 1; a++)
            for (b = a + 1; b < size; b++)
                if (tempArr[a] > tempArr[b])
                {
                    swap(tempArr[a], tempArr[b]);
                }
        for (j = 0; j < size; j++)
        {
            Node* temp = newnode(tempArr[j]);

            if (!lists[i])
            {
                lists[i] = temp;
                tail = temp;
            }
            else
            {
                tail->next = temp;
                tail = temp;
            }
        }
    }
}

Node* mergetwolists(Node* A, Node* B)
{
    if (!A) return B;
    if (!B) return A;
    Node* result = 0;
    if (A->value < B->value)
    {
        result = A;
        result->next = mergetwolists(A->next, B);
    }
    else
    {
        result = B;
        result->next = mergetwolists(A, B->next);
    }
    return result;
}

void heapify(HeapNode heap[], int size, int i,Operation& opComp,Operation& opAssign)
{

    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < size && heap[left].node && heap[left].node->value < heap[smallest].node->value)
    {
        opComp.count(2);
        smallest = left;
    }
    if (right < size && heap[right].node && heap[right].node->value < heap[smallest].node->value)
    {
        opComp.count(2);
        smallest = right;
    }
    if (smallest != i)
    {
        swap(heap[i], heap[smallest]);
        opAssign.count(3);
        heapify(heap, size, smallest,opComp,opAssign);
    }
}

void buildheap(HeapNode heap[], int size,Operation& opComp,Operation& opAssign)
{
    for (int i = size / 2 - 1; i >= 0; i--)
        heapify(heap, size, i,opComp,opAssign);
}

Node* mergeKlists(Node* lists[], int k,Operation& opComp,Operation& opAssign)
{
    HeapNode heap[1000] = {};
    int heapsize = 0;

    for (int i = 0; i < k; i++)
    {
        if (lists[i])
        {
            heap[heapsize].node = lists[i];
            heap[heapsize].listindex = i;
            heapsize++;
            opAssign.count(2);
        }
    }

    buildheap(heap, heapsize,opComp,opAssign);
    if (heapsize == 0) return 0;

    Node* result = 0;
    Node* tail = 0;

    while (heapsize > 0)
    {
        HeapNode root = heap[0];
        Node* minnode = root.node;
        opAssign.count();

        Node* nextNode = minnode->next;
        minnode->next = 0;
        opAssign.count();

        if (!result)
        {
            result = minnode;
            tail = minnode;
            opAssign.count(2);
        }
        else
        {
            tail->next = minnode;
            tail = tail->next;
            opAssign.count(2);
        }

        if (nextNode)
        {
            heap[0].node = nextNode;
            heap[0].listindex = root.listindex;
            opAssign.count(2);
        }
        else
        {
            heapsize--;
            if (heapsize > 0)
            {
                heap[0] = heap[heapsize];
                opAssign.count(2);
            }
        }

        if (heapsize > 0)
            heapify(heap, heapsize, 0,opComp,opAssign);
    }

    return result;
}

void demomerge2()
{
    int k = 4, n = 20;
    Node* lists[10];
    generatelists(lists, k, n);

    cout << "Generated lists:\n";
    for (int i = 0; i < k; i++)
    {
        cout << "List " << i + 1 << ": ";
        printlist(lists[i]);
    }

    cout << "\nMerging lists 2 and 3:\n";
    Node* merged = mergetwolists(lists[1], lists[2]);
    printlist(merged);
}

void demomergeK(Operation opComp,Operation opAssign)
{
    int k = 3, n = 100;
    Node* lists[10000];
    generatelists(lists, k, n);

    cout << "Generated lists:\n";
    for (int i = 0; i < k; i++)
    {
        cout << "List " << i + 1 << ": ";
        printlist(lists[i]);
    }

    cout << "\nMerging all " << k << " lists:\n";
    Node* merged = mergeKlists(lists, k,opComp,opAssign);
    printlist(merged);
    
}
void perfmergek()
{
    const int NR_TESTS = 5;
    const int STEP_SIZE = 100;
    const int MAX_SIZE = 10000;
    int values[] = { 5,10,100 };
    int index, n, test;
    for (index = 0; index < 3; index++)
    {

        int k = values[index];
        for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
            Operation opComp = p.createOperation("mergek.comp", n);
            Operation opAssign = p.createOperation("mergek.assign", n);
            for (test = 0; test < NR_TESTS; test++)
            {

                Node* lists[500] = {};
                generatelists(lists, k, n);

                Node* merged = mergeKlists(lists, k, opComp, opAssign);
            }
        }
        p.divideValues("mergek.comp", NR_TESTS);
        p.divideValues("mergek.assign", NR_TESTS);
        if (k == 5)
            p.addSeries("mergek_k=5", "mergek.comp", "mergek.assign");
        else if (k == 10)
            p.addSeries("mergek_k=10", "mergek.comp", "mergek.assign");
        else if (k == 100)
            p.addSeries("mergek_k=100", "mergek.comp", "mergek.assign");
        
    }
    p.createGroup("mergetotal", "mergek_k=5", "mergek_k=10", "mergek_k=100");
    

    p.showReport();
}
void perfmergen()
{
    int n = 10000;
    int k, test;
    const int NR_TESTS = 5;
    for (k = 10; k <= 500; k=k+10)
    {
        Operation opComp = p.createOperation("mergen.comp", k);
        Operation opAssign = p.createOperation("mergen.assign", k);
        for (test = 0; test < NR_TESTS; test++)
        {

            Node* lists[500] = {};
            generatelists(lists, k, n);

            Node* merged = mergeKlists(lists, k, opComp, opAssign);
        }
    }
    p.divideValues("mergen.comp", NR_TESTS);
    p.divideValues("mergen.assign", NR_TESTS);
    p.addSeries("mergen", "mergen.comp", "mergen.assign");
    p.showReport();
    
}
int main()
{
    
    //demomerge2();
    demomergeK(opA,opAA);
    //perfmergek();
    //perfmergen();
    return 0;
}