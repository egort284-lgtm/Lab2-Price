#include "TextProcessor.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

void TextProcessor::processFile(const std::string& fileName) {
    std::ifstream file(fileName);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file!");
    }

    std::string text;
    std::string sentence;

    while (std::getline(file, text)) {
        sentence += text + " ";
    }

    file.close();

    std::stringstream stream(sentence);
    std::string words[1000];
    int count = 0;

    while (stream >> words[count] && count < 999) {
        count++;
    }

    std::string sentences[100];
    int sentenceCount = 0;
    std::string current;

    for (int i = 0; i < count; i++) {
        current += words[i] + " ";

        char last = words[i][words[i].length() - 1];

        if (last == '.' || last == '!' || last == '?') {
            sentences[sentenceCount++] = current;
            current.clear();
        }
    }

    if (!current.empty()) {
        sentences[sentenceCount++] = current;
    }

    std::cout << "\nSentences in reverse order:\n";

    for (int i = sentenceCount - 1; i >= 0; i--) {
        std::cout << sentences[i] << "\n";
    }
}