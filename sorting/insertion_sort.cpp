#include<iostream>

using namespace::std;

const int N = 5;

void insertionSort(int arr[]){
	for(int i = 1; i < N; i++){
		int curr = arr[i];
		int prev = i-1;
		
		while(prev >= 0 && arr[prev] < curr){
			arr[prev+1] = arr[prev];
			prev--;
		}
		
		arr[prev+1] = curr;
	}
}

int main(){
	int arr[N] = {1,2,3,4,5};
	
	insertionSort(arr);
	
	for(int i = 0; i < N; i++){
		cout << arr[i] << "\t";
	}
	return 0;
}
