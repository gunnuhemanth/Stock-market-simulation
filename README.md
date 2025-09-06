Stock Market Simulation
Overview

This project is a stock market simulation developed in C++, designed to mimic realistic stock trading dynamics. It implements a FIFO (First-In-First-Out) order processing algorithm and provides a modular, object-oriented design to facilitate easy management of stocks, portfolios, and users.

Features

Order Processing: Efficient handling of buy/sell orders using the FIFO algorithm.

Object-Oriented Design: Modular classes for Stock, Portfolio, and User, employing abstraction and encapsulation.

Stock Price Simulation: Realistic stock price movements generated using random number generation.

Portfolio Management: Users can maintain portfolios, track their investments, and execute transactions.

Classes and Structure

Stock: Represents individual stocks with attributes such as symbol, price, and historical data.

Portfolio: Manages user holdings, calculates portfolio value, and updates stock positions.

User: Represents market participants, enabling buy/sell operations and portfolio management.

Usage

Clone the repository:

git clone <repository-url>


Compile the code:

g++ -o stock_simulation main.cpp


Run the simulation:

./stock_simulation


Follow on-screen instructions to create users, buy/sell stocks, and view portfolio performance.

Dependencies

Standard C++ libraries

No external dependencies

Highlights

Modular and maintainable code using OOP principles

Efficient order matching using FIFO

Simulates realistic market behavior through randomized stock price changes

Future Enhancements

Incorporate graphical visualization of stock trends

Add support for multiple markets and currencies

Implement limit and stop orders for advanced trading
