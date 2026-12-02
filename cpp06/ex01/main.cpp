#include "Serializer.hpp"
#include <iostream>

int main()
{
    Data data;
    data.name = "John";
    data.age = 42;

    uintptr_t raw = Serializer::serialize(&data);
    Data* ptr = Serializer::deserialize(raw);

    std::cout << "Original pointer: " << &data << std::endl;
    std::cout << "Deserialized pointer: " << ptr << std::endl;
    std::cout << "Name: " << ptr->name << ", Age: " << ptr->age << std::endl;

    return 0;
}
