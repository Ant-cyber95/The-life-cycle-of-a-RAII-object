#include <iostream>
#include <stdexcept> 

class SmartArray 
{
private:
    int* data;
    size_t capacity; 
    size_t size;   
    static const size_t DEFAULT_CAPACITY = 10;

    
    void resize() {
         (или до DEFAULT_CAPACITY, если capacity = 0)
        size_t new_capacity = (capacity == 0) ? DEFAULT_CAPACITY : capacity * 2;
        int* new_data = new int[new_capacity];
        
       
        for (size_t i = 0; i < size; ++i) {
            new_data[i] = data[i];
        }
        
       
        delete[] data;
        

        data = new_data;
        capacity = new_capacity;
        
        std::cout << "Массив расширен. Новая вместимость: " << capacity << std::endl;
    }

public:
   
    explicit SmartArray(size_t initial_capacity = DEFAULT_CAPACITY) 
        : capacity(initial_capacity), size(0) {
        if (initial_capacity == 0) {
            data = nullptr;
        } else {
            data = new int[capacity];
        }
        std::cout << "Создан SmartArray с вместимостью: " << capacity << std::endl;
    }


    SmartArray(const SmartArray& other) 
        : capacity(other.capacity), size(other.size) {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
        std::cout << "Вызван конструктор копирования" << std::endl;
    }


    SmartArray& operator=(const SmartArray& other) {
        if (this != &other) { 

            delete[] data;
            

            capacity = other.capacity;
            size = other.size;
            data = new int[capacity];
            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        std::cout << "Вызван оператор присваивания" << std::endl;
        return *this;
    }


    ~SmartArray() {
        delete[] data;
        std::cout << "SmartArray уничтожен, память освобождена" << std::endl;
    }

    void add(int value) {

        if (size >= capacity) {
            resize();
        }
        
        data[size] = value;
        size++;
        std::cout << "Добавлен элемент: " << value << std::endl;
    }


    int get(size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }

 
    int& operator[](size_t index) {
        if (index >= size) {
            throw std::out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }


    const int& operator[](size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Индекс выходит за границы массива");
        }
        return data[index];
    }


    size_t getSize() const {
        return size;
    }


    size_t getCapacity() const {
        return capacity;
    }


    void print() const {
        std::cout << "Массив (размер: " << size << ", вместимость: " << capacity << "): ";
        if (size == 0) {
            std::cout << "пуст";
        } else {
            for (size_t i = 0; i < size; ++i) {
                std::cout << data[i];
                if (i < size - 1) {
                    std::cout << ", ";
                }
            }
        }
        std::cout << std::endl;
    }
};


void demonstrateSmartArray() {
    std::cout << "=== Демонстрация работы SmartArray ===" << std::endl;
    

    std::cout << "\n1. Создание SmartArray с вместимостью 5:" << std::endl;
    SmartArray arr(5);
    arr.print();
    

    std::cout << "\n2. Добавление элементов:" << std::endl;
    for (int i = 1; i <= 7; ++i) {
        arr.add(i * 10);
        arr.print();
    }
    

    std::cout << "\n3. Получение элементов по индексу:" << std::endl;
    try {
        std::cout << "arr.get(0) = " << arr.get(0) << std::endl;
        std::cout << "arr.get(3) = " << arr.get(3) << std::endl;
        std::cout << "arr[5] = " << arr[5] << std::endl;

        std::cout << "arr.get(10) = " << arr.get(10) << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }
    

    std::cout << "\n4. Изменение элемента через оператор []:" << std::endl;
    arr[2] = 999;
    std::cout << "arr[2] изменен на 999" << std::endl;
    arr.print();
    

    std::cout << "\n5. Демонстрация копирования:" << std::endl;
    SmartArray arr2 = arr; // Конструктор копирования
    std::cout << "Скопированный массив:" << std::endl;
    arr2.print();
    

    std::cout << "\n6. Демонстрация присваивания:" << std::endl;
    SmartArray arr3(3);
    arr3 = arr; // Оператор присваивания
    std::cout << "Присвоенный массив:" << std::endl;
    arr3.print();
}


int main() {
    try {
        demonstrateSmartArray();
        

        std::cout << "\n\n=== Дополнительный тест ===" << std::endl;
        SmartArray testArr(3);
        
        testArr.add(100);
        testArr.add(200);
        testArr.add(300);
        testArr.add(400); 
        
        std::cout << "\nПопытка доступа к недопустимому индексу:" << std::endl;
        try {
            int value = testArr[10]; 
        } catch (const std::out_of_range& e) {
            std::cout << "Перехвачено исключение: " << e.what() << std::endl;
        }
        

        std::cout << "\nСоздание пустого массива:" << std::endl;
        SmartArray emptyArr(0);
        emptyArr.add(42); 
        
    } catch (const std::exception& e) {
        std::cerr << "Произошла ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\nПрограмма завершена успешно." << std::endl;
    return 0;
}
