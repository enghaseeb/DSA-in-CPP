#include<iostream>
#include<chrono>
#include<cstdlib>
#include<ctime>

using namespace std;
using namespace std::chrono;

void timeTakenByBubbleSort(int test[], int size){
	for(int i = 0; i < size-1; i++){
		bool isSwaped = false;
		for(int j = 0; j < size-i-1; j++){
			if(test[j] > test[j+1]){
				int temp = test[j];
				test[j] = test[j+1];
				test[j+1] = temp;
				isSwaped = true;
			}
		}
		if(!isSwaped){
			break;
		}
	}
}

void timeTakenBySelectionSort(int test[], int size){
	for(int i = 0; i < size-1; i++){
		int select = i;
		for(int j = i; j < size-1; j++){
			if(test[select] > test[j+1]){
				select = j+1;
			}
		}
		int temp = test[i];
		test[i] = test[select];
		test[select] = temp;
		
	}
}

void timeTakenByInsertionSort(int test[], int size){
	for(int i = 1; i < size; i++){
		int curr = test[i];
		int prev = i-1;
		while(prev >= 0 && test[prev] > curr){
			test[prev+1] = test[prev];
			prev--;
		}
		test[prev+1] = curr;
	}
}

void Copy(int test[], int arr[], int size){
	for(int i = 0; i < size; i++){
		test[i] = arr[i];
	}
}

int main(){
	srand(time(0));
	int size = 1000;
	int arr[size];
	int test[size];
	
	for(int i = 0; i < size; i++){
		int n = rand()%1000;
		arr[i] = n;
	}
	
	
	Copy(test,arr,size);
	auto start = steady_clock::now();
	timeTakenByBubbleSort(test,size);
	auto end = steady_clock::now();
	auto duration = duration_cast<milliseconds>(end - start);
	cout << "Time taken by Bubble Sort is " << duration.count() << endl;
	
	Copy(test,arr,size);
	start = steady_clock::now();
	timeTakenBySelectionSort(test,size);
	end = steady_clock::now();
	duration = duration_cast<milliseconds>(end - start);
	cout << "Time taken by Selection Sort is " << duration.count() << endl;
	
	
	Copy(test,arr,size);
	start = steady_clock::now();
	timeTakenByInsertionSort(test,size);
	end = steady_clock::now();
	duration = duration_cast<milliseconds>(end - start);
	cout << "Time taken by Insertion Sort is " << duration.count() << endl;
	
	return 0;
}
