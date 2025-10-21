#include <iostream>
#include <fstream>
#include "Directory.h"

int main()
{
    const std::string fileName = "directory.txt";
    std::fstream file(fileName, std::ios::app | std::ios::in | std::ios::out);
    if (!file.is_open())
    {
        std::cout << "File: " << fileName << " didn't open\n";
        return -1;
    }
    Directory directory;
    const size_t SIZE{ 2 };
    Directory directryArr[SIZE]
    {
        {"Apple Co.", "Tim Cook", "1-123-456-1234", "One Apple Park Way, Cupertino", "Technology company"},
        {"Valve", "Gabe Newell", "2-345-678-2345", "Bellevue, Washington", "Video game developer"}
    };

    // Adding array to file
    //for (int i{}; i < SIZE; ++i)
    //{
    //    file << directryArr[i] << std::endl;
    //}
    directory.print(file);

    std::cout << "\n\n";
    directory.find(file, "2-345-678-2345");

    std::cout << "\n\n";
    directory.find(file, "Zuckerberg");


    //directory.add(file);

    std::cout << "\n\n";
    directory.find(file, "Larry Page");

    file.close();
}