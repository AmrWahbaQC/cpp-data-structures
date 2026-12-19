#pragma once
#include <cstddef>

class DynamicArray {
    private:
        int* data_;
        size_t size_;
        size_t capacity_;

        void resize(size_t newCapacity) {
            if (newCapacity < size_) {
                newCapacity = size_;
            }

            int* newData = new int[newCapacity];
            for (size_t i = 0; i < size_; ++i) {
                newData[i] = data_[i];
            }

            delete[] data_;
            data_ = newData;
            capacity_ = newCapacity;
        }

    public:
        //Constructor & Deconstructor
        DynamicArray(size_t defaultCapacity = 4);
        ~DynamicArray();

        //Main functions
        void pushBack(int value);
        void popBack();
        void insertAt(size_t index, int data);
        void removeFrom(size_t index);
        int getData(size_t index) const;
        void setData(size_t index, int data);

        //search
        int find(int value) const;

        //Getters
        size_t getSize() const;
        size_t getCapacity() const;
        bool isEmpty() const;
        void print() const;
};