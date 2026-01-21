/*
For today's lab, we had to implement and study the performance of quicksort, comparative analysis between heapsort and quicksort , implementation of hybrid quicksort + determination of
optimal threshold and comparison with quicksort and implementation of quickselect.

Looking at the reports for the quicksort algorithm, we can see that both the average and the best case both have a complexity of O(nlog n), while the worst case scenario has a time complexity
of O(n^2).There is a noticably big amount of operations, and that is because of the amount of recursive calls made during quicksort.

Looking at the reports of heapsort and quicksort in the average case shows us that both algorithms have a complexity of O(nlogn) . The quicksort curve being below the heapsort one is
expected as more assignments and comparisons are made in heapsort because of heap maintenance.

Now, to find the optimal threshold for quicksort hybridization, I started with my threshold from 5 and went up in increments of 5. Doing this allowed me to find that the optimal threshold
to use for hybrid quicksort is T =[25,30]. The optimal threshold is around the 25-30 mark, where the improvement starts plateauing. This is the table with the amount of operations for each
tested threshold:
Threshold           Total Operations
5                     394784
10                    393507
15                    385821
20                    382260
25                    369516    <- minimum amount of operations, but of course this can vary due to randomness of array
30                    391739
35                    397302    
40                    394700
45                    374792
50                    389265


*/






#include <stdio.h>
#include <iostream>
#include <string.h>
#include <cstdlib>
#include <algorithm>
#include "Profiler.h"

using namespace std;
Profiler p("quick");

#define MAX_SIZE 10000
#define STEP_SIZE 100
#define CURRENT_THRESHOLD 25
int NR_TESTS = 5;



int partition(int arr[], int low, int high,Operation& opComp,Operation& opAssign)
{
	int pivot, i, j;
	opAssign.count();
	pivot = arr[high];
	i = low - 1;
	for (j = low; j <= high - 1; j++)
	{
		opComp.count();
		if (arr[j] < pivot) {
			i++;
			opAssign.count(3);
			swap(arr[i], arr[j]);
		}
	}
	opAssign.count(3);
	swap(arr[i + 1], arr[high]);
	return i + 1;
}
void quickSort(int arr[], int low, int high, Operation& opComp, Operation& opAssign)
{
	

	int pi;
	if (low < high) {
		pi = partition(arr, low, high,opComp,opAssign);
		quickSort(arr, low, pi - 1,opComp,opAssign);
		quickSort(arr, pi + 1, high,opComp,opAssign);
	}
}

