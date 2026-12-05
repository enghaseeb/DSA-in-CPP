#include<iostream>

using namespace::std;

const int N = 5;

void bubbleSort(int arr[]){
	for(int i = 0; i < N-1; i++){
		bool isSwaped = false;
		for(int j = 0; j < N-i-1; j++){
			if(arr[j] > arr[j+1]){
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
				isSwaped = true;
			}
		}
		
		if(!isSwaped){
			return;
		}
	}
}

int main(){
	int arr[N] = {5,4,3,2,1};
	
	bubbleSort(arr);
	for(int i = 0; i < N; i++){
		cout << arr[i] << "\t";
	}
	return 0;
}
