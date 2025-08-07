// EventCenter.h
#pragma once
#include "ServiceBus.h"
#include "Events.h"

struct EventCenter {
    ServiceBus<UserLoginEvent> loginBus;
    ServiceBus<FileUploadedEvent> uploadBus;
    ServiceBus<ErrorEvent> errorBus;
};