void perfquick(int order)
{
	int v[MAX_SIZE], v1[MAX_SIZE];
	int n;
	if (order == ASCENDING) NR_TESTS = 1;
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		for (int test = 0; test < NR_TESTS; test++) {
			Operation opComp = p.createOperation("qs.comp", n);
			Operation opAssign = p.createOperation("qs.assign", n);
			FillRandomArray(v, n, 10, 50000, false, order);
			quickSort(v, 0, n - 1,opComp,opAssign);
		}
	}
	p.divideValues("qs.comp", NR_TESTS);
	p.divideValues("qs.assign", NR_TESTS);
	p.addSeries("qs", "qs.comp", "qs.assign");
}
void heapify2(int arr[], int n, int i,Operation& opComp,Operation& opAssign)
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
		heapify2(arr, n, large,opComp,opAssign);
	}
}
void HeapSort(int arr[], int n, Operation& opComp, Operation& opAssign)
{

	int i;
	for (i = n / 2 - 1; i >= 0; i--)
		heapify2(arr, n, i,opComp,opAssign);
	for (i = n - 1; i > 0; i--)
	{
		opAssign.count(3);
		swap(arr[0], arr[i]);
		heapify2(arr, i, 0,opComp,opAssign);
	}
}
void perfall()
{
	perfquick(UNSORTED);
	p.reset("worst case");
	perfquick(ASCENDING);
	p.reset("average case");
	perfquick(UNSORTED);
	p.showReport();
}
void perfhsvsqs()
{
	int v[MAX_SIZE], v1[MAX_SIZE];
	int n, NR_TESTS = 5;
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		for (int test = 0; test < NR_TESTS; test++) {
			Operation opComp1 = p.createOperation("qs.comp", n);
			Operation opAssign1 = p.createOperation("qs.assign", n);
			Operation opComp = p.createOperation("hs.comp", n);
			Operation opAssign = p.createOperation("hs.assign", n);
			FillRandomArray(v, n, 10, 50000, false, 0);
			copy(v, v + MAX_SIZE, v1);
			HeapSort(v, n, opComp, opAssign);
			quickSort(v1, 0, n - 1, opComp1, opAssign1);
		}
	}
	p.divideValues("qs.comp", NR_TESTS);
	p.divideValues("qs.assign", NR_TESTS);
	p.addSeries("qs", "qs.comp", "qs.assign");
	p.divideValues("hs.comp", NR_TESTS);
	p.divideValues("hs.assign", NR_TESTS);
	p.addSeries("hs", "hs.comp", "hs.assign");

	p.createGroup("assign", "hs.assign", "qs.assign");
	p.createGroup("comp", "hs.comp", "qs.comp");
	p.createGroup("total", "hs", "qs");
	p.showReport();


}
void insertion_sort(int arr[], int low, int n,Operation& opComp,Operation& opAssign)
{
	int i, j, val;
	for (i = low + 1; i < n + 1; i++)
	{
		opAssign.count();
		val = arr[i];
		j = i;
		opComp.count();
		while (j > low && arr[j - 1] > val)
		{
			opAssign.count();
			arr[j] = arr[j - 1];
			j--;
		}
		opAssign.count();
		arr[j] = val;
	}
}
int partition2(int arr[], int low, int high, Operation& opComp, Operation& opAssign)
{
	int pivot, i, j, temp;
	opAssign.count();
	pivot = arr[high];
	i = low;
	j = low;
	for (i = low; i < high; i++)
	{
		opComp.count();
		if (arr[i] < pivot)
		{
			opAssign.count(3);
			swap(arr[i], arr[j]);
			j++;
		}
	}
	opAssign.count(3);
	swap(arr[j], arr[high]);
	return j;
}
void quickSort2(int arr[], int low, int high,Operation& opComp,Operation& opAssign)
{
	int pi;
	if (low < high)
	{
		pi = partition2(arr, low, high,opComp,opAssign);
		quickSort2(arr, low, pi - 1,opComp,opAssign);
		quickSort2(arr, pi + 1, high,opComp,opAssign);
	}
}
void hybridquickSort(int arr[], int low, int high, Operation& opComp, Operation& opAssign)
{
	int pi;
	while (low < high)
	{
		if (high - low + 1 < CURRENT_THRESHOLD)
		{
			insertion_sort(arr, low, high,opComp,opAssign);
			break;
		}
		else
		{
			pi = partition2(arr, low, high,opComp,opAssign);
			if (pi - low < high - pi)
			{
				hybridquickSort(arr, low, pi - 1,opComp,opAssign); 
					low = pi + 1;

			}
			else
			{
				hybridquickSort(arr, pi + 1, high,opComp,opAssign);
				high = pi - 1;
			}
		}
	}
}

	
void perfhybridsort() {
	int v[10000];
	int n = 10000;

	printf("Testing with threshold = %d\n", CURRENT_THRESHOLD);
		for (int test = 0; test < NR_TESTS; test++)
		{
			Operation opComp = p.createOperation("hqs.comp", n);
			Operation opAssign = p.createOperation("hqs.assign", n);

			FillRandomArray(v, n, 10, 50000, false, 0);
			hybridquickSort(v, 0, n - 1, opComp, opAssign);
		}
		p.divideValues("hqs.comp", NR_TESTS);
		p.divideValues("hqs.assign", NR_TESTS);
		p.addSeries("hqs", "hqs.comp", "hqs.assign");
		
		NR_TESTS = 100;
		for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
			p.startTimer("Hybrid quicksort", n);
			for (int test = 0; test < NR_TESTS; test++) {
				Operation opComp = p.createOperation("hqs.comp", n);
				Operation opAssign = p.createOperation("hqs.assign", n);
				FillRandomArray(v, n, 10, 50000, false, 0);
				hybridquickSort(v, 0, n - 1, opComp, opAssign);
			}
			p.stopTimer("Hybrid quicksort", n);
		}

		p.showReport();
		

	

}
void perfhybridvsnormal()
{
	int v[MAX_SIZE], v1[MAX_SIZE];
	int n, NR_TESTS = 5;
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		for (int test = 0; test < NR_TESTS; test++) {
			Operation opComp = p.createOperation("hqs.comp", n);
			Operation opAssign = p.createOperation("hqs.assign", n);
			Operation opComp1 = p.createOperation("qs.comp", n);
			Operation opAssign1 = p.createOperation("qs.assign", n);
			FillRandomArray(v, n, 10, 50000, false, 0);
			copy(v, v + MAX_SIZE, v1);
			hybridquickSort(v, 0, n - 1, opComp, opAssign);
			quickSort(v1, 0, n - 1, opComp1, opAssign1);
		}
	}
	p.divideValues("qs.comp", NR_TESTS);
	p.divideValues("qs.assign", NR_TESTS);
	p.addSeries("qs", "qs.comp", "qs.assign");
	p.divideValues("hqs.comp", NR_TESTS);
	p.divideValues("hqs.assign", NR_TESTS);
	p.addSeries("hqs", "hqs.comp", "hqs.assign");

	p.createGroup("assign", "qs.assign", "hqs.assign");
	p.createGroup("comp", "qs.comp", "hqs.comp");
	p.createGroup("total", "qs", "hqs");
	NR_TESTS = 100;
	for (n = STEP_SIZE; n <= MAX_SIZE; n += STEP_SIZE) {
		p.startTimer("Hybrid quicksort", n);
		for (int test = 0; test < NR_TESTS; test++) {
			Operation opComp = p.createOperation("hqs.comp", n);
			Operation opAssign = p.createOperation("hqs.assign", n);
			Operation opComp1 = p.createOperation("qs.comp", n);
			Operation opAssign1 = p.createOperation("qs.assign", n);
			FillRandomArray(v, n, 10, 50000, false, 0);
			hybridquickSort(v, 0, n - 1, opComp, opAssign);
			copy(v, v + MAX_SIZE, v1);
			quickSort(v1, 0, n - 1, opComp1, opAssign1);
		}
		p.stopTimer("Hybrid quicksort", n);

		p.startTimer("Normal quicksort", n);
		for (int test = 0; test < NR_TESTS; test++) {
			Operation opComp = p.createOperation("hqs.comp", n);
			Operation opAssign = p.createOperation("hqs.assign", n);
			Operation opComp1 = p.createOperation("qs.comp", n);
			Operation opAssign1 = p.createOperation("qs.assign", n);
			FillRandomArray(v, n, 10, 50000, false, 0);
			hybridquickSort(v, 0, n - 1, opComp, opAssign);
			copy(v, v + MAX_SIZE, v1);
			quickSort(v1, 0, n - 1, opComp1, opAssign1);
		}
		p.stopTimer("Normal quicksort", n);

	}
	p.createGroup("Comparison", "Hybrid quicksort", "Normal quicksort");
	p.showReport();


}

void demo()
{
	int n;
	Operation opComp = p.createOperation("qs.comp", 0);
	Operation opAssign = p.createOperation("qs.assign", 0);

	int v[] = { 4,10,3,5,1 }, v1[] = { 4,10,3,5,1 };
	n = sizeof(v) / sizeof(v[0]);
	cout << "Unsorted array: ";
	for (int i = 0; i < n; i++)
		cout << v[i] << " ";
	quickSort(v, 0, n - 1, opComp, opAssign);
	cout << endl;
	cout << "Quicksorted array: ";
	for (int i = 0; i < n; i++)
		cout << v[i] << " ";
	cout << endl;
	cout << "Unsorted array: ";
	for (int i = 0; i < n; i++)
		cout << v1[i] << " ";
	hybridquickSort(v1, 0, n - 1, opComp, opAssign);
	cout << endl;
	cout << "Hybrid quicksorted array: ";
	for (int i = 0; i < n; i++)
		cout << v1[i] << " ";
	

}

int main()
{
	//perfall();
	//perfhsvsqs();
	//perfhybridvsnormal();
	//perfhybridsort();
	//demo();
}
