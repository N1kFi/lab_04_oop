#ifndef ARRAY_H
#define ARRAY_H

#include <memory>
#include <stdexcept>
#include <algorithm>
#include <utility>

template<class T>
class Array {
private:
    std::shared_ptr<T[]> data_ptr;
    size_t current_size;
    size_t current_capacity;

    void resizeCapacity(size_t new_capacity) {
        if (new_capacity <= current_capacity) {
            return;
        }
        
        std::shared_ptr<T[]> new_data = std::shared_ptr<T[]>(new T[new_capacity], std::default_delete<T[]>());
        
        if (data_ptr != nullptr) {
            for (size_t i = 0; i < current_size; ++i) {
                new_data[i] = std::move(data_ptr[i]);
            }
        }
        
        data_ptr = new_data;
        current_capacity = new_capacity;
    }

public:
    Array() : data_ptr(nullptr), current_size(0), current_capacity(0) {}
    
    explicit Array(size_t initial_capacity) 
        : data_ptr(std::shared_ptr<T[]>(new T[initial_capacity], std::default_delete<T[]>())),
          current_size(0), 
          current_capacity(initial_capacity) {}
    
    Array(const Array& other) 
        : data_ptr(std::shared_ptr<T[]>(new T[other.current_capacity], std::default_delete<T[]>())),
          current_size(other.current_size),
          current_capacity(other.current_capacity) {
        for (size_t i = 0; i < current_size; ++i) {
            data_ptr[i] = other.data_ptr[i];
        }
    }
    
    Array& operator=(const Array& other) {
        if (this != &other) {
            std::shared_ptr<T[]> new_data = std::shared_ptr<T[]>(new T[other.current_capacity], std::default_delete<T[]>());
            
            for (size_t i = 0; i < other.current_size; ++i) {
                new_data[i] = other.data_ptr[i];
            }
            
            data_ptr = new_data;
            current_size = other.current_size;
            current_capacity = other.current_capacity;
        }
        return *this;
    }
    
    Array(Array&& other) noexcept 
        : data_ptr(std::move(other.data_ptr)),
          current_size(other.current_size),
          current_capacity(other.current_capacity) {
        other.current_size = 0;
        other.current_capacity = 0;
    }
    
    Array& operator=(Array&& other) noexcept {
        if (this != &other) {
            data_ptr = std::move(other.data_ptr);
            current_size = other.current_size;
            current_capacity = other.current_capacity;
            
            other.current_size = 0;
            other.current_capacity = 0;
        }
        return *this;
    }
    
    void pushBack(const T& element) {
        if (current_size >= current_capacity) {
            size_t new_capacity = (current_capacity == 0) ? 1 : current_capacity * 2;
            resizeCapacity(new_capacity);
        }
        data_ptr[current_size] = element;
        ++current_size;
    }
    
    void pushBack(T&& element) {
        if (current_size >= current_capacity) {
            size_t new_capacity = (current_capacity == 0) ? 1 : current_capacity * 2;
            resizeCapacity(new_capacity);
        }
        data_ptr[current_size] = std::move(element);
        ++current_size;
    }
    
    void removeAt(size_t index) {
        if (index >= current_size || data_ptr == nullptr) {
            throw std::out_of_range("Index out of range");
        }
        
        for (size_t i = index; i < current_size - 1; ++i) {
            data_ptr[i] = std::move(data_ptr[i + 1]);
        }
        --current_size;
    }
    
    T& operator[](size_t index) {
        if (index >= current_size || data_ptr == nullptr) {
            throw std::out_of_range("Index out of range");
        }
        return data_ptr[index];
    }
    
    const T& operator[](size_t index) const {
        if (index >= current_size || data_ptr == nullptr) {
            throw std::out_of_range("Index out of range");
        }
        return data_ptr[index];
    }
    
    size_t size() const {
        return current_size;
    }
    
    size_t capacity() const {
        return current_capacity;
    }
    
    bool empty() const {
        return current_size == 0;
    }
    
    void clear() {
        current_size = 0;
    }
};

#endif // ARRAY_H

