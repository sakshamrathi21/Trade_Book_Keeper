#include <chrono>  
#include <iostream>
#include <thread>  

#include "book_keeper.h"
#include "client.h"
#include "order.h"

int main() {
    BookKeeper bk;

    Client saksham(bk, "Saksham");
    Client rathi(bk, "Rathi");
    saksham.subscribeForTopic("ORDERS");
    saksham.subscribeForTopic("TRADES");
    rathi.subscribeForTopic("TRADES");

    bk.processExchangeEvent("ORDERS", "order1: price=101.5 qty=2 side=BUY");

    std::string oid = saksham.createOrder(101.5, 2, Side::BUY);
    bk.printOrders();

    saksham.editOrder(oid, 102.0, 3);
    bk.printOrders();

    saksham.cancelOrder(oid);
    bk.printOrders();

    bk.processExchangeEvent("TRADES", "trade1: price=101.5 qty=2");

    std::this_thread::sleep_for(std::chrono::seconds(1)); // wait for async events to complete

    return 0;
}
