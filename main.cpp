#include <iostream>
#include <fstream>

using namespace std;

//function prototypes

//function to read file and return the exact length of data
int GetSizeOfBinaryArray(char* filename);

//function to read file data into dynamic array
void  StoreFileDataInArray(char* filename, int* arr); 

//function to find and display maximum consecutive ones
void FindMaxConsecutiveOnes(int* arr, int* size, int* maxLength, int* maxStart);

int main()
{
	int maxLength = 0; //variable to store length of longest sequence of ones
	int maxStart = 0;  //variable to store starting index of longest sequence of ones
	int* maxLengthPtr = &maxLength; //pointer to maxLength variable
	int* maxStartPtr = &maxStart;   //pointer to maxStart variable

	//Dynamic memory allocation for filename
	char* filename = new char[50];  
	cout << "Enter the filename: "; 
	cin.getline(filename, 50); //read filename input from user

	//Get size of binary array from file
	int size = GetSizeOfBinaryArray(filename); //calling fucntion size variale

	int* sizePtr = &size; //sizeptr points to size variable

	if (*sizePtr == 0)   //if size is 0, it means file is empty or not found
    {
        cout << "Error: Empty File or File Not Found!" << endl;
    }
    else
    {
		int* arr = new int[*sizePtr]; //dynamic memory based on size read from file

		//store file data in dynamic array
		StoreFileDataInArray(filename, arr); 

		//find consecutive ones and their starting index and length
		FindMaxConsecutiveOnes(arr, sizePtr, maxLengthPtr, maxStartPtr); 

		//display the consecutive ones and their starting index and length
        cout << "Maximum consecutive ones are: ";
        for (int i = *maxStartPtr; i < *maxStartPtr + *maxLengthPtr; i++) 
        {
            cout << *(arr + i);
        }
        cout << endl;
        cout << "Starting index is: " << *maxStartPtr << endl;
        cout << "Length is: " << *maxLengthPtr << endl;

		//free dynamic array memory
        delete[] arr;
        arr = nullptr;
    }

	//free dynamic filename memory
    delete[] filename;
    filename = nullptr;

    system("pause");
    return 0;
}

//FUNCTION DEFINITIONS

//Function to read file and return the exact length of data
int GetSizeOfBinaryArray(char* filename)
{
    int length = 0;
    ifstream read(filename);
    if (!read.is_open()) 
    {
		return 0; //return 0 if file cannot be opened
    }
    else
    {
		char ch; //to store each character read from file
		while (read>>ch) //read each character from file
        {
			if (ch == '0' || ch == '1') //only count valid binary characters
            {
                length++; //length counter 
            }
        }
    }
    read.close();
    return length;
}

//Function to read file data into dynamic array
void StoreFileDataInArray(char* filename, int* arr)
{
    ifstream read(filename);
	if (!read.is_open()) //check if file opened successfully
    {
        cout << "Error: Cannot open file!" << endl;
    }
    else
    {
        int i = 0; //index counter for array
		char ch; //this variable store each character read from file
        while (read>>ch)
        {
			if (ch == '0' || ch == '1') //only store valid binary characters
            {
                *(arr + i) = ch - '0';   //converting char '0'/'1' to int 0/1
                i++;
            }
        }
    }
    read.close();
}

//Function to find and display maximum consecutive ones
void FindMaxConsecutiveOnes(int* arr, int* size, int* maxLength, int* maxStart)
{

	int TempLength = 0; //Tracks current consecutive 1 length
	int TempStart = 0; //Stores where current sequence started

    for (int i = 0; i < *size; i++)
    {
		if (*(arr + i) == 1) //if current element is 1, we are in a sequence of ones
        {
			if (TempLength == 0) //if we are starting a new sequence of ones
            {
                TempStart = i;  //mark start of new sequence
            }
			TempLength++; //increment current sequence length
            if (TempLength > *maxLength)
            {
                *maxLength = TempLength;
                *maxStart = TempStart;
            }
        }
        else
        {
            TempLength = 0;  //reset length when zero is found
        }
    }
}
