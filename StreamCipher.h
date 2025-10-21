#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <iomanip>
#include <stdexcept>

class StreamCipher {
public:
    explicit StreamCipher(size_t keyLength) : keyLength_(keyLength) {
        if (keyLength == 0) {
            throw std::invalid_argument("Key length must be greater than 0");
        }
        generateKey();
    }

    void encryptFile(const std::string& inputPath, const std::string& outputPath) const {
        std::ifstream inFile(inputPath);
        std::ofstream outFile(outputPath);

        if (!inFile || !outFile) {
            throw std::runtime_error("Failed to open input or output file");
        }

        // Write the key to output file
        outFile << "Key: ";
        for (unsigned char k : key_) {
            outFile << std::hex << std::setw(2) << std::setfill('0') 
                   << static_cast<int>(k);
        }
        outFile << "\nCiphertext:\n";

        // Encrypt the file
        size_t keyIndex = 0;
        char ch;
        while (inFile.get(ch)) {
            if (ch != '\n') {
                if (keyIndex >= keyLength_) {
                    throw std::runtime_error("Message length exceeds key length");
                }
                unsigned char encrypted = ch ^ key_[keyIndex++];
                outFile << std::hex << std::setw(2) << std::setfill('0') 
                       << static_cast<int>(encrypted);
            } else {
                keyIndex = 0;  // Reset key index for new line
                outFile << '\n';
            }
        }
    }

private:
    void generateKey() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 255);

        key_.reserve(keyLength_);
        for (size_t i = 0; i < keyLength_; ++i) {
            key_.push_back(static_cast<unsigned char>(dis(gen)));
        }
    }

    const size_t keyLength_;
    std::vector<unsigned char> key_;
};