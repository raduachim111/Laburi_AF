/*
* Achim Radu George Gr 30422
* 
* In the code below I implemented and studied the iterative versus the recursive implementation of insertion sort, compared the performance of building heaps utilising the bottomup method versus the topdown method and implemented heap sort.
* 
* Looking at the reports generated for the insertion sort implementations, we can clearly see that both the recursive and the iterative implementations both have the exact same amount of operations(no optimization at all). However , when looking
* at the execution time, we can see that the recursive implementation will execute more amount of times (will take more time).
* 
* Looking at the reports generated for the average case of the two heap building methods, we can see that bottomup will be slightly more efficient. The topdown method utilises successive insertions, and each of these insertions will take O(log n) time.
* This would result in a time complexity of O(nlogn);
* Meanwhile, the bottom up method starts with an unsorted array, and for eah non-leaf node we will call the heapify function to restore the heap property. For bottomup, since most elements will be near the bottom, the average time will be constant,
* therefore the time complexity will be O(n);
* 
* In the worst case , the array will be in ascending order. Looking at the reports,the bottomup heap building method is much more efficient. This is because , in bottomup's case, the heap building algorithm doesn't really degrade. This is because the 
* amount of work that can be done on every node is quite limited. Looking at topdown, we can clearly see that the algorithm has severely degraded.
* 
* In conclusion, for the iterative versus recursive implementaion of insertion sort, no optimization is made. For heap building, we can clearly see that bottomup is by far the best algorithm to use, as it is more efficient in both the average and the worst
* case scenarios (especially in worst case) compared to topdown heap building.
*/







#include <stdio.h>
#include <iostream>
#include <string.h>
#include <cstdlib>
#include <algorithm>
#include "Profiler.h"

using namespace std;
Profiler p("heap");

#define MAX_SIZE 10000
#define STEP_SIZE 100

void InsertionSort(int arr[], int n)
{
	Operation opComp = p.createOperation("is.comp", n);
	Operation opAssign = p.createOperation("is.assign", n);


	int i, j, k;
	for (i = 1; i < n; i++)
	{
		opAssign.count();
		k = arr[i];
		j = i - 1;
		opComp.count();
		while (j >= 0 && arr[j] > k)
		{
			opAssign.count();
			arr[j + 1] = arr[j];
			j--;
			if (j < 0) {
				opComp.count();
			}
		}
		opAssign.count();
		arr[j + 1] = k;
	}
}
void RecursiveInsertionSortEf(int arr[], int n,Operation& opComp, Operation& opAssign)
{

	if (n <= 1)
		return;
	int fin, j;
	RecursiveInsertionSortEf(arr, n - 1,opComp,opAssign);
	opAssign.count();
	fin = arr[n - 1];
	j = n - 2;
	opComp.count();
	while (j >= 0 && arr[j] > fin)
	{
		opAssign.count();
		arr[j + 1] = arr[j];
		j--;
		if (j < 0) {
			opComp.count();
		}
		
	}
	opAssign.count();	
	arr[j + 1] = fin;
}
void RecursiveInsertionSortOperations(int arr[], int n)
{
	Operation opComp = p.createOperation("ris.comp", n);
	Operation opAssign = p.createOperation("ris.assign", n);
    
	RecursiveInsertionSortEf(arr, n,opComp,opAssign);
}
void demosort()
{
	int v[] = { 7,2,4,5 }, v1[] = { 7,2,4,5 }, v2[] = { 7,2,4,5 };
	int n = sizeof(v) / sizeof(v[0]);
	InsertionSort(v, n);
	for (int i = 0; i < n; i++)
		cout << v[i] << " ";
	cout << endl;
	RecursiveInsertionSortOperations(v1, n);
	for (int i = 0; i < n; i++)
		cout << v1[i] << " ";
	cout << endl;
	


}
void perfrecvsit()
{
	int v[MAX_SIZE], v1[MAX_SIZE];
	int n, NR_TESTS = 5;
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		for (int test = 0; test < NR_TESTS; test++) {
			FillRandomArray(v, n, 10, 50000, false, 0);
			copy(v, v + MAX_SIZE, v1);
			InsertionSort(v, n);
			RecursiveInsertionSortOperations(v1, n);
		}
	}


	p.divideValues("is.comp", NR_TESTS);
	p.divideValues("is.assign", NR_TESTS);
	p.addSeries("is", "is.comp", "is.assign");
	p.divideValues("ris.comp", NR_TESTS);
	p.divideValues("ris.assign", NR_TESTS);
	p.addSeries("ris", "ris.comp", "ris.assign");

	p.createGroup("assign", "is.assign", "ris.assign");
	p.createGroup("comp", "is.comp", "ris.comp");
	p.createGroup("total", "is", "ris");
	NR_TESTS = 100;
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		p.startTimer("Insertion sort", n);
		for (int test = 0; test < NR_TESTS; test++) {
			FillRandomArray(v, n, 10, 50000, false, 0);;
			InsertionSort(v, n);
		}
		p.stopTimer("Insertion sort", n);
	}
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		p.startTimer("Recursive sort", n);
		for (int test = 0; test < NR_TESTS; test++) {
			FillRandomArray(v, n, 10, 50000, false, 0);;
			RecursiveInsertionSortOperations(v, n);
		}
		p.stopTimer("Recursive sort", n);
		
	}
	p.createGroup("Timer", "Insertion sort", "Recursive sort");
	p.reset();
}



