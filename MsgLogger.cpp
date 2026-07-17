//
// Created by yurik2004rus on 17.01.2026.
//

#include "MsgLogger.h"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>

MsgLogger::MsgLogger(const std::string &fileName, ImportanceLevel defaultLevel)
    : fileName(fileName), defaultLevel(defaultLevel), fileStream(fileName, std::ios::app) {
    if (!fileStream.is_open()) {
        throw std::runtime_error("Не удалось открыть файл " + fileName);
    }
}

MsgLogger::~MsgLogger() {
    std::lock_guard lock(logMutex);
    if (fileStream.is_open()) {
        fileStream.flush();
        fileStream.close();
    }
}

std::string MsgLogger::getCurrentTime() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time_now = std::chrono::system_clock::to_time_t(now);

    std::tm tm_now;
    localtime_r(&time_now, &tm_now);

    std::ostringstream oss;
    oss << std::put_time(&tm_now, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

constexpr const char* MsgLogger::levelToString(const ImportanceLevel level) {
    switch (level) {
        case INFO:    return "INFO";
        case WARNING: return "WARNING";
        case ERROR:   return "ERROR";
        default:      return "UNKNOWN";
    }
}

ImportanceLevel MsgLogger::stringToLevel(const std::string& str) {
    std::string upperStr = str;
    std::transform(upperStr.begin(), upperStr.end(), upperStr.begin(), toupper);

    if (upperStr == "ERROR") return ERROR;
    if (upperStr == "WARNING") return WARNING;
    if (upperStr == "INFO") return INFO;

    return INFO;
}

void MsgLogger::log(const ImportanceLevel level, const std::string &message) const {
    std::lock_guard lock(logMutex);

    if (!fileStream.is_open()) {
        std::cerr << "Ошибка записи в файл: " << fileName << std::endl;
        return;
    }

    if (level >= defaultLevel) {
        fileStream << "[" << getCurrentTime() << "] "
                   << "[" << levelToString(level) << "] "
                   << message << std::endl;

        if (fileStream.fail()) {
            std::cerr << "Ошибка записи в файл: " << fileName << std::endl;
        }
    }
}

ImportanceLevel MsgLogger::getDefaultLevel() const {
    return defaultLevel;
}

void MsgLogger::setDefaultLevel(const ImportanceLevel level) {
    std::lock_guard lock(logMutex);
    defaultLevel = level;
}