#pragma once
#include "Events.h"
#include <optional>

class EventCenter;

class LoggerModule {
public:
    void registerTo(EventCenter& ec);
    void unregisterFrom(EventCenter& ec);
    
private:
    std::optional<int> login_id;
    std::optional<int> upload_id;
    std::optional<int> error_id;
	
};

