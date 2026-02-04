#include <iostream>
#include <fstream>
#include <map>
#include <string>

void readText(const std::string& fileName, std::map<std::string, int>& words) 
{
    std::ifstream file(fileName);
    std::string word;

    if (!file.is_open()) 
    {
        std::cout << "File error" << std::endl;
        return;
    }

    while (file >> word) 
    {
        words[word] = words[word] + 1;
    }

    file.close();
}

void printAllWords(const std::map<std::string, int>& words) 
{
    for (std::pair<const std::string, int> p : words) 
    {
        std::cout << p.first << " : " << p.second << std::endl;
    }
}

std::string findMostFrequent(const std::map<std::string, int>& words, int& maxCount) 
{
    std::string result;
    maxCount = 0;

    for (std::pair<const std::string, int> p : words) 
    {
        if (p.second > maxCount) 
        {
            maxCount = p.second;
            result = p.first;
        }
    }

    return result;
}

void writeResult(const std::string& fileName,const std::map<std::string, int>& words,const std::string& mostWord,int count) 
{

    std::ofstream file(fileName);

    for (std::pair<const std::string, int> p : words) 
    {
        file << p.first << " : " << p.second << std::endl;
    }

    file << "\nMost frequent word: " << mostWord << " (" << count << ")" << std::endl;

    file.close();
}

int main() {
    std::map<std::string, int> words;
    int maxCount;

    readText("input.txt", words);

    printAllWords(words);

    std::string mostWord = findMostFrequent(words, maxCount);

    std::cout << "\nMost frequent word: " << mostWord << " (" << maxCount << ")" << std::endl;

    writeResult("output.txt", words, mostWord, maxCount);

    return 0;
}