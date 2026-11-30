#ifndef APEXBRIDGE_TEST_CLIENT_H
#define APEXBRIDGE_TEST_CLIENT_H

#include "Arduino.h"

class Client {
public:
    virtual ~Client() = default;
    virtual int connect(const char *, uint16_t) { return 1; }
    virtual size_t print(const char *value) {
        return value ? __builtin_strlen(value) : 0;
    }
    virtual size_t print(const String &value) { return print(value.c_str()); }
    virtual size_t println(const char *value) {
        const size_t written = print(value);
        print("\r\n");
        return written + 2;
    }
    virtual size_t println(const String &value) { return println(value.c_str()); }
    virtual size_t println(size_t value) {
        return println(String(std::to_string(value)).c_str());
    }
    virtual size_t println() { return print("\r\n"); }
    virtual int available() { return 0; }
    virtual int read() { return -1; }
    virtual int connected() { return 0; }
    virtual void stop() {}
};

#endif
