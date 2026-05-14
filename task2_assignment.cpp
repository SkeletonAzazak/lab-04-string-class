#include <iostream>
#include <utility>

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

    String& operator=(String&& other) noexcept {
        if (this != &other) {
            delete[] data;

            data = other.data;
            length = other.length;

            other.data = nullptr;
            other.length = 0;
        }

        return *this;
    }

    ~String() {
        delete[] data;
    }

    const T* c_str() const {
        return data;
    }
};

int main() {
    String<char> first("Hello");
    String<char> second("World");

    second = first;
    std::cout << "After copy assignment: " << second.c_str() << std::endl;

    String<char> third;
    third = std::move(first);
    std::cout << "After move assignment: " << third.c_str() << std::endl;

    return 0;
}