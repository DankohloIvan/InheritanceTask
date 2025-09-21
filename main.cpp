#include "Pet.h"
#include "String.h"

int main() {
	// 1

	/*
	Dog dog("Bob");
	Cat cat("May");
	Parrot parrot("Pro");
	*/

	// 2

	// Default String

	/*String string("Hello World!");
	string += String("C++");
	string.print();*/

	// Bit String
	BitString binaryNumber_1("00000001");
	BitString binaryNumber_2("00000010");

	binaryNumber_2 += binaryNumber_1;
	binaryNumber_2 += binaryNumber_1;
	binaryNumber_2 += binaryNumber_1;
	binaryNumber_2 += binaryNumber_1;
	binaryNumber_2 += binaryNumber_1;
	binaryNumber_2 += binaryNumber_1;
	binaryNumber_2.print();
	return 0;
}