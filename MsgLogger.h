//
// Created by yurik2004rus on 17.01.2026.
//

#ifndef MSGLOGGER_MSGLOGGER_H
#define MSGLOGGER_MSGLOGGER_H
#include <fstream>
#include <mutex>
#include <string>

enum ImportanceLevel {
    INFO,
    WARNING,
    ERROR
};

class MsgLogger {
    std::string fileName;
    ImportanceLevel defaultLevel;
    mutable std::ofstream fileStream;
    mutable std::mutex logMutex;

    static std::string getCurrentTime();
    static constexpr const char* levelToString(ImportanceLevel level);

public:
    MsgLogger(const std::string &fileName, ImportanceLevel defaultLevel);
    ~MsgLogger();
    void log(ImportanceLevel level, const std::string &message) const;

    ImportanceLevel getDefaultLevel() const;
    void setDefaultLevel(ImportanceLevel level);

    static ImportanceLevel stringToLevel(const std::string& str);

    MsgLogger(const MsgLogger&) = delete;
    MsgLogger& operator=(const MsgLogger&) = delete;
};


#endif //MSGLOGGER_MSGLOGGER_H