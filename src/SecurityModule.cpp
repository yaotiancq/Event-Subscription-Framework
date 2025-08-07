#include "Modules/SecurityModule.h"


void SecurityModule::registerTo(EventCenter& ec) {
	ec.loginBus.subscribe([](const UserLoginEvent& e) {
    		std::cout << "[Security] Checking login user: " << e.username << "\n";
	},100);

	ec.errorBus.subscribe([](const ErrorEvent& e) {
    		std::cout << "[Security] Alert! Error reported: " << e.message << "\n";
	}, 100);
}

