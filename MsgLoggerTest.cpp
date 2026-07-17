//
// Created by yurik2004rus on 17.01.2026.
//

#include <iostream>
#include <sstream>

#include "LogService.h"
#include "MsgLogger.h"

int main(int argc, char **argv) {
    if (argc < 3) {
        std::cerr << "Использование: " << argv[0] << " <имя файла> <уровень по умолчанию>" << std::endl;
        std::cerr << "Уровни: info, warning, error" << std::endl;
        return 1;
    }

    try {
        MsgLogger logger(argv[1], MsgLogger::stringToLevel(argv[2]));
        LogService service(logger);

        std::cout << "Введите сообщения в формате <уровень> <сообщение>" << std::endl;
        std::cout << "Уровни: info, warning, error" << std::endl;
        std::cout << "Введите пустую строку, чтобы выйти" << std::endl;

        std::string input;
        while (std::getline(std::cin, input)) {
            if (input.empty()) {
                break;
            }
            service.submit(input);
        }

        service.stop();

    } catch (const std::exception& e) {
        std::cerr << "Ошибка " << e.what() << std::endl;
        return 1;
    }
}