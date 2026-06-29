#include <iostream>
#include "lru_cache.h"
#include "command_parser.h"

int main() {
    LRUCache cache(10);

    // Test command strings matching the protocol
    std::string commands[] = {
        "SET foo bar",
        "GET foo",
        "DEL foo",
        "GET foo"
    };

    for (const auto& input : commands) {
        ParsedCommand cmd = parseCommand(input);
        std::string response = executeCommand(cmd, cache);
        std::cout << input << " -> " << response << std::endl;
    }

    return 0;
}