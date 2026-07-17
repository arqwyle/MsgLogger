//
// Created by yurik2004rus on 17.07.2026.
//

#ifndef MSGLOGGER_LOGSERVICE_H
#define MSGLOGGER_LOGSERVICE_H
#include <atomic>
#include <condition_variable>
#include <queue>
#include <thread>

#include "../MsgLogger/MsgLogger.h"

struct LogTask {
    ImportanceLevel level;
    std::string message;
};

class LogService {
    MsgLogger& logger;
    std::queue<LogTask> queue;
    std::mutex mutex;
    std::condition_variable cv;
    std::atomic<bool> running{true};
    std::thread worker;

    void processQueue();

public:
    explicit LogService(MsgLogger& log);
    ~LogService();

    void submit(const std::string& input);
    void stop();

    LogService(const LogService&) = delete;
    LogService& operator=(const LogService&) = delete;
};


#endif //MSGLOGGER_LOGSERVICE_H
