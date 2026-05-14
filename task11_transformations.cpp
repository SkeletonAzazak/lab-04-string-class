#include <iostream>

template <typename T>
class Transformer {
public:
    virtual T operator()(T value) const = 0;
    virtual ~Transformer() = default;
};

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

    String(const String& other) : data(new T[other.length + 1]), length(other.length) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = other.data[i];
        }

        data[length] = T();
    }

    ~String() {
        delete[] data;
    }

    template <typename Function>
    void transformStatic(Function function) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = function(data[i]);
        }
    }

    template <typename Function>
    String transformedStatic(Function function) const {
        String result(*this);
        result.transformStatic(function);
        return result;
    }

    void transformDynamic(const Transformer<T>& transformer) {
        for (size_t i = 0; i < length; ++i) {
            data[i] = transformer(data[i]);
        }
    }

    String transformedDynamic(const Transformer<T>& transformer) const {
        String result(*this);
        result.transformDynamic(transformer);
        return result;
    }

    const T* c_str() const {
        return data;
    }
};

class ToUpperDynamic : public Transformer<char> {
public:
    char operator()(char value) const override {
        if (value >= 'a' && value <= 'z') {
            return value - 'a' + 'A';
        }

        return value;
    }
};

class ToLowerDynamic : public Transformer<char> {
public:
    char operator()(char value) const override {
        if (value >= 'A' && value <= 'Z') {
            return value - 'A' + 'a';
        }

        return value;
    }
};

struct ReplaceLStatic {
    char operator()(char value) const {
        if (value == 'l') {
            return '*';
        }

        return value;
    }
};

int main() {
    String<char> str("Hello World");

    std::cout << "Original: " << str.c_str() << std::endl;

    String<char> changedStatic = str.transformedStatic(ReplaceLStatic());
    std::cout << "Static polymorphism, new string: " << changedStatic.c_str() << std::endl;

    str.transformStatic(ReplaceLStatic());
    std::cout << "Static polymorphism, in place: " << str.c_str() << std::endl;

    String<char> second("Hello World");

    ToUpperDynamic upper;
    ToLowerDynamic lower;

    String<char> upperString = second.transformedDynamic(upper);
    std::cout << "Dynamic polymorphism, new string: " << upperString.c_str() << std::endl;

    second.transformDynamic(lower);
    std::cout << "Dynamic polymorphism, in place: " << second.c_str() << std::endl;

    return 0;
}