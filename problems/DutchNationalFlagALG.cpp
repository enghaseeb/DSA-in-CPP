#include<iostream>

using namespace::std;

const int N = 9;

void DutchNationalFlagAlg(int arr[]){
	int low = 0, mid = 0, high = N-1;
	while(mid <= high){
		if(arr[mid] == 0){
			swap(arr[low],arr[mid]);
			low++;
			mid++;
		} 
		else if(arr[mid] == 1){
			mid++;
		} else{
			swap(arr[high],arr[mid]);
			high--;
		}
		
	}
}

int main(){
	int arr[N] = {2,1,2,0,2,1,0,1,0};
	DutchNationalFlagAlg(arr);
	for(int i = 0; i < N; i++){
		cout << arr[i] << "\t";
	}
	return 0;
}
