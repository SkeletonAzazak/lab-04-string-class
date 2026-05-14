#include <iostream>
#include <stdexcept>

template <typename T>
class String {
private:
    T* data;
    size_t length;

public:
    String(const T* symbols) {
        length = 0;

        while (symbols[length] != T()) {
            ++length;
        }

        data = new T[length + 1];

        for (size_t i = 0; i < length; ++i) {
            data[i] = symbols[i];
        }

        data[length] = T();
    }

    ~String() {
        delete[] data;
    }

    T& operator[](size_t index) {
        if (index >= length) {
            throw std::out_of_range("Index is out of range");
        }

        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= length) {
            throw std::out_of_range("Index is out of range");
        }

        return data[index];
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> str("Hello");

    std::cout << "Before change: " << str.c_str() << std::endl;

    str[1] = 'a';
    str[4] = '!';

    std::cout << "After change: " << str.c_str() << std::endl;

    return 0;
}