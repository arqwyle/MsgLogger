//
// Created by yurik2004rus on 17.07.2026.
//

#include "../MsgLogger/LogService.h"

#include <algorithm>
#include <sstream>

void LogService::processQueue() {
    while (true) {
        LogTask task;
        {
            std::unique_lock lock(mutex);
            cv.wait(lock, [this] { return !queue.empty() || !running; });

            if (!running && queue.empty()) {
                break;
            }

            task = std::move(queue.front());
            queue.pop();
        }
        logger.log(task.level, task.message);
    }
}

LogService::LogService(MsgLogger& log)
    : logger(log) {
    worker = std::thread(&LogService::processQueue, this);
}

LogService::~LogService() {
    stop();
}

void LogService::submit(const std::string& input) {
    LogTask task;
    std::istringstream iss(input);
    std::string firstWord;
    iss >> firstWord;

    std::string upperFirst = firstWord;
    std::transform(upperFirst.begin(), upperFirst.end(), upperFirst.begin(), toupper);

    if (upperFirst == "INFO" || upperFirst == "WARNING" || upperFirst == "ERROR") {
        task.level = MsgLogger::stringToLevel(firstWord);
        std::getline(iss, task.message);
        if (!task.message.empty() && task.message[0] == ' ') {
            task.message.erase(0, 1);
        }
    } else {
        task.level = logger.getDefaultLevel();
        task.message = input;
    }

    {
        std::lock_guard lock(mutex);
        queue.push(std::move(task));
    }
    cv.notify_one();
}

void LogService::stop() {
    if (running.exchange(false)) {
        cv.notify_all();
        if (worker.joinable()) {
            worker.join();
        }
    }
}