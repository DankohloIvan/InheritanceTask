#pragma once

#include <iostream>

class Pet {
	std::string name_;
public:
	Pet(std::string name) : name_(name) {};
};

class Dog : public Pet {
public:
	Dog(std::string name) : Pet(name) {};
};

class Cat : public Pet {
public:
	Cat(std::string name) : Pet(name) {};
};

class Parrot : public Pet {
public:
	Parrot(std::string name) : Pet(name) {};
};