#include<iostream>

using namespace std;

int main(){
	int array[7] = {3,3,3,1,2,1,2};
	int ans = 0, freq = 0;
	
	
	for(int i = 0; i < 7; i++){
		if(freq == 0){
			ans = array[i];
		}
		if(ans == array[i]){
			freq++;
		} else {
			freq--;
		}
	}
	

	int actual_count = 0;
	for(int i = 0; i < 7; i++){
		if(array[i] == ans){
			actual_count++;
		}
	}
	
	if(actual_count > 7 / 2){
		cout << ans << " is the major element" << endl;
	} else {
		cout << "No majority element exists" << endl;
	}
	
	return 0;
}

