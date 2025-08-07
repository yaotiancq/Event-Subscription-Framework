// FileLogger.h
#pragma once
#include <fstream>
#include <string>
#include "Events.h"
#include "EventCenter.h"

class FileLogger {
public:
    explicit FileLogger(const std::string& path);

    void registerTo(EventCenter& ec);

private:
    std::ofstream out;
};

