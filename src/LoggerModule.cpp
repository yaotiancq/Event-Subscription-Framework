#include "Modules/LoggerModule.h"
#include "EventCenter.h"

#include <iostream>

void LoggerModule::registerTo(EventCenter& ec) {
	
    if(login_id.has_value()) return;

    login_id = ec.loginBus.subscribe([](const UserLoginEvent& e) {
        std::cout << "[Logger] User login: " << e.username << std::endl;
    },10);

    upload_id = ec.uploadBus.subscribe([](const FileUploadedEvent& e) {
        std::cout << "[Logger] File uploaded: " << e.filename << std::endl;
    },2);

    error_id = ec.errorBus.subscribe([](const ErrorEvent& e) {
        std::cerr << "[Logger] Error: " << e.message << std::endl;
    },5);
}

void LoggerModule::unregisterFrom(EventCenter& center) {
    
    if (login_id) {
        center.loginBus.unsubscribe(*login_id);
        login_id.reset();
    }

    if (upload_id) {
        center.uploadBus.unsubscribe(*upload_id);
        upload_id.reset();
    }

    if (error_id) {
        center.errorBus.unsubscribe(*error_id);
        error_id.reset();
    }
}

