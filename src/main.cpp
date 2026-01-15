#include <iostream>

#include "SlotPool.hpp"
#include "Handle.hpp"

int main() {

    SlotPool<int, 10> myPool;
    myPool.printData();
    myPool.printFreeList();
    {
        Handle h1 = myPool.aquire(10, 0);
        myPool.printData();
        myPool.printFreeList();
        Handle h2 = myPool.aquire(15, 1);
        myPool.printData();
        myPool.printFreeList();
    }
    myPool.printData();
	return 0;
}
