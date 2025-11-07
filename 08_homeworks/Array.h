#pragma once
#include <iostream>
using namespace std;

template <typename T>
class Array {
private:
    T* data;
    int size;   
    int count; 
    int grow;  

public:
    Array(int size = 0, int grow = 1);
    Array(const Array<T>& other);
    ~Array();

    int GetSize() const;
    int GetUpperBound() const;
    bool IsEmpty() const;
    void FreeExtra();
    void RemoveAll();

    T GetAt(int index) const;
    void SetAt(int index, const T& value);
    T& operator[](int index);
    const T& operator[](int index) const;

    void SetSize(int newSize, int growBy = 1);
    void Add(const T& value);
    void Append(const Array<T>& other);
    Array<T>& operator=(const Array<T>& other);

    // --- Додаткові ---
    T* GetData();
    void InsertAt(int index, const T& value);
    void RemoveAt(int index);
    void Print() const;
};


template <typename T>
Array<T>::Array(int size, int grow) : size(size), count(0), grow(grow) {
    data = (size > 0) ? new T[size] : nullptr;
}

template <typename T>
Array<T>::Array(const Array<T>& other) {
    size = other.size;
    count = other.count;
    grow = other.grow;
    data = (size > 0) ? new T[size] : nullptr;
    for (int i = 0; i < count; i++)
        data[i] = other.data[i];
}

template <typename T>
Array<T>::~Array() {
    delete[] data;
}

template <typename T>
int Array<T>::GetSize() const { return size; }

template <typename T>
int Array<T>::GetUpperBound() const { return (count > 0) ? count - 1 : -1; }

template <typename T>
bool Array<T>::IsEmpty() const { return count == 0; }

template <typename T>
void Array<T>::FreeExtra() {
    if (count < size) {
        T* temp = new T[count];
        for (int i = 0; i < count; i++)
            temp[i] = data[i];
        delete[] data;
        data = temp;
        size = count;
    }
}

template <typename T>
void Array<T>::RemoveAll() {
    delete[] data;
    data = nullptr;
    size = 0;
    count = 0;
}

template <typename T>
T Array<T>::GetAt(int index) const {
    if (index < 0 || index >= count) {
        cout << "Error: index out of range!" << endl;
        return T();
    }
    return data[index];
}

template <typename T>
void Array<T>::SetAt(int index, const T& value) {
    if (index < 0 || index >= size) {
        cout << "Error: index out of range!" << endl;
        return;
    }
    data[index] = value;
    if (index >= count) count = index + 1;
}

template <typename T>
T& Array<T>::operator[](int index) {
    if (index < 0 || index >= count) {
        cout << "Error: index out of range!" << endl;
        static T dummy{};
        return dummy;
    }
    return data[index];
}

template <typename T>
const T& Array<T>::operator[](int index) const {
    if (index < 0 || index >= count) {
        cout << "Error: index out of range!" << endl;
        static T dummy{};
        return dummy;
    }
    return data[index];
}

template <typename T>
void Array<T>::SetSize(int newSize, int growBy) {
    if (newSize == size) return;
    T* temp = (newSize > 0) ? new T[newSize] : nullptr;
    int copyCount = (newSize < count) ? newSize : count;
    for (int i = 0; i < copyCount; i++)
        temp[i] = data[i];
    delete[] data;
    data = temp;
    size = newSize;
    if (count > size) count = size;
    grow = growBy;
}

template <typename T>
void Array<T>::Add(const T& value) {
    if (count >= size)
        SetSize(size + grow, grow);
    data[count++] = value;
}

template <typename T>
void Array<T>::Append(const Array<T>& other) {
    for (int i = 0; i < other.count; i++)
        Add(other.data[i]);
}

template <typename T>
Array<T>& Array<T>::operator=(const Array<T>& other) {
    if (this != &other) {
        delete[] data;
        size = other.size;
        count = other.count;
        grow = other.grow;
        data = (size > 0) ? new T[size] : nullptr;
        for (int i = 0; i < count; i++)
            data[i] = other.data[i];
    }
    return *this;
}

template <typename T>
T* Array<T>::GetData() {
    return data;
}

template <typename T>
void Array<T>::InsertAt(int index, const T& value) {
    if (index < 0 || index > count) {
        cout << "Error: invalid insert position!" << endl;
        return;
    }
    if (count >= size)
        SetSize(size + grow, grow);
    for (int i = count; i > index; i--)
        data[i] = data[i - 1];
    data[index] = value;
    count++;
}

template <typename T>
void Array<T>::RemoveAt(int index) {
    if (index < 0 || index >= count) {
        cout << "Error: invalid remove position!" << endl;
        return;
    }
    for (int i = index; i < count - 1; i++)
        data[i] = data[i + 1];
    count--;
}

template <typename T>
void Array<T>::Print() const {
    for (int i = 0; i < count; i++)
        cout << data[i] << " ";
    cout << endl;
}
