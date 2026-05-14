#include <iostream>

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

    size_t size() const {
        return length;
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> str("Laboratory");

    std::cout << "String: " << str.c_str() << std::endl;
    std::cout << "Length: " << str.size() << std::endl;

    return 0;
}