/*
Achim Radu George gr 30422
For this laboratory we had to implement hash tables by utilising open addressing and quadratic probing [index = (hashkey +c1*i + c2*i*i)%n]
Each slot in the hash table can be empty,ocuppied or previously used but now empty.
Initialization is very straight forward(all slots marked as empty).

The insertion function will utilise the quadratic probing I mentioned above to find available positions. If we find a deleted slot for example, it will be marked as usable (can insert element).
We compute the base hash, compute the index and then checks what type of slot is found and uses it as intended.

The search and remove functions are very straight forward. We still use quadratic probing to look for keys and we will count how many probes were required to find the needed spot .

We will now move onto the fill fator ( how full the table is).The tables generated show us the average amount of probes needed to find existing keys,average probes to see that a key doesnt exist, and worst-case
probes. If we want to interpret the table, at fill factor 0.8, most slots will be empty therefore the found items will average around 1 probe. As we increase the fill factor, we will see that the table gets fuller
and fuller . This will result in many collisions so the average probes will increase. This is cause probing will will skip through a lot of occupied slots. 

The last table shows us the same information but this time elements are deleted untill the fill factor reaches 0.80. We can see that the amount of probes actually increases, which is because the probing 
must go through so many deleted slots.




*/











#include <iostream>
#include <cstdlib>
#include "Profiler.h"

using namespace std;

Profiler p("hash_table");

#define EMPTYSLOT 0
#define OCCUPIEDSLOT 1
#define DELETEDSLOT 2
#define C1 1
#define C2 3


struct Entry {
    int id;
    char name[30];
};

struct Hash {
    Entry* t;
    unsigned char* st;
    int n;
    int cnt;
};

int probes;

int hfunc(int id, int n) {
    if (id < 0) id = -id;
    return id % n;
}

void init(Hash* h, int n) {
    int i;
    h->n = n;
    h->cnt = 0;
    h->t = (Entry*)malloc(sizeof(Entry) * n);
    h->st = (unsigned char*)malloc(sizeof(unsigned char) * n);
    for (i = 0; i < n; i++) {
        h->st[i] = EMPTYSLOT;
        h->t[i].id = 0;
        h->t[i].name[0] = '\0';
    }
}

void clear(Hash* h) {
    if (h->t) free(h->t);
    if (h->st) free(h->st);
    h->t = 0;
    h->st = 0;
    h->n = 0;
    h->cnt = 0;
}

int put(Hash* h, Entry e) {
    int n = h->n;
    int hv = hfunc(e.id, n);
    int firstDeleted = -1;

    for (int i = 0; i < n; i++) {
        int idx = (hv + C1 * i + C2 * i * i) % n;

        if (h->st[idx] == OCCUPIEDSLOT) {
            if (h->t[idx].id == e.id)
                return 0; 
        }
        else if (h->st[idx] == DELETEDSLOT) {
            if (firstDeleted == -1)
                firstDeleted = idx;
        }
        else { 
            if (firstDeleted != -1)
                idx = firstDeleted;

            h->t[idx] = e;
            h->st[idx] = OCCUPIEDSLOT;
            h->cnt++;
            return 1;
        }
    }

    if (firstDeleted != -1) {
        h->t[firstDeleted] = e;
        h->st[firstDeleted] = OCCUPIEDSLOT;
        h->cnt++;
        return 1;
    }

    return 0; 
}

int find(Hash* h, int id) {
    int n = h->n;
    int hv = hfunc(id, n);
    probes = 0;

    for (int i = 0; i < n; i++) {
        int idx = (hv + C1 * i + C2 * i * i) % n;
        probes++;

        if (h->st[idx] == EMPTYSLOT)
            return -1;
        if (h->st[idx] == OCCUPIEDSLOT && h->t[idx].id == id)
            return idx;
    }

    return -1; 
}


int rem(Hash* h, int id) {
    int idx = find(h, id);
    if (idx >= 0) {
        h->st[idx] = DELETEDSLOT;
        h->cnt--;
        return 1;
    }
    return 0;
}


void show(Hash* h) {
    int i;
    cout << "size=" << h->n << " cnt=" << h->cnt << endl;
    for (i = 0; i < h->n; i++) {
        if (h->st[i] == OCCUPIEDSLOT) cout << i << ": " << h->t[i].id << " " << h->t[i].name << endl;
        else if (h->st[i] == DELETEDSLOT) cout << i << ": D" << endl;
        else cout << i << ": E" << endl;
    }
}

