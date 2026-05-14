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

    String(size_t count, const T& symbol) : data(new T[count + 1]), length(count) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = symbol;
        }

        data[length] = T();
    }

    String(const String& other) : data(new T[other.length + 1]), length(other.length) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = other.data[i];
        }

        data[length] = T();
    }

    String& operator=(const String& other) {
        if (this != &other) {
            delete[] data;

            length = other.length;
            data = new T[length + 1];

            for (size_t i = 0; i < length; ++i) {
                data[i] = other.data[i];
            }

            data[length] = T();
        }

        return *this;
    }

    ~String() {
        delete[] data;
    }

    String operator+(const String& other) const {
        String result(length + other.length, T());

        for (size_t i = 0; i < length; ++i) {
            result.data[i] = data[i];
        }

        for (size_t i = 0; i < other.length; ++i) {
            result.data[length + i] = other.data[i];
        }

        return result;
    }

    String operator+(const T& symbol) const {
        String result(length + 1, T());

        for (size_t i = 0; i < length; ++i) {
            result.data[i] = data[i];
        }

        result.data[length] = symbol;
        return result;
    }

    friend String operator+(const T& symbol, const String& str) {
        String result(str.length + 1, T());

        result.data[0] = symbol;

        for (size_t i = 0; i < str.length; ++i) {
            result.data[i + 1] = str.data[i];
        }

        return result;
    }

    String& operator+=(const String& other) {
        *this = *this + other;
        return *this;
    }

    String& operator+=(const T& symbol) {
        *this = *this + symbol;
        return *this;
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> first("Hello");
    String<char> second("World");

    String<char> result = first + String<char>(", ") + second + '!';
    String<char> leftAdded = '[' + first;

    std::cout << "Concatenation: " << result.c_str() << std::endl;
    std::cout << "Added symbol from left: " << leftAdded.c_str() << std::endl;

    result += ' ';
    result += String<char>("Test");

    std::cout << "After +=: " << result.c_str() << std::endl;

    return 0;
}