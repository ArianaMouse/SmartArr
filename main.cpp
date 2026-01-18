#include <iostream>
#include <stdexcept>

class smart_array {
private:
    int* data;
    size_t size;
    size_t capacity;

    void resize() {
        std::cout << "Int()" << std::endl; //Освобождаем памяти на свободу.
        capacity *= 2;
        int* new_data = new int[capacity];

        for (size_t i = 0; i < size; i++) {
            new_data[i] = data[i];
        }

        delete[] data;
        data = new_data;
        std::cout << "Int(" << capacity << ")" << std::endl; //Обновление памяти.
    }

public:
    smart_array(size_t initial_capacity) : size(0), capacity(initial_capacity) {
        std::cout << "Int(" << capacity << ")" << std::endl;
        data = new int[capacity];
    }

    ~smart_array() {
        std::cout << "Int()" << std::endl;
        delete[] data;
    }

    void add_element(int value) {
        if (size >= capacity) {
            resize();
        }
        data[size++] = value;
    }

    int get_element(size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
};

void demonstrate_memory_management() {
    {
        smart_array arr(3);
        arr.add_element(1);
        arr.add_element(2);
        arr.add_element(3);
        arr.add_element(4);
        arr.add_element(5);
    }
}

int main() {
    try {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.add_element(14);
        arr.add_element(15);
        std::cout << arr.get_element(1) << std::endl;
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << std::endl;
    }

    demonstrate_memory_management();

    return 0;
}