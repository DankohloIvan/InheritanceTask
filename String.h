#pragma once

#include <cstring>
#include <iostream>

class String {
protected:
    char* str_;
public:
    String() : str_(nullptr) {}

    String(const char* str) {
        if (str) {
            size_t len = std::strlen(str) + 1;
            str_ = new char[len];
            strcpy_s(str_, len, str);
        }
        else {
            str_ = nullptr;
        }
    }

    String(const String& other) {
        if (other.str_) {
            size_t len = std::strlen(other.str_) + 1;
            str_ = new char[len];
            strcpy_s(str_, len, other.str_);
        }
        else {
            str_ = nullptr;
        }
    }

    String& operator=(const String& other) {
        if (this == &other) return *this;
        delete[] str_;
        if (other.str_) {
            size_t len = std::strlen(other.str_) + 1;
            str_ = new char[len];
            strcpy_s(str_, len, other.str_);
        }
        else {
            str_ = nullptr;
        }
        return *this;
    }

    ~String() {
        delete[] str_;
    }

    int length() const {
        if (str_) {
            return std::strlen(str_);
        }
        else {
            return 0;
        }
    }

    void clear() {
        delete[] str_;
        str_ = nullptr;
    }

    String operator+(const String& other) const {
        String result(*this);
        result += other;
        return result;
    }

    String& operator+=(const String& other) {
        if (!other.str_) {
            return *this;
        }
        int len1 = length();
        int len2 = other.length();
        char* newStr = new char[len1 + len2 + 1];
        if (str_) {
            strcpy_s(newStr, len1 + 1, str_);
        }
        else {
            newStr[0] = '\0';
        }
        strcat_s(newStr, len1 + len2 + 1, other.str_);
        delete[] str_;
        str_ = newStr;
        return *this;
    }

    bool operator==(const String& other) const {
        if (str_ == nullptr && other.str_ == nullptr) {
            return true;
        }
        if (str_ == nullptr || other.str_ == nullptr) {
            return false;
        }
        return std::strcmp(str_, other.str_) == 0;
    }

    bool operator!=(const String& other) const {
        return !(*this == other);
    }

    void print() const {
        if (str_) {
            std::cout << str_;
        }
        else {
            std::cout << "(null)";
        }
    }

    void placeValueInIndex(int index, char value) {
        str_[index] = value;
    }
};


class BitString : public String {
    bool isValidBinary(const char* str) {
        if (!str) {
            return false;
        }
        for (size_t i = 0; str[i]; i++) {
            if (str[i] != '0' && str[i] != '1') {
                return false;
            }
        }
        return true;
    }

    void toTwosComplement() {
        if (!str_ || str_[0] == '0') {
            return;
        }
        int len = std::strlen(str_);

        for (int i = 0; i < len; i++){
            if (str_[i] == '0') {
                str_[i] = '1';
            }
            else {
                str_[i] = '0';
            }
        }

        for (int i = len - 1; i >= 0; i--) {
            if (str_[i] == '0') { 
                str_[i] = '1';
                break; 
            }
            else {
                str_[i] = '0';
            }
        }
    }

public:
    BitString() : String() {}

    BitString(const char* str) {
        if (isValidBinary(str)) {
            size_t len = std::strlen(str) + 1;
            str_ = new char[len];
            strcpy_s(str_, len, str);
        }
        else {
            str_ = nullptr;
        }
    }

    BitString(const BitString& other) : String(other) {}

    BitString& operator=(const BitString& other) {
        String::operator=(other);
        return *this;
    }

    ~BitString() {}

    void negate() {
        if (!str_ || length() == 0) {
            return;
        }
        toTwosComplement();
    }

    int getDecimal() const {
        int len = length();
        int decimal = 0;
        for (int i = len - 1; i >= 0; --i) {
            int number;
            char value = str_[abs(i - len + 1)];
            if (value == '1'){
                number = 1;
            }
            else {
                number = 0;
            }

            decimal += std::pow(2, i) * number;
            /*std::cout << "2^" << i << "x" << number << " + ";*/
        }
        std::cout << "= ";
        return decimal;
    }

    void setBinaryByDecimal(int decimal) {
        if (decimal == 0) {
            delete[] str_;
            str_ = new char[2];
            str_[0] = '0';
            str_[1] = '\0';
            return;
        }

        int n = decimal;
        int len = 0;

        while (n != 0) {
            ++len;
            n /= 2;
        }

        char* newStr = new char[len + 1];

        n = decimal;
        for (int i = len - 1; i >= 0; --i) {
            newStr[i] = '0' + (n % 2);
            n /= 2;
        }
        newStr[len] = '\0';

        delete[] str_;
        str_ = newStr;
    }


    BitString& operator+=(const BitString& other) {
        int decimalResult = getDecimal() + other.getDecimal();
        setBinaryByDecimal(decimalResult);
        return *this;
    }

    BitString operator+(const BitString& other) const {
        BitString binaryResult;
        int decimalResult = getDecimal() + other.getDecimal();
        binaryResult.setBinaryByDecimal(decimalResult);
        return binaryResult;
    }
};
