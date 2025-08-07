// ServiceBus.h

#pragma once
#include <functional>
#include <map>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <string>


template<typename EventType>
class ServiceBus {
public:
	using Handler = std::function<void(const EventType&)>;
	
	    
        int subscribe(const Handler& handler) {
                return subscribe(handler, 0); 
        }
	
	int subscribe(const Handler& handler, int priority) {
		std::lock_guard<std::mutex> lock(mutex_);
		int id = next_id_++;
		priority_map_[priority].emplace_back(id, handler);
		id_to_priority_[id] = priority;
		return id;
	}
	
	void unsubscribe(int id) {
		std::lock_guard<std::mutex> lock(mutex_);
		auto it = id_to_priority_.find(id);
		if (it != id_to_priority_.end()) {
			int priority = it->second;
			auto& vec = priority_map_[priority];
			vec.erase(std::remove_if(vec.begin(), vec.end(), 
						[id](const auto& p){ return p.first == id;}), vec.end());
			if (vec.empty()){
				priority_map_.erase(priority);
			}
			id_to_priority_.erase(it);
		}
	}
	
	void publish(const EventType& event) {
		std::lock_guard<std::mutex> lock(mutex_);
		for (const auto& [priority, vec] : priority_map_) {
		    for (const auto& [id, handler] : vec) {
		        if (handler) handler(event);
		    }
		}
	}

private:	
    	std::map<int, std::vector<std::pair<int, Handler>>, std::greater<>> priority_map_;
    	std::unordered_map<int, int> id_to_priority_;
	int next_id_ = 0;
	std::mutex mutex_;

};
