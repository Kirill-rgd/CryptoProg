#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/osrng.h>
#include <cryptopp/sha.h>

using namespace CryptoPP;

void generateKeyFromPassword(const std::string& password, byte* key) {
    SHA256().CalculateDigest(key, (const byte*)password.data(), password.size());
}

std::vector<byte> readFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::vector<byte> data(size);
    file.read((char*)data.data(), size);
    return data;
}

void writeFile(const std::string& filename, const std::vector<byte>& data) {
    std::ofstream file(filename, std::ios::binary);
    file.write((char*)data.data(), data.size());
}

void encrypt(const std::string& inputFile, const std::string& outputFile, const std::string& password) {
    AutoSeededRandomPool rng;
    byte key[AES::MAX_KEYLENGTH];
    byte iv[AES::BLOCKSIZE];

    generateKeyFromPassword(password, key);
    rng.GenerateBlock(iv, sizeof(iv));

    std::vector<byte> plaintext = readFile(inputFile);
    std::vector<byte> ciphertext;

    CBC_Mode<AES>::Encryption encryptor(key, sizeof(key), iv);
    ArraySource(plaintext.data(), plaintext.size(), true,
        new StreamTransformationFilter(encryptor,
            new VectorSink(ciphertext)
        )
    );

    std::vector<byte> result;
    result.insert(result.end(), iv, iv + sizeof(iv));
    result.insert(result.end(), ciphertext.begin(), ciphertext.end());
    writeFile(outputFile, result);

    std::cout << "Файл зашифрован: " << outputFile << std::endl;
}

void decrypt(const std::string& inputFile, const std::string& outputFile, const std::string& password) {
    std::vector<byte> data = readFile(inputFile);

    byte iv[AES::BLOCKSIZE];
    for (int i = 0; i < AES::BLOCKSIZE; i++) {
        iv[i] = data[i];
    }

    byte key[AES::MAX_KEYLENGTH];
    generateKeyFromPassword(password, key);

    std::vector<byte> ciphertext(data.begin() + AES::BLOCKSIZE, data.end());
    std::vector<byte> plaintext;

    CBC_Mode<AES>::Decryption decryptor(key, sizeof(key), iv);
    ArraySource(ciphertext.data(), ciphertext.size(), true,
        new StreamTransformationFilter(decryptor,
            new VectorSink(plaintext)
        )
    );

    writeFile(outputFile, plaintext);
    std::cout << "Файл расшифрован: " << outputFile << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Использование: ./cipher_prog [-e|-d] <вход> <выход> <пароль>" << std::endl;
        return 1;
    }

    std::string mode = argv[1];
    std::string inputFile = argv[2];
    std::string outputFile = argv[3];
    std::string password = argv[4];

    try {
        if (mode == "-e") encrypt(inputFile, outputFile, password);
        else if (mode == "-d") decrypt(inputFile, outputFile, password);
        else { std::cerr << "Неверный режим" << std::endl; return 1; }
    } catch (const Exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
