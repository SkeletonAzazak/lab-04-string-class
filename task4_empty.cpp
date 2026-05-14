#include <iostream>

template <typename T>
class String {
private:
    T* data;
    size_t length;

public:
    String() : data(new T[1]), length(0) {
        data[0] = T();
    }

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

    bool empty() const {
        return length == 0;
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> str1;
    String<char> str2("Hello");

    std::cout << "str1 is empty: " << (str1.empty() ? "yes" : "no") << std::endl;
    std::cout << "str2 is empty: " << (str2.empty() ? "yes" : "no") << std::endl;

    return 0;
}