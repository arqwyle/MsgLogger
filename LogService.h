//
// Created by yurik2004rus on 17.07.2026.
//

#ifndef MSGLOGGER_LOGSERVICE_H
#define MSGLOGGER_LOGSERVICE_H
#include <atomic>
#include <condition_variable>
#include <queue>
#include <thread>

#include "MsgLogger.h"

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
    /**
     * @brief Запускает фоновый поток для обработки очереди логов.
     */
    explicit LogService(MsgLogger& log);

    /**
     * @brief Останавливает поток и дожидается завершения всех задач.
     */
    ~LogService();

    /**
     * @brief Добавляет сообщение в очередь.
     * @param input Строка ввода пользователя (уровень важности не обязателен).
     */
    void submit(const std::string& input);

    /**
     * @brief Завершает работу потока.
     */
    void stop();

    LogService(const LogService&) = delete;
    LogService& operator=(const LogService&) = delete;
};


#endif //MSGLOGGER_LOGSERVICE_H
