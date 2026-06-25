#pragma once

#include <string>

using namespace std;

class FileManager
{
public:
    static void saveToFile(
        const string& filename,
        const string& content);
};