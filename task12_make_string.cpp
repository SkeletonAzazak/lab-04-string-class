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

    String(const T* begin, const T* end) {
        length = end - begin;
        data = new T[length + 1];

        for (size_t i = 0; i < length; ++i) {
            data[i] = begin[i];
        }

        data[length] = T();
    }

    ~String() {
        delete[] data;
    }

    size_t size() const {
        return length;
    }

    const T& operator[](size_t index) const {
        return data[index];
    }

    const T* c_str() const {
        return data;
    }
};

template <typename T>
String<T> makeString(const T* begin) {
    return String<T>(begin);
}

template <typename T>
String<T> makeString(const T* begin, const T* end) {
    return String<T>(begin, end);
}

int main() {
    char word[] = "Hello";
    auto str1 = makeString(word);

    std::cout << "String from char array: " << str1.c_str() << std::endl;

    int numbers[] = { 1, 2, 3, 4, 5 };
    auto str2 = makeString(numbers, numbers + 5);

    std::cout << "String from int array: ";
    for (size_t i = 0; i < str2.size(); ++i) {
        std::cout << str2[i] << " ";
    }

    return 0;
}