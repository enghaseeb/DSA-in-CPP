#include<iostream>

using namespace::std;

const int N = 5;

void selectionSort(int arr[]){
	for(int i = 0; i < N-1; i++){
		int select = i;
		for(int j = i; j < N-1; j++){
			if(arr[select] > arr[j+1]){
				select = j+1;
			}
		}
		
		swap(arr[i],arr[select]);
		
	}
}
int main(){
	int arr[N] = {5,4,3,2,1};
	
	selectionSort(arr);
	
	for(int i = 0; i < N; i++){
		cout << arr[i] << "\t";
	}
	return 0;
}
