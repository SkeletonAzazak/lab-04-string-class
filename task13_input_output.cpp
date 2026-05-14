#include <iostream>
#include <string>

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

    const T* c_str() const {
        return data;
    }
};

std::ostream& operator<<(std::ostream& out, const String<char>& str) {
    out << str.c_str();
    return out;
}

std::istream& operator>>(std::istream& in, String<char>& str) {
    std::string temp;
    in >> temp;

    str = String<char>(temp.c_str());

    return in;
}

int main() {
    String<char> str;

    std::cout << "Enter string: ";
    std::cin >> str;

    std::cout << "You entered: " << str << std::endl;

    return 0;
}