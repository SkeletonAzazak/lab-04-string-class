#include <iostream>
#include <stdexcept>

template <typename T>
class String {
private:
    T* data;
    size_t length;

public:
    String() : data(new T[1]), length(0) {
        data[0] = T();
    }

    String(const String& other) : data(new T[other.length + 1]), length(other.length) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = other.data[i];
        }
        data[length] = T();
    }

    String(String&& other) noexcept : data(other.data), length(other.length) {
        other.data = nullptr;
        other.length = 0;
    }

    String(size_t count, const T& symbol) : data(new T[count + 1]), length(count) {
        for (size_t i = 0; i < count; ++i) {
            data[i] = symbol;
        }
        data[length] = T();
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
        if (begin > end) {
            throw std::invalid_argument("Початок масиву не може бути після кінця");
        }

        length = end - begin;
        data = new T[length + 1];

        for (size_t i = 0; i < length; ++i) {
            data[i] = begin[i];
        }

        data[length] = T();
    }

    template <typename U>
    String(const String<U>& other) : data(new T[other.size() + 1]), length(other.size()) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = static_cast<T>(other[i]);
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

    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }
};

int main() {
    String<char> str1;
    String<char> str2("Hello");
    String<char> str3(5, 'A');

    char arr[] = { 'W', 'o', 'r', 'l', 'd' };
    String<char> str4(arr, arr + 5);

    String<int> str5(str3);

    std::cout << "str2: " << str2.c_str() << std::endl;
    std::cout << "str3: " << str3.c_str() << std::endl;
    std::cout << "str4: " << str4.c_str() << std::endl;

    std::cout << "str5 as int codes: ";
    for (size_t i = 0; i < str5.size(); ++i) {
        std::cout << str5[i] << " ";
    }

    return 0;
}