#ifndef APEXBRIDGE_TEST_ARDUINO_H
#define APEXBRIDGE_TEST_ARDUINO_H

#include <stddef.h>
#include <stdint.h>
#include <string>

class String {
public:
    String() = default;
    String(const char *value) : value_(value ? value : "") {}
    String(const std::string &value) : value_(value) {}

    size_t length() const { return value_.length(); }
    const char *c_str() const { return value_.c_str(); }
    int indexOf(const char *value) const {
        const size_t position = value_.find(value);
        return position == std::string::npos ? -1 : static_cast<int>(position);
    }
    bool reserve(size_t size) {
        value_.reserve(size);
        return true;
    }
    bool concat(char value) {
        value_ += value;
        return true;
    }
    bool concat(const char *value) {
        value_ += value;
        return true;
    }
    bool concat(const char *value, size_t size) {
        value_.append(value, size);
        return true;
    }
    String &operator+=(const String &value) {
        value_ += value.value_;
        return *this;
    }
    String &operator+=(const char *value) {
        value_ += value;
        return *this;
    }
    String &operator+=(char value) {
        value_ += value;
        return *this;
    }

    friend String operator+(const String &left, const String &right) {
        return String(left.value_ + right.value_);
    }
    friend String operator+(const String &left, const char *right) {
        return String(left.value_ + right);
    }
    friend String operator+(const char *left, const String &right) {
        return String(left + right.value_);
    }

private:
    std::string value_;
};

class TestSerial {
public:
    void println(const String &) {}
};

static TestSerial Serial;

inline unsigned long millis() {
    static unsigned long tick = 0;
    return tick++;
}

#define F(value) value

#endif
