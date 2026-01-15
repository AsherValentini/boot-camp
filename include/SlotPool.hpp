#pragma once
#include <cstddef>
#include <array>
#include <memory>
#include <optional>

#include "Handle.hpp"

template<typename T, std::size_t Capacity>
class SlotPool {
using traits = std::allocator_traits<std::allocator<T>>;
public:
	SlotPool() : capacity_(Capacity) {
		std::allocator<T> alloc;
		data_ = alloc.allocate(capacity_);
		freeList_.fill(1);
	}
	~SlotPool() {
		std::allocator<T> alloc;
		for (int i = 0; i < freeList_.size(); ++i) {
			traits::destroy(alloc, &data_[i]);
		}
		traits::deallocate(alloc, data_, capacity_);
		data_ = nullptr;
	}


	Handle<T> aquire (const T& item, std::size_t idx) {
		if (!isFree(idx)) {
			std::cout << "throwing" << std::endl;
			throw;
		}
		freeList_[idx] = 0;

 		std::allocator<T> alloc;
 		traits::destroy(alloc, &data_[idx]);
		traits::construct(alloc, &data_[idx], item);

		Handle handle (idx, &data_[idx]);
		handle.registerCallBack([&](){ release(handle.GetID()); });

		return handle;
	}

	void release (std::size_t idx) {
		freeList_[idx] = 1;

	}
	inline void printData() {
		for (int i = 0; i < freeList_.size(); ++i) {
			if (!isFree(i)) std::cout << data_[i] << " ";
			else std::cout << "NaN ";
		}
		std::cout << "\n";
	}
	inline void printFreeList() {
		for (int i = 0; i < freeList_.size(); ++i) {
			std::cout << freeList_[i] << " ";
		}
		std::cout << "\n";
	}
private:
	T* data_ { nullptr };
	std::array<int, Capacity> freeList_;
	std::size_t capacity_;

	bool isFree (std::size_t idx) {
		if (idx < 0 || idx >= capacity_) return false; // silent fail for now
		return (freeList_[idx] == 1) ? true : false;
	}


};