void demo() {
    Hash h;
    Entry e;
    int idx;
    init(&h, 10);
    e.id = 5;
    strcpy_s(e.name, "A");
    put(&h, e);
    e.id = 15;
    strcpy_s(e.name, "B");
    put(&h, e);
    e.id = 25;
    strcpy_s(e.name, "C");
    put(&h, e);
    cout << "\nDEMO TABLE\n";
    show(&h);
    idx = find(&h, 15);
    cout << "find 15 -> " << idx << " probes=" << probes << endl;
    rem(&h, 15);
    cout << "after rem 15:\n";
    show(&h);
    idx = find(&h, 15);
    cout << "find 15 -> " << idx << " probes=" << probes << endl;
    clear(&h);
}

void test_a(int N, double a, int runs, int m)
{
    int i, n, run, mF, mNF, id, sF, sNF, maxF, maxNF, totF, totNF, avgF, avgNF;
    int arr[200000];
    int searchFound[3000], searchNotFound[3000];
    Hash h;
    Entry e;

    n = (int)(a * N);
    totF = totNF = 0;
    maxF = maxNF = 0;

    for (run = 0; run < runs; run++) {
        init(&h, N);
        FillRandomArray(arr, n, 10, 50000, true, UNSORTED);
        for (i = 0; i < n; i++) {
            e.id = arr[i];
            strcpy_s(e.name, "X");
            put(&h, e);
        }
        mF = m / 2;
        mNF = m - mF;
        FillRandomArray(searchFound, mF, 0, n - 1, true, UNSORTED);
        FillRandomArray(searchNotFound, mNF, 60000, 120000, true, UNSORTED);
        sF = sNF = 0;
        maxF = maxNF = 0;

        for (i = 0; i < mF; i++) {
            id = arr[searchFound[i]];
            find(&h, id);
            sF =sF + probes;
            if (probes > maxF) maxF = probes;
        }
        for (i = 0; i < mNF; i++) {
            id = searchNotFound[i];
            find(&h, id);
            sNF = sNF + probes;
            if (probes > maxNF) maxNF = probes;
        }
        avgF = sF / mF;
        avgNF = sNF / mNF;
        totF = totF + avgF;
        totNF = totNF + avgNF;

        clear(&h);
    }
    cout << "Fill factor: " << a
        << " | Avg found: " << (double)totF / runs
        << " | Avg not found: " << (double)totNF / runs
        << " | Max found: " << maxF
        << " | Max not found: " << maxNF
        << endl;
}

void test_del(int N, double a1, double a2, int runs, int m) {
    int i, run, n1, n2, mF, mNF, id,sF, sNF, maxF, maxNF, totF, totNF, avgF, avgNF;
    int arr[200000];
    Hash h;
    Entry e;

    cout << "\nDELETE TEST " << a1 << " -> " << a2 << "\n";
    cout << "alpha\tavgF\tavgNF\tmaxF\tmaxNF\n";

    n1 = (int)(a1 * N);
    n2 = (int)(a2 * N);
    totF = totNF = 0;
    maxF = maxNF = 0;

    for (run = 0; run < runs; run++) {
        init(&h, N);
        FillRandomArray(arr, n1, 10, 50000, true, UNSORTED);

        for (i = 0; i < n1; i++) {
            e.id = arr[i];
            strcpy_s(e.name, "X");
            put(&h, e);
        }

        for (i = 0; h.cnt > n2 && i < n1; i++)
            rem(&h, arr[i]);

        mF = m / 2;
        mNF = m - mF;
        sF = sNF = 0;

        for (i = 0; i < mF; i++) {
            id = arr[i % n2];
            find(&h, id);
            sF =sF + probes;
            if (probes > maxF) maxF = probes;
        }

        FillRandomArray(arr, mNF, 60000, 120000, true, UNSORTED);
        for (i = 0; i < mNF; i++) {
            id = arr[i];
            find(&h, id);
            sNF = sNF + probes;
            if (probes > maxNF) maxNF = probes;
        }

        avgF = sF / mF;
        avgNF = sNF / mNF;
        totF = totF + avgF;
        totNF = totNF + avgNF;

        clear(&h);
    }

    cout << "Fill factor: " << a2
        << " | Avg found: " << (double)totF / runs
        << " | Avg not found: " << (double)totNF / runs
        << " | Max found: " << maxF
        << " | Max not found: " << maxNF
        << endl;
}


int main() {
    int N, runs, m, i;
    double a[5] = { 0.8, 0.85, 0.9, 0.95, 0.99 };
    N = 10007;
    runs = 5;
    m = 3000;
    //demo();

  /* cout << "\nHASH TABLE RESULTS\n";
    cout << "alpha\tavgF\tavgNF\tmaxF\tmaxNF\n";
    for (i = 0; i < 5; i++)
       test_a(N, a[i], runs, m);*/
    test_del(N,0.99,0.8,runs,m);
    return 0;
}
