#include <gtest/gtest.h>
#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

#include "StreamCipher.h"

class StreamCipherTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create test input file
        std::ofstream testFile("test_input.txt");
        testFile << "Hello World";
        testFile.close();
    }

    void TearDown() override {
        // Clean up test files
        fs::remove("test_input.txt");
        fs::remove("test_output.txt");
        fs::remove("empty.txt");
        fs::remove("single.txt");
        fs::remove("exact.txt");
        fs::remove("special.txt");
    }
};

TEST_F(StreamCipherTest, ConstructorValidKeyLength) {
    EXPECT_NO_THROW(StreamCipher cipher(10));
}

TEST_F(StreamCipherTest, ConstructorZeroKeyLength) {
    EXPECT_THROW(StreamCipher cipher(0), std::invalid_argument);
}

TEST_F(StreamCipherTest, EncryptFileSuccess) {
    StreamCipher cipher(15);
    EXPECT_NO_THROW(cipher.encryptFile("test_input.txt", "test_output.txt"));
    EXPECT_TRUE(fs::exists("test_output.txt"));
}

TEST_F(StreamCipherTest, EncryptFileInvalidInput) {
    StreamCipher cipher(15);
    EXPECT_THROW(cipher.encryptFile("nonexistent.txt", "test_output.txt"), std::runtime_error);
}

TEST_F(StreamCipherTest, EncryptFileOutputFormat) {
    StreamCipher cipher(15);
    cipher.encryptFile("test_input.txt", "test_output.txt");
    
    std::ifstream outFile("test_output.txt");
    std::string line;
    std::getline(outFile, line);
    EXPECT_TRUE(line.find("Key: ") == 0);
    
    std::getline(outFile, line);
    EXPECT_EQ(line, "Ciphertext:");
}

TEST_F(StreamCipherTest, MessageTooLong) {
    std::ofstream longFile("long_input.txt");
    longFile << std::string(20, 'A'); // 20 characters, longer than key
    longFile.close();
    
    StreamCipher cipher(10);
    EXPECT_THROW(cipher.encryptFile("long_input.txt", "test_output.txt"), std::runtime_error);
    
    fs::remove("long_input.txt");
}

TEST_F(StreamCipherTest, NewlineHandling) {
    std::ofstream multilineFile("multiline_input.txt");
    multilineFile << "Line1\nLine2";
    multilineFile.close();
    
    StreamCipher cipher(15);
    EXPECT_NO_THROW(cipher.encryptFile("multiline_input.txt", "test_output.txt"));
    
    fs::remove("multiline_input.txt");
}

TEST_F(StreamCipherTest, EmptyFile) {
    std::ofstream emptyFile("empty.txt");
    emptyFile.close();
    
    StreamCipher cipher(5);
    EXPECT_NO_THROW(cipher.encryptFile("empty.txt", "test_output.txt"));
    
    fs::remove("empty.txt");
}

TEST_F(StreamCipherTest, SingleCharacter) {
    std::ofstream singleFile("single.txt");
    singleFile << "A";
    singleFile.close();
    
    StreamCipher cipher(5);
    EXPECT_NO_THROW(cipher.encryptFile("single.txt", "test_output.txt"));
    
    fs::remove("single.txt");
}

TEST_F(StreamCipherTest, ExactKeyLength) {
    std::ofstream exactFile("exact.txt");
    exactFile << "12345";
    exactFile.close();
    
    StreamCipher cipher(5);
    EXPECT_NO_THROW(cipher.encryptFile("exact.txt", "test_output.txt"));
    
    fs::remove("exact.txt");
}

TEST_F(StreamCipherTest, SpecialCharacters) {
    std::ofstream specialFile("special.txt");
    specialFile << "!@#$%";
    specialFile.close();
    
    StreamCipher cipher(10);
    EXPECT_NO_THROW(cipher.encryptFile("special.txt", "test_output.txt"));
    
    fs::remove("special.txt");
}