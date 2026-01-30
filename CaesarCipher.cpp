#include "CaesarCipher.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <chrono>
#include <cctype>

// Определение констант алфавитов
const std::string CaesarCipher::ENGLISH_LOWER = "abcdefghijklmnopqrstuvwxyz";
const std::string CaesarCipher::ENGLISH_UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string CaesarCipher::RUSSIAN_LOWER = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
const std::string CaesarCipher::RUSSIAN_UPPER = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

CaesarCipher::CaesarCipher() {
    resetMetrics();
}

// Проверка, является ли символ русской буквой
bool CaesarCipher::isRussianChar(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    // Для русского алфавита в UTF-8 и Windows-1251
    return ((uc >= 192 && uc <= 255) || // Windows-1251
            (uc >= 208 && uc <= 223) || // UTF-8 кириллица (часть)
            (uc >= 224 && uc <= 239));  // UTF-8 кириллица (часть)
}

// Проверка, является ли символ английской буквой
bool CaesarCipher::isEnglishChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Шифрование одного символа
char CaesarCipher::encryptChar(char c, int shift) {
    // Обработка отрицательных сдвигов
    if (shift < 0) {
        shift = 26 + (shift % 26);
    }
    
    unsigned char uc = static_cast<unsigned char>(c);
    
    // Английские строчные буквы
    if (uc >= 'a' && uc <= 'z') {
        return ENGLISH_LOWER[(uc - 'a' + shift) % 26];
    }
    // Английские заглавные буквы
    else if (uc >= 'A' && uc <= 'Z') {
        return ENGLISH_UPPER[(uc - 'A' + shift) % 26];
    }
    // Русские строчные буквы
    else if (uc >= 'а' && uc <= 'я') {
        // Особый случай для буквы 'ё'
        if (uc == 'ё') {
            // 'ё' находится после 'е' в русском алфавите
            int index = 6; // позиция 'е' + 1
            return RUSSIAN_LOWER[(index + shift) % 33];
        }
        else if (uc == 'е') {
            // Обработка 'е' отдельно из-за 'ё'
            int index = 5; // позиция 'е'
            return RUSSIAN_LOWER[(index + shift) % 33];
        }
        else {
            int index = uc - 'а';
            if (uc > 'е') index--; // Корректировка из-за 'ё'
            if (index >= 0 && index < 32) {
                char result = RUSSIAN_LOWER[(index + shift) % 33];
                // Корректировка обратно для 'ё'
                if (result == 'ж') result = 'ё';
                return result;
            }
        }
    }
    // Русские заглавные буквы
    else if (uc >= 'А' && uc <= 'Я') {
        // Особый случай для буквы 'Ё'
        if (uc == 'Ё') {
            int index = 6;
            return RUSSIAN_UPPER[(index + shift) % 33];
        }
        else if (uc == 'Е') {
            int index = 5;
            return RUSSIAN_UPPER[(index + shift) % 33];
        }
        else {
            int index = uc - 'А';
            if (uc > 'Е') index--;
            if (index >= 0 && index < 32) {
                char result = RUSSIAN_UPPER[(index + shift) % 33];
                if (result == 'Ж') result = 'Ё';
                return result;
            }
        }
    }
    
    // Возвращаем неизмененным не-алфавитные символы
    return c;
}

// Дешифрование одного символа
char CaesarCipher::decryptChar(char c, int shift) {
    // Дешифрование - это шифрование с отрицательным сдвигом
    return encryptChar(c, -shift);
}

