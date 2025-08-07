#pragma once
#include "EventCenter.h"
#include "Events.h"
#include <iostream>

class SecurityModule {
public:
    void registerTo(EventCenter& ec);
};

