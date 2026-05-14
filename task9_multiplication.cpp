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

    ~String() {
        delete[] data;
    }

    String operator*(size_t count) const {
        String result(length * count, T());

        size_t position = 0;

        for (size_t i = 0; i < count; ++i) {
            for (size_t j = 0; j < length; ++j) {
                result.data[position++] = data[j];
            }
        }

        return result;
    }

    friend String operator*(size_t count, const String& str) {
        return str * count;
    }

    size_t size() const {
        return length;
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> str("ABC");

    String<char> result1 = str * 3;
    String<char> result2 = 2 * str;
    String<char> result3 = str * 0;

    std::cout << "ABC * 3 = " << result1.c_str() << std::endl;
    std::cout << "2 * ABC = " << result2.c_str() << std::endl;
    std::cout << "ABC * 0 = " << result3.c_str() << std::endl;
    std::cout << "Length after multiplication by 0: " << result3.size() << std::endl;

    return 0;
}