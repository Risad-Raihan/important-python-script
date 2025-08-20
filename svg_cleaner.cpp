#include <iostream>
#include <fstream>
#include <string>

std::string removeHrefFromSvg(const std::string& content) {
    std::string result = content;
    
    // Remove href="..."
    size_t pos = 0;
    while ((pos = result.find("href=\"", pos)) != std::string::npos) {
        size_t end = result.find("\"", pos + 6);
        if (end != std::string::npos) {
            result.erase(pos, end - pos + 1);
        } else {
            pos += 6;
        }
    }
    
    // Remove href='...'
    pos = 0;
    while ((pos = result.find("href='", pos)) != std::string::npos) {
        size_t end = result.find("'", pos + 6);
        if (end != std::string::npos) {
            result.erase(pos, end - pos + 1);
        } else {
            pos += 6;
        }
    }
    
    // Remove xlink:href="..."
    pos = 0;
    while ((pos = result.find("xlink:href=\"", pos)) != std::string::npos) {
        size_t end = result.find("\"", pos + 12);
        if (end != std::string::npos) {
            result.erase(pos, end - pos + 1);
        } else {
            pos += 12;
        }
    }
    
    // Remove xlink:href='...'
    pos = 0;
    while ((pos = result.find("xlink:href='", pos)) != std::string::npos) {
        size_t end = result.find("'", pos + 12);
        if (end != std::string::npos) {
            result.erase(pos, end - pos + 1);
        } else {
            pos += 12;
        }
    }
    
    return result;
}

int main() {
    std::ifstream inFile("test.svg");
    if (!inFile) {
        std::cout << "Error: Cannot open test.svg" << std::endl;
        return 1;
    }
    
    std::string content;
    std::string line;
    while (std::getline(inFile, line)) {
        content += line + "\n";
    }
    inFile.close();
    
    std::string cleaned = removeHrefFromSvg(content);
    
    std::ofstream outFile("output.svg");
    if (!outFile) {
        std::cout << "Error: Cannot create output.svg" << std::endl;
        return 1;
    }
    
    outFile << cleaned;
    outFile.close();
    
    std::cout << "Done! Created output.svg" << std::endl;
    return 0;
}