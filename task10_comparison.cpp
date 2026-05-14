#include <iostream>
#include <algorithm>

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

    bool operator==(const String& other) const {
        if (length != other.length) {
            return false;
        }

        for (size_t i = 0; i < length; ++i) {
            if (!(data[i] == other.data[i])) {
                return false;
            }
        }

        return true;
    }

    bool operator!=(const String& other) const {
        return !(*this == other);
    }

    bool operator<(const String& other) const {
        size_t minLength = std::min(length, other.length);

        for (size_t i = 0; i < minLength; ++i) {
            if (data[i] < other.data[i]) {
                return true;
            }

            if (other.data[i] < data[i]) {
                return false;
            }
        }

        return length < other.length;
    }

    bool operator>(const String& other) const {
        return other < *this;
    }

    bool operator<=(const String& other) const {
        return !(*this > other);
    }

    bool operator>=(const String& other) const {
        return !(*this < other);
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> str1("Apple");
    String<char> str2("Banana");
    String<char> str3("Apple");

    std::cout << "str1 == str2: " << (str1 == str2 ? "true" : "false") << std::endl;
    std::cout << "str1 != str2: " << (str1 != str2 ? "true" : "false") << std::endl;
    std::cout << "str1 == str3: " << (str1 == str3 ? "true" : "false") << std::endl;

    std::cout << "str1 < str2: " << (str1 < str2 ? "true" : "false") << std::endl;
    std::cout << "str2 > str1: " << (str2 > str1 ? "true" : "false") << std::endl;
    std::cout << "str1 <= str3: " << (str1 <= str3 ? "true" : "false") << std::endl;
    std::cout << "str1 >= str3: " << (str1 >= str3 ? "true" : "false") << std::endl;

    return 0;
}