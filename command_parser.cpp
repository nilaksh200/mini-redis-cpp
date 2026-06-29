#include "command_parser.h"
#include <sstream>

ParsedCommand parseCommand(const std::string& input) {
    ParsedCommand cmd;
    cmd.type = CommandType::UNKNOWN;

    // Wrap the input in a stream for easy word extraction
    std::istringstream stream(input);
    std::string command_word;
    stream >> command_word;

    if (command_word == "SET") {
        cmd.type = CommandType::SET;
        stream >> cmd.key;
        // Use getline to capture multi-word values
        std::getline(stream >> std::ws, cmd.value);
    } else if (command_word == "GET") {
        cmd.type = CommandType::GET;
        stream >> cmd.key;
    } else if (command_word == "DEL") {
        cmd.type = CommandType::DEL;
        stream >> cmd.key;
    }

    return cmd;
}

std::string executeCommand(const ParsedCommand& cmd, LRUCache& cache) {
    switch (cmd.type) {
        case CommandType::SET:
            cache.set(cmd.key, cmd.value);
            return "OK";
        case CommandType::GET: {
            std::string val = cache.get(cmd.key);
            if (val.empty()) {
                return "(nil)";
            }
            return val;
        }
        case CommandType::DEL:
            if (cache.del(cmd.key)) {
                return "(deleted)";
            }
            return "(nil)";
        default:
            return "ERROR: unknown command";
    }
}