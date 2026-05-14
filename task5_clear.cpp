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

    void clear() {
        delete[] data;

        data = new T[1];
        data[0] = T();
        length = 0;
    }

    bool empty() const {
        return length == 0;
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> str("Hello");

    std::cout << "Before clear: " << str.c_str() << std::endl;

    str.clear();

    std::cout << "After clear: " << str.c_str() << std::endl;
    std::cout << "Is empty: " << (str.empty() ? "yes" : "no") << std::endl;

    return 0;
}