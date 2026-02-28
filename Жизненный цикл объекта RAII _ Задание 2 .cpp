#include <iostream>

class smart_array {
private:
    int* data;
    int size;
    int capacity;

public:

    smart_array(int cap) {
        capacity = cap;
        size = 0;
        data = new int[capacity];
        std::cout << "Конструктор: создан массив вместимостью " << capacity << std::endl;
    }


    smart_array(const smart_array& other) {
        std::cout << "Конструктор копирования" << std::endl;
        capacity = other.capacity;
        size = other.size;

        data = new int[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }


    smart_array& operator=(const smart_array& other) {
        std::cout << "Оператор присваивания" << std::endl;


        if (this == &other) {
            return *this;
        }


        delete[] data;


        capacity = other.capacity;
        size = other.size;

        data = new int[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }

        return *this;
    }


    ~smart_array() {
        std::cout << "Деструктор: освобождаем память" << std::endl;
        delete[] data;
    }


    void add_element(int value) {
        if (size >= capacity) {

            int new_capacity = capacity * 2;
            int* new_data = new int[new_capacity];

            for (int i = 0; i < size; i++) {
                new_data[i] = data[i];
            }

            delete[] data;
            data = new_data;
            capacity = new_capacity;

            std::cout << "Массив расширен до " << capacity << std::endl;
        }

        data[size] = value;
        size++;
    }

    int get_element(int index) {
        if (index < 0 || index >= size) {
            std::cout << "Ошибка: индекс " << index << " за пределами массива!" << std::endl;
            return -1;
        }
        return data[index];
    }


    void print() {
        std::cout << "Массив (размер=" << size << ", вместимость=" << capacity << "): ";
        for (int i = 0; i < size; i++) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
};

int main() {

    smart_array arr(5);
    arr.add_element(1);
    arr.add_element(4);
    arr.add_element(155);

    std::cout << "arr до присваивания: ";
    arr.print();

    smart_array new_array(2);
    new_array.add_element(44);
    new_array.add_element(34);

    std::cout << "new_array: ";
    new_array.print();


    std::cout << "\nВыполняем arr = new_array:" << std::endl;
    arr = new_array;

    std::cout << "\narr после присваивания: ";
    arr.print();

    std::cout << "new_array после присваивания: ";
    new_array.print();


    std::cout << "\nДобавляем 999 в arr:" << std::endl;
    arr.add_element(999);

    std::cout << "arr: ";
    arr.print();
    std::cout << "new_array: ";
    new_array.print();

    std::cout << std::endl;
    return 0;
}
