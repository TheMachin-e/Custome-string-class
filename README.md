# Custom String Class

A small C++ learning project that implements a string class using a dynamically
allocated character array. It demonstrates constructors, copy construction,
operator overloading, and several string-manipulation functions.

## Requirements

- A C++ compiler such as `g++` or `clang++`

## Build and run

From the project directory, compile the source file and run the executable:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic string_class.cpp -o string_class
./string_class
```

## What it includes

The `String` class currently provides:

- Default and C-string constructors, a copy constructor, and a destructor
- Assignment, concatenation (`+`), and indexed character access (`[]`)
- Equality and ordering comparisons, plus the logical-not operator
- Stream insertion and extraction
- Free functions for length, copying, concatenation, comparison, reversing,
  changing letter case, finding characters, and finding a substring

Most examples in `main()` are commented out; uncomment or change them to try
other operations.

## Example

The following illustrates the class usage (add it to `main()` in place of or
alongside the existing demo):

```cpp
String greeting("Hello");
String name("world");
String message = greeting + name;

cout << message << '\n';
cout << strstr(message, "world") << '\n';
```

## Notes

This is an educational example, not a production-ready replacement for
`std::string`. It uses raw pointers, and indexed access does not check bounds.
Some functions also need further testing and correction before they are safe
for general use; in particular, avoid `strncat` until its buffer sizing and
null termination are fixed. Prefer `std::string` for application code.
