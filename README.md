# Library Management System

A console application for managing a small library inventory in C++.

## Features
- Add, list, search and remove books by ID
- Issue and return books with availability checks
- Store records in a local text file

## Run
Compile using a C++11 or newer compiler:

```sh
g++ -std=c++11 main.cpp -o library
./library
```
On Windows, run `library.exe` after compiling. Records are saved to `books.txt` in the working directory.
