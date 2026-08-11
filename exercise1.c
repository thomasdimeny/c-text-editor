#include <stdio.h> 
#include <math.h> 
#include <stdlib.h> 






/* 1. exercise 1.3: write function that returns an int: the decimal value of a string of digits read in with getchar
 * if it reads 1... 5.... 7.... result == 157
 *
 * 2. Use the function that you juct wrote to read a sequence of numbers. Put them into an array declared in main, by repeatedly calling the function. Sort them into ascending numerical order, then print the sorted list.
 Again using the function from Exercise 1.3, write a program that will read numbers from its input, then print them out in binary, decimal and hexadecimal form. You should not use any features of printf apart from those mentioned in this chapter (especially the hexadecimal output format!). You are expected to work out what digits to print by calculating each one in turn and making sure that they are printed in the right order. This is not particularly difficult, but it is not trivial either.
 */

int read_int(){
	
	char num_array[10] = {0}; 
	int i = 0; 
	char input = '\0'; 
	int myInt; 
	while (input != 'c'){
		input = getchar();
		myInt = input - '0'; 
		if(input >= '0' && input <= '9'){
		num_array[i] = myInt;
		i += 1; 
		}
		 
	//	printf("%d", input); 
	}
	int myRetNum = 0;  	
	for (int j = 0; j < i; j++){
		if (num_array[j] >= 0 && num_array[j] <=9 ){
		myRetNum = 10 * myRetNum + num_array[j]; 
	
		}
	} 
	printf("%d", myRetNum); 
	return myRetNum; 

}

int main(){
	

	int arr[3]; 

	for (int i = 0; i < 3; i++){
		arr[i] = read_int(); 
	}
// first, print in binary, algo is: 
// for i in range malloc(8 * size of int): 
// 	if (n&1 == true) - int is odd, by seeing if last bit == 1
// 		binary[i] = 1; 
// 	else: 
// 		binary[i] = 0; 
// 	n >>= n (drop the last bit, evaluate again. we will populate the malloc'd character array with all the evaluated evens/oddes n&1s here
	
	

/*	//now sort arr
	int temp;

	
	for (int j = 0; j < 2; j++){
	for (int i = 0; i < 2; i ++){
		if (arr[i] >= arr[i+1]) {
			temp = arr[i]; 
			arr[i] = arr[i+1];
			arr[i+1] = temp; 
			temp = 0; 
		}


	}
	}
	for (int i = 0; i < 3; i++){
		printf("%d", arr[i]); 
	}
*/
	return 0; 

}
