#include "FileManager.h"

#include <fstream>

void FileManager::saveToFile(
    const string& filename,
    const string& content)
{
    ofstream file(filename);

    if (file.is_open())
    {
        file << content;
        file.close();
    }
}