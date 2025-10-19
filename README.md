# BookKeeper

I have implemented a simple **trade book keeper** in C++.  
It connects to exchange data sources and combines the orders and trades of these different sources. Clients can subscribe to the bookkeeper in order to receive exchange topics and send/edit/cancel an order to the bookkeeper, which will forward this order to the exchange.

---

## Files

- **`book_keeper.h`**  
  Header file defining the `BookKeeper` class

- **`book_keeper.cpp`**  
  Implementation of the `BookKeeper` methods

- **`client.h`**  
  Header file defining the `Client` class

- **`client.cpp`**  
  Implementation of the `Client` methods

- **`order.h`**  
  Header file defining the `Order` and `Trade` classes

- **`test_book_keeper.cpp`**  
  A simple test file that demonstrates usage of the setup

---

## Core Principles/Ideas Followed

The book keeper has basically two threads, the main thread listens to the client instructions, such as order creations, cancelations, and so on. And the worker thread, runs in a loop and processes various types of events one by one. We can extend this design to maintain multiple threads, as all the shared data has been locked appropriately. If a client wishes to subscribe to data, then it can pass a callback function to the book keeper. Whenever, some data is received at the book keeper, by some exchange source, it is sent to the client by calling this callback function. Once done, the book keeper parses this data, and stores in it's internal structures. All the other book keeper functions such as create order, edit order, cancel order, basically push lambda functions to the event queue, which are in turn processed by the worker thread. Network delay is mocked in all of these functions. We assume a failure rate of 10%, which compensates for data sent to the exchange, but got disrupted in-flight. In such failure cases, we set the order status accordingly. 

---

## How to Run

```bash
make
./book_keeper_test
```
