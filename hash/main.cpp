   #include <iostream>
   #include <string>
   #include <cryptopp/sha.h>
   #include <cryptopp/hex.h>
   #include <cryptopp/files.h>

   int main(int argc, char* argv[]) {
       if (argc != 2) {
           std::cerr << "Использование: ./hasher <имя_файла>" << std::endl;
           return 1;
       }

       std::string filename = argv[1];
       std::string hexDigest;

       CryptoPP::SHA512 hash;
       
       CryptoPP::FileSource file(filename.c_str(), true, 
           new CryptoPP::HashFilter(hash, 
               new CryptoPP::HexEncoder(
                   new CryptoPP::StringSink(hexDigest)
               )
           )
       );

       std::cout << "SHA-512(" << filename << ") = " << hexDigest << std::endl;
       return 0;
   }
