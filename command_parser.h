#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <string>
#include "lru_cache.h"

// Supported command types
enum class CommandType {
    SET,
    GET,
    DEL,
    UNKNOWN
};

// Holds the parsed pieces of a command
struct ParsedCommand {
    CommandType type;
    std::string key;
    std::string value;
};

// Parses a raw input string into a structured command
ParsedCommand parseCommand(const std::string& input);

// Executes a parsed command against the cache and returns a response
std::string executeCommand(const ParsedCommand& cmd, LRUCache& cache);

#endif