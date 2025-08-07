#pragma once
#include <string>
#include "EventCenter.h"

class UploaderModule {
public:
    void uploadFile(EventCenter& ec, const std::string& filename);
};