void heapify(int arr[], int n, int i,Operation& opComp,Operation& opAssign)
{


	int large, left, right;
	large = i;
	left = 2 * i + 1;
	right = 2 * i + 2;
	opComp.count();
	if (left < n && arr[left] > arr[large])
		large = left;
	opComp.count();
	if (right < n && arr[right] > arr[large])
		large = right;
	if (large != i)
	{
		opAssign.count(3);
		swap(arr[i], arr[large]);
		heapify(arr, n, large,opComp,opAssign);
	}
}
void BottomUpHeap(int arr[], int n)
{
	Operation opComp = p.createOperation("btmup.comp", n);
	Operation opAssign = p.createOperation("btmup.assign", n);

	int i;
	for(i = n / 2 - 1; i >= 0; i--)
	{
		heapify(arr, n, i,opComp,opAssign);
	}
}
void ShiftUp(int arr[], int i,Operation& opComp,Operation& opAssign)
{

	int parent;
	parent = (i - 1) / 2;
	while (i > 0)
	{
		opComp.count();
		if (arr[i] > arr[parent])
		{
			opAssign.count(3);
			swap(arr[i], arr[parent]);
			i = parent;
			parent = (i - 1) / 2;
		}
		else break;
	}
}
void TopDownHeap(int arr[], int n)
{
	Operation opComp = p.createOperation("topdown.comp", n);
	Operation opAssign = p.createOperation("topdown.assign", n);

	int i;
	for (i = 1; i < n; i++)
	{
		ShiftUp(arr, i,opComp,opAssign);
	}
}

void heapify2(int arr[], int n, int i)
{


	int large, left, right;
	large = i;
	left = 2 * i + 1;
	right = 2 * i + 2;
	if (left < n && arr[left] > arr[large])
		large = left;
	if (right < n && arr[right] > arr[large])
		large = right;
	if (large != i)
	{
		;
		swap(arr[i], arr[large]);
		heapify2(arr, n, large);
	}
}
void HeapSort(int arr[],int n)
{
	int i;
	for (i = n / 2 - 1; i >= 0; i--)
		heapify2(arr, n, i);
	for (i = n - 1; i > 0; i--)
	{
		swap(arr[0], arr[i]);
		heapify2(arr, i, 0);
	}
}
void demoheap()
{
	int v[] = { 4,10,3,5,1 }, v1[] = { 4,10,3,5,1 }, v2[] = { 4,10,3,5,1 };;
	int n = sizeof(v) / sizeof(v[0]);
	BottomUpHeap(v, n);
	for (int i = 0; i < n; i++)
		cout << v[i] << " ";
	cout << endl;
	TopDownHeap(v1,n);
	for (int i = 0; i < n; i++)
		cout << v1[i] << " ";
	cout << endl;
	HeapSort(v2,n);
	for (int i = 0; i < n; i++)
		cout << v2[i] << " ";
	cout << endl;
}
void perfbuildheap(int order)
{
	int v[MAX_SIZE], v1[MAX_SIZE];
	int n, NR_TESTS = 5;
	if (order == ASCENDING) NR_TESTS = 1;
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		for (int test = 0; test < NR_TESTS; test++) {
			FillRandomArray(v, n, 10, 50000, false, order);
			copy(v, v + MAX_SIZE, v1);
			BottomUpHeap(v, n);
			TopDownHeap(v1, n);
		}
	}


	p.divideValues("btmup.comp", NR_TESTS);
	p.divideValues("btmup.assign", NR_TESTS);
	p.addSeries("btmup", "btmup.comp", "btmup.assign");
	p.divideValues("topdown.comp", NR_TESTS);
	p.divideValues("topdown.assign", NR_TESTS);
	p.addSeries("topdown", "topdown.comp", "topdown.assign");

	p.createGroup("assign", "btmup.assign", "topdown.assign");
	p.createGroup("comp", "btmup.comp", "topdown.comp");
	p.createGroup("total", "btmup", "topdown");


	
}
void perfboth()
{
	perfbuildheap(UNSORTED);
	p.reset("worst case");
	perfbuildheap(ASCENDING);
	p.showReport();
}

int main()
{
	perfrecvsit();
	//demosort();
	//demoheap();
	perfboth();
	return 0;
}