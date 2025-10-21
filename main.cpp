#include "StreamCipher.h"

int main() {
    try {
        constexpr size_t KEY_LENGTH = 15;
        StreamCipher cipher(KEY_LENGTH);
        cipher.encryptFile("input.txt", "output.txt");
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
