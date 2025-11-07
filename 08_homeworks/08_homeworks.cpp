#include "Array.h"

int main() {
    Array<int> arr(3, 2);
    arr.Add(10);
    arr.Add(20);
    arr.Add(30);
    arr.Print();

    cout << "Size: " << arr.GetSize() << endl;
    cout << "UpperBound: " << arr.GetUpperBound() << endl;

    arr.InsertAt(1, 99);
    arr.Print();

    arr.RemoveAt(2);
    arr.Print();

    arr.FreeExtra();
    cout << "After FreeExtra, size: " << arr.GetSize() << endl;

    Array<int> arr2;
    arr2 = arr;
    arr2.Add(100);
    arr2.Print();

    arr.Append(arr2);
    arr.Print();

    return 0;
}