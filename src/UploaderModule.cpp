#include "Modules/UploaderModule.h"
#include <thread>
#include <chrono>
#include "Events.h"


void UploaderModule::uploadFile(EventCenter& ec, const std::string& filename) {
	std::this_thread::sleep_for(std::chrono::milliseconds(500));
	ec.uploadBus.publish(FileUploadedEvent{filename});
}
