// FileLogger.cpp
#include "Modules/FileLogger.h"
#include <iostream>  

FileLogger::FileLogger(const std::string& path)
    : out(path, std::ios::app)  
{
    if (!out.is_open()) {
        std::cerr << "[FileLogger] Failed to open log file: " << path << std::endl;
    }
}

void FileLogger::registerTo(EventCenter & ec) {
    ec.errorBus.subscribe([this](const ErrorEvent& e) {
        if (out.is_open()) {
            out << "[ERROR] " << e.message << std::endl;
        }
    },2);
}

