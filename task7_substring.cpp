#include <iostream>
#include <algorithm>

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

    String(const T* begin, const T* end) {
        length = end - begin;
        data = new T[length + 1];

        for (size_t i = 0; i < length; ++i) {
            data[i] = begin[i];
        }

        data[length] = T();
    }

    String(const String& other) : data(new T[other.length + 1]), length(other.length) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = other.data[i];
        }

        data[length] = T();
    }

    ~String() {
        delete[] data;
    }

    String substr(size_t start, size_t count) const {
        if (start >= length) {
            return String();
        }

        size_t realCount = std::min(count, length - start);
        return String(data + start, data + start + realCount);
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> str("Hello, World!");

    String<char> part = str.substr(7, 5);

    std::cout << "Original string: " << str.c_str() << std::endl;
    std::cout << "Substring: " << part.c_str() << std::endl;

    return 0;
}