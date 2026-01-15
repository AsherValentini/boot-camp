#pragma once
#include <functional>

template<typename T>
class Handle {
using ID = std::size_t;
public:
	Handle (ID id, T* ptr) : data_(ptr), id_(id) {}
	~Handle () {
		cb_();
	}

	ID GetID() { return id_; }

	void registerCallBack (std::function<void()> cb) {
		cb_ = std::move(cb);
	}

private:
	T* data_;
	ID id_;
	std::function<void()> cb_;
};