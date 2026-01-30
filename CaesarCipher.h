#ifndef CAESARCIPHER_H
#define CAESARCIPHER_H

#include <string>
#include <fstream>
#include <iostream>
#include <chrono>
#include <vector>

class CaesarCipher {
private:
    // Константы для алфавитов
    static const std::string ENGLISH_LOWER;
    static const std::string ENGLISH_UPPER;
    static const std::string RUSSIAN_LOWER;
    static const std::string RUSSIAN_UPPER;
    
    // Структура для отслеживания производительности
    struct PerformanceMetrics {
        long long encryptTime;    // Время шифрования в микросекундах
        long long decryptTime;    // Время дешифрования в микросекундах
        size_t bytesProcessed;    // Обработанные байты
    };
    
    PerformanceMetrics metrics;
    
    // Вспомогательные методы
    char encryptChar(char c, int shift);
    char decryptChar(char c, int shift);
    bool isRussianChar(char c);
    bool isEnglishChar(char c);
    
public:
    CaesarCipher();
    
    // Основные методы шифрования/дешифрования
    std::string encrypt(const std::string& text, int shift);
    std::string decrypt(const std::string& text, int shift);
    
    // Работа с файлами
    bool encryptFile(const std::string& inputFile, const std::string& outputFile, int shift);
    bool decryptFile(const std::string& inputFile, const std::string& outputFile, int shift);
    
    // Анализ производительности
    void resetMetrics();
    void printMetrics() const;
    void performanceTest(const std::string& testText, int iterations = 1000);
    
    // Статистика
    struct TextStats {
        size_t englishChars;
        size_t russianChars;
        size_t otherChars;
        size_t totalChars;
    };
    
    TextStats analyzeText(const std::string& text);
};

#endif // CAESARCIPHER_H