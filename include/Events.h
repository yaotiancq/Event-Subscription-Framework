#pragma once
#include <string>

struct UserLoginEvent {
	std::string username;
};

struct FileUploadedEvent {
	std:: string filename;
	
};

struct ErrorEvent {
	std::string message;
};
