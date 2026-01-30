#include "CaesarCipher.h"
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

void printMenu() {
    std::cout << "\n=== Шифр Цезаря ===" << std::endl;
    std::cout << "1. Зашифровать текст" << std::endl;
    std::cout << "2. Расшифровать текст" << std::endl;
    std::cout << "3. Зашифровать файл" << std::endl;
    std::cout << "4. Расшифровать файл" << std::endl;
    std::cout << "5. Запустить тест производительности" << std::endl;
    std::cout << "6. Показать метрики производительности" << std::endl;
    std::cout << "7. Сбросить метрики" << std::endl;
    std::cout << "8. Демонстрационный пример" << std::endl;
    std::cout << "9. Выход" << std::endl;
    std::cout << "Выберите опцию: ";
}

void demoExample() {
    std::cout << "\n=== Демонстрационный пример ===" << std::endl;
    
    CaesarCipher cipher;
    
    // Английский пример
    std::string englishText = "Hello World! Programming in C++ is fun!";
    std::string encryptedEnglish = cipher.encrypt(englishText, 3);
    std::string decryptedEnglish = cipher.decrypt(encryptedEnglish, 3);
    
    std::cout << "Английский текст: " << englishText << std::endl;
    std::cout << "Зашифрованный: " << encryptedEnglish << std::endl;
    std::cout << "Расшифрованный: " << decryptedEnglish << std::endl;
    
    // Русский пример
    std::string russianText = "Привет Мир! Программирование на C++ это интересно!";
    std::string encryptedRussian = cipher.encrypt(russianText, 5);
    std::string decryptedRussian = cipher.decrypt(encryptedRussian, 5);
    
    std::cout << "\nРусский текст: " << russianText << std::endl;
    std::cout << "Зашифрованный: " << encryptedRussian << std::endl;
    std::cout << "Расшифрованный: " << decryptedRussian << std::endl;
    
    // Смешанный пример
    std::string mixedText = "Hello World! Привет Мир! 12345 @#$%";
    std::string encryptedMixed = cipher.encrypt(mixedText, 7);
    std::string decryptedMixed = cipher.decrypt(encryptedMixed, 7);
    
    std::cout << "\nСмешанный текст: " << mixedText << std::endl;
    std::cout << "Зашифрованный: " << encryptedMixed << std::endl;
    std::cout << "Расшифрованный: " << decryptedMixed << std::endl;
    
    cipher.printMetrics();
}

void createTestFile() {
    std::ofstream testFile("test_input.txt");
    if (testFile.is_open()) {
        testFile << "Hello World! This is a test file for Caesar Cipher.\n";
        testFile << "Привет Мир! Это тестовый файл для шифра Цезаря.\n";
        testFile << "The quick brown fox jumps over the lazy dog.\n";
        testFile << "Съешь же ещё этих мягких французских булок да выпей чаю.\n";
        testFile << "1234567890 !@#$%^&*()\n";
        testFile << "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ\n";
        testFile << "abcdefghijklmnopqrstuvwxyz\n";
        testFile.close();
        std::cout << "Тестовый файл 'test_input.txt' создан." << std::endl;
    }
}

int main() {
    CaesarCipher cipher;
    int choice;
    int shift;
    
    std::cout << "Шифр Цезаря с поддержкой русского и английского алфавитов" << std::endl;
    createTestFile();
    
    do {
        printMenu();
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                std::string text;
                std::cout << "Введите текст для шифрования: ";
                std::getline(std::cin, text);
                
                std::cout << "Введите сдвиг (целое число): ";
                std::cin >> shift;
                std::cin.ignore();
                
                std::string encrypted = cipher.encrypt(text, shift);
                std::cout << "Зашифрованный текст: " << encrypted << std::endl;
                break;
            }
            
            case 2: {
                std::string text;
                std::cout << "Введите текст для расшифрования: ";
                std::getline(std::cin, text);
                
                std::cout << "Введите сдвиг (целое число): ";
                std::cin >> shift;
                std::cin.ignore();
                
                std::string decrypted = cipher.decrypt(text, shift);
                std::cout << "Расшифрованный текст: " << decrypted << std::endl;
                break;
            }
            
            case 3: {
                std::string inputFile, outputFile;
                std::cout << "Введите имя входного файла: ";
                std::getline(std::cin, inputFile);
                
                std::cout << "Введите имя выходного файла: ";
                std::getline(std::cin, outputFile);
                
                std::cout << "Введите сдвиг (целое число): ";
                std::cin >> shift;
                std::cin.ignore();
                
                if (cipher.encryptFile(inputFile, outputFile, shift)) {
                    std::cout << "Результат сохранен в файл: " << outputFile << std::endl;
                }
                break;
            }
            
            case 4: {
                std::string inputFile, outputFile;
                std::cout << "Введите имя входного файла: ";
                std::getline(std::cin, inputFile);
                
                std::cout << "Введите имя выходного файла: ";
                std::getline(std::cin, outputFile);
                
                std::cout << "Введите сдвиг (целое число): ";
                std::cin >> shift;
                std::cin.ignore();
                
                if (cipher.decryptFile(inputFile, outputFile, shift)) {
                    std::cout << "Результат сохранен в файл: " << outputFile << std::endl;
                }
                break;
            }
            
            case 5: {
                std::string testText = "Это тестовый текст для проверки производительности шифра Цезаря. "
                                      "The quick brown fox jumps over the lazy dog. "
                                      "Съешь же ещё этих мягких французских булок да выпей чаю. "
                                      "ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz "
                                      "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ абвгдеёжзийклмнопрстуфхцчшщъыьэюя "
                                      "1234567890 !@#$%^&*()_+-=[]{}|;:',.<>?/`~";
                
                cipher.performanceTest(testText, 5000);
                break;
            }
            
            case 6:
                cipher.printMetrics();
                break;
                
            case 7:
                cipher.resetMetrics();
                std::cout << "Метрики производительности сброшены." << std::endl;
                break;
                
            case 8:
                demoExample();
                break;
                
            case 9:
                std::cout << "Выход из программы..." << std::endl;
                break;
                
            default:
                std::cout << "Неверный выбор. Попробуйте снова." << std::endl;
        }
        
    } while (choice != 9);
    
    return 0;
}