// Шифрование строки
std::string CaesarCipher::encrypt(const std::string& text, int shift) {
    auto start = std::chrono::high_resolution_clock::now();
    
    std::string result;
    result.reserve(text.length());
    
    for (char c : text) {
        result += encryptChar(c, shift);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    metrics.encryptTime += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    metrics.bytesProcessed += text.length();
    
    return result;
}

// Дешифрование строки
std::string CaesarCipher::decrypt(const std::string& text, int shift) {
    auto start = std::chrono::high_resolution_clock::now();
    
    std::string result;
    result.reserve(text.length());
    
    for (char c : text) {
        result += decryptChar(c, shift);
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    metrics.decryptTime += std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    metrics.bytesProcessed += text.length();
    
    return result;
}

// Шифрование файла
bool CaesarCipher::encryptFile(const std::string& inputFile, const std::string& outputFile, int shift) {
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Ошибка открытия входного файла: " << inputFile << std::endl;
        return false;
    }
    
    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "Ошибка открытия выходного файла: " << outputFile << std::endl;
        inFile.close();
        return false;
    }
    
    std::string line;
    auto start = std::chrono::high_resolution_clock::now();
    size_t totalBytes = 0;
    
    while (std::getline(inFile, line)) {
        std::string encryptedLine = encrypt(line, shift);
        outFile << encryptedLine;
        totalBytes += line.length();
        
        if (!inFile.eof()) {
            outFile << '\n';
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    long long timeTaken = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    std::cout << "Файл успешно зашифрован!" << std::endl;
    std::cout << "Время выполнения: " << timeTaken << " микросекунд" << std::endl;
    std::cout << "Обработано байт: " << totalBytes << std::endl;
    
    inFile.close();
    outFile.close();
    
    return true;
}

// Дешифрование файла
bool CaesarCipher::decryptFile(const std::string& inputFile, const std::string& outputFile, int shift) {
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Ошибка открытия входного файла: " << inputFile << std::endl;
        return false;
    }
    
    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "Ошибка открытия выходного файла: " << outputFile << std::endl;
        inFile.close();
        return false;
    }
    
    std::string line;
    auto start = std::chrono::high_resolution_clock::now();
    size_t totalBytes = 0;
    
    while (std::getline(inFile, line)) {
        std::string decryptedLine = decrypt(line, shift);
        outFile << decryptedLine;
        totalBytes += line.length();
        
        if (!inFile.eof()) {
            outFile << '\n';
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    long long timeTaken = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    std::cout << "Файл успешно расшифрован!" << std::endl;
    std::cout << "Время выполнения: " << timeTaken << " микросекунд" << std::endl;
    std::cout << "Обработано байт: " << totalBytes << std::endl;
    
    inFile.close();
    outFile.close();
    
    return true;
}

// Сброс метрик производительности
void CaesarCipher::resetMetrics() {
    metrics.encryptTime = 0;
    metrics.decryptTime = 0;
    metrics.bytesProcessed = 0;
}

// Вывод метрик производительности
void CaesarCipher::printMetrics() const {
    std::cout << "\n=== Метрики производительности ===" << std::endl;
    std::cout << "Общее время шифрования: " << metrics.encryptTime << " микросекунд" << std::endl;
    std::cout << "Общее время дешифрования: " << metrics.decryptTime << " микросекунд" << std::endl;
    std::cout << "Всего обработано байт: " << metrics.bytesProcessed << " байт" << std::endl;
    
    if (metrics.bytesProcessed > 0) {
        double encryptSpeed = (metrics.encryptTime > 0) ? 
            (metrics.bytesProcessed * 1000000.0 / metrics.encryptTime) : 0;
        double decryptSpeed = (metrics.decryptTime > 0) ? 
            (metrics.bytesProcessed * 1000000.0 / metrics.decryptTime) : 0;
        
        std::cout << "Скорость шифрования: " << encryptSpeed << " байт/сек" << std::endl;
        std::cout << "Скорость дешифрования: " << decryptSpeed << " байт/сек" << std::endl;
        
        // Преобразуем в МБ/сек
        std::cout << "Скорость шифрования: " << encryptSpeed / (1024 * 1024) << " МБ/сек" << std::endl;
        std::cout << "Скорость дешифрования: " << decryptSpeed / (1024 * 1024) << " МБ/сек" << std::endl;
    }
}

// Тест производительности
void CaesarCipher::performanceTest(const std::string& testText, int iterations) {
    std::cout << "\n=== Тест производительности ===" << std::endl;
    std::cout << "Длина текста: " << testText.length() << " символов" << std::endl;
    std::cout << "Количество итераций: " << iterations << std::endl;
    
    // Анализ текста
    TextStats stats = analyzeText(testText);
    std::cout << "Статистика текста:" << std::endl;
    std::cout << "  Английские символы: " << stats.englishChars << std::endl;
    std::cout << "  Русские символы: " << stats.russianChars << std::endl;
    std::cout << "  Другие символы: " << stats.otherChars << std::endl;
    std::cout << "  Всего символов: " << stats.totalChars << std::endl;
    
    resetMetrics();
    
    // Тест шифрования
    auto startEncrypt = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) {
        encrypt(testText, 3);
    }
    auto endEncrypt = std::chrono::high_resolution_clock::now();
    
    // Тест дешифрования
    std::string encryptedText = encrypt(testText, 3);
    auto startDecrypt = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) {
        decrypt(encryptedText, 3);
    }
    auto endDecrypt = std::chrono::high_resolution_clock::now();
    
    long long encryptTime = std::chrono::duration_cast<std::chrono::microseconds>(
        endEncrypt - startEncrypt).count();
    long long decryptTime = std::chrono::duration_cast<std::chrono::microseconds>(
        endDecrypt - startDecrypt).count();
    
    std::cout << "\nРезультаты теста:" << std::endl;
    std::cout << "Среднее время шифрования: " << encryptTime / iterations << " микросекунд" << std::endl;
    std::cout << "Среднее время дешифрования: " << decryptTime / iterations << " микросекунд" << std::endl;
    std::cout << "Всего операций: " << iterations * 2 << std::endl;
    
    // Расчет скорости в символах в секунду
    double encryptSpeed = (encryptTime > 0) ? 
        (testText.length() * iterations * 1000000.0 / encryptTime) : 0;
    double decryptSpeed = (decryptTime > 0) ? 
        (testText.length() * iterations * 1000000.0 / decryptTime) : 0;
    
    std::cout << "Скорость шифрования: " << encryptSpeed << " символов/сек" << std::endl;
    std::cout << "Скорость дешифрования: " << decryptSpeed << " символов/сек" << std::endl;
}

// Анализ текста
CaesarCipher::TextStats CaesarCipher::analyzeText(const std::string& text) {
    TextStats stats = {0, 0, 0, text.length()};
    
    for (char c : text) {
        if (isEnglishChar(c)) {
            stats.englishChars++;
        }
        else if (isRussianChar(c)) {
            stats.russianChars++;
        }
        else if (c != ' ' && c != '\n' && c != '\t' && c != '\r') {
            stats.otherChars++;
        }
    }
    
    return stats;
}