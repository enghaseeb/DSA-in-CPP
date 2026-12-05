#include<iostream>

using namespace::std;
int arr[3] = {1,2,2};
void CountOccurrence(int value){
	int count = 0;
	int n = sizeof(arr)/sizeof(int);
	for(int i=0; i<n; i++){
		if(arr[i] == value){
			count++;
		}
	}
	cout<<value<<" is repeared "<<count<<" times."<<endl;
	
}

int main() {
	 CountOccurrence(10);
	return 0;
}
