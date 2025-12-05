#include <iostream>
using namespace std;

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

void displayArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void searchArray(int n,int arr[])
{
    int key;
    int loc=0;
    cout<<"Enter value you want to search: ";
    cin>>key;

    if(key % 2 == 0)
    {
        for (int i=0; i<n; i++)
        {
            if (arr[i]==key)
            {
                cout<<"The value is even :";
                loc=i+1;
                break;
            }
        }
    }
    else
    {
        for (int i=0; i<n; i++)
        {
            if (arr[i]==key)
            {
                cout<<"The value is odd :";
                loc=i+1;
                break;
            }
        }
    }

    if (loc!=0)
    {
        cout<<"The value is found at"<<loc<<endl;
    }
    else{
        cout<<"Value not found :"<<endl;
    }
}

int main() {
    int n;

    cout << "Enter the size of array (10 - 20): ";
    cin >> n;

    while (n < 10 || n > 20) {
        cout << "Invalid size! Please enter between 10 and 20: ";
        cin >> n;
    }

    int arr[n];
    int bubbleArr[n], selectionArr[n];

    cout << "\nEnter " << n << " elements (0 - 30):\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];

        while (arr[i] < 0 || arr[i] > 30) {
            cout << "Invalid value! Enter value between 0 and 30: ";
            cin >> arr[i];
        }
    }

    for (int i = 0; i < n; i++) {
        bubbleArr[i] = arr[i];
        selectionArr[i] = arr[i];
    }

    bubbleSort(bubbleArr, n);

    selectionSort(selectionArr, n);

    cout << "\nArray sorted using Bubble Sort (Ascending Order):\n";
    displayArray(bubbleArr, n);

    cout << "\nArray sorted using Selection Sort (Ascending Order):\n";
    displayArray(selectionArr, n);
    searchArray(n,arr);

    return 0;
}


