#include <bits/stdc++.h>
using namespace std;

struct Trader; // forward declare

// ------------------- Order Struct -------------------
struct Order {
    string security;
    string side; // "BUY" or "SELL"
    double price;
    int quantity;
    int timestamp;
    struct OrderManagementSystem* oms;
};

// ------------------- StockExchange -------------------
class StockExchange {
public:
    struct Security {
        double price;
        vector<Order*> orders;
    };

    unordered_map<string, Security> securities;
    double trading_hours;
    vector<map<string, string>> executed_transactions; // simplified

    StockExchange() {
        securities["AAPL"] = {1500.0, {}};
        securities["GOOGL"] = {2700.0, {}};
        trading_hours = 6.5 * 60 * 60; // 6.5 hours in seconds
    }

    double last_traded_price(const string& security) {
        return securities.count(security) ? securities[security].price : -1;
    }

    pair<double, double> best_bid_and_offer(const string& security) {
        if (!securities.count(security)) return { -1, -1 };
        vector<double> bids, offers;
        for (auto* order : securities[security].orders) {
            if (order->side == "BUY") bids.push_back(order->price);
            if (order->side == "SELL") offers.push_back(order->price);
        }
        double best_bid = bids.empty() ? -1 : *max_element(bids.begin(), bids.end());
        double best_offer = offers.empty() ? -1 : *min_element(offers.begin(), offers.end());
        return {best_bid, best_offer};
    }

    bool accept_order(Order* order) {
        if (order->timestamp < trading_hours) {
            securities[order->security].orders.push_back(order);
            return true;
        }
        return false;
    }

    void match_orders(int current_hour);

    void execute_trade(Order* buy_order, Order* sell_order, int quantity, int current_hour);
};

// ------------------- OMS -------------------
class OrderManagementSystem {
public:
    Trader* trader;
    double cash;
    unordered_map<string, int> portfolio;

    OrderManagementSystem(Trader* t);

    double track_cash() { return cash; }

    void add_cash(double amount) { cash += amount; }

    bool withdraw_cash(double amount) {
        if (cash >= amount) { cash -= amount; return true; }
        return false;
    }

    double portfolio_value(StockExchange& exchange) {
        double total = 0;
        for (auto it = portfolio.begin(); it != portfolio.end(); ++it) {
            const string& sec = it->first;
            int qty = it->second;

            double price = exchange.last_traded_price(sec);
            if (price > 0) total += price * qty;
        }
        return total;

    }

    Order* place_buy_order(int id, const string& security, double price, int quantity, int current_hour, StockExchange& exchange);

    Order* place_sell_order(int id, const string& security, double price, int quantity, int current_hour, StockExchange& exchange);
};

// ------------------- Trader -------------------
struct Trader {
    int id;
    double initial_cash;
    unordered_map<string, int> initial_portfolio;
    OrderManagementSystem* oms;
    vector<Order*> orders;

    Trader(int trader_id, double cash, unordered_map<string, int> portfolio)
        : id(trader_id), initial_cash(cash), initial_portfolio(portfolio) {
        oms = new OrderManagementSystem(this);
    }

    void action(StockExchange& exchange, int current_time) {
        vector<string> secs;
        for (auto it = initial_portfolio.begin(); it != initial_portfolio.end(); ++it) {
            secs.push_back(it->first);
        }

        string security = secs[rand() % secs.size()];
        string action = (rand() % 2) ? "BUY" : "SELL";

        // unpack the pair manually
        pair<double, double> bid_offer = exchange.best_bid_and_offer(security);
        double best_bid = bid_offer.first;
        double best_offer = bid_offer.second;
        double price;
        int pick = rand() % 3; // 0: best_bid, 1: best_offer, 2: mid/random
        if (pick == 0 && best_bid > 0) price = best_bid;
        else if (pick == 1 && best_offer > 0) price = best_offer;
        else price = exchange.last_traded_price(security) * (0.95 + ((rand() % 11) / 100.0));

        Order* order = nullptr;
        if (action == "BUY") order = oms->place_buy_order(id, security, price, 1000, current_time, exchange);
        else order = oms->place_sell_order(id, security, price, 1000, current_time, exchange);

        if (order) orders.push_back(order);
    }
};

// ------------------- OMS Implementation -------------------
OrderManagementSystem::OrderManagementSystem(Trader* t) {
    trader = t;
    cash = t->initial_cash;
    portfolio = t->initial_portfolio;
}

Order* OrderManagementSystem::place_buy_order(int id, const string& security, double price, int quantity, int current_hour, StockExchange& exchange) {
    double total_cost = price * quantity;
    if (total_cost > cash) {
        double need = total_cost - cash;
        cout << "Trader " << id << " needs to add $" << need << " to buy.\n";
        cash += need;
    }
    Order* order = new Order{security, "BUY", price, quantity, current_hour, this};
    if (exchange.accept_order(order)) return order;
    delete order;
    return nullptr;
}

Order* OrderManagementSystem::place_sell_order(int id, const string& security, double price, int quantity, int current_hour, StockExchange& exchange) {
    if (quantity > portfolio[security]) {
        cout << "Trader " << id << " does not have enough " << security << " to sell.\n";
        return nullptr;
    }
    Order* order = new Order{security, "SELL", price, quantity, current_hour, this};
    if (exchange.accept_order(order)) return order;
    delete order;
    return nullptr;
}

// ------------------- StockExchange matching -------------------
void StockExchange::match_orders(int current_hour) {
        for (auto it = securities.begin(); it != securities.end(); ++it) {
        const string& security = it->first;
        auto& secData = it->second;

        vector<Order*> buys, sells;
        for (auto* o : secData.orders) {
            if (o->side == "BUY") buys.push_back(o);
            else sells.push_back(o);
        }

        sort(buys.begin(), buys.end(), [](Order* a, Order* b) {
            return (a->price == b->price) ? a->timestamp < b->timestamp : a->price > b->price;
        });
        sort(sells.begin(), sells.end(), [](Order* a, Order* b) {
            return (a->price == b->price) ? a->timestamp < b->timestamp : a->price < b->price;
        });

        while (!buys.empty() && !sells.empty()) {
            Order* buy = buys.front();
            Order* sell = sells.front();
            if (buy->price >= sell->price) {
                int qty = min(buy->quantity, sell->quantity);
                execute_trade(buy, sell, qty, current_hour);
                if (buy->quantity == 0) buys.erase(buys.begin());
                if (sell->quantity == 0) sells.erase(sells.begin());
            } else break;
        }

        secData.orders.clear();
        for (int i = 0; i < min(5, (int)buys.size()); i++)
            secData.orders.push_back(buys[i]);
        for (int i = 0; i < min(5, (int)sells.size()); i++)
            secData.orders.push_back(sells[i]);
    }
}

void StockExchange::execute_trade(Order* buy, Order* sell, int quantity, int current_hour) {
    double price = sell->price;
    double total_value = quantity * price;

    buy->oms->add_cash(-total_value);
    buy->oms->portfolio[buy->security] += quantity;

    sell->oms->add_cash(total_value);
    sell->oms->portfolio[sell->security] -= quantity;

    securities[buy->security].price = price;

    buy->quantity -= quantity;
    sell->quantity -= quantity;

    cout << "Executed trade: " << quantity << " " << buy->security
         << " @ " << price << " between Trader " << buy->oms->trader->id
         << " and Trader " << sell->oms->trader->id << "\n";
}

// ------------------- Main -------------------
int main() {
    srand(time(0));
    StockExchange exchange;
    vector<Trader*> traders;
    for (int i = 1; i <= 5; i++) {
        traders.push_back(new Trader(i, 1000, {{"AAPL", 1000}, {"GOOGL", 1000}}));
    }

    cout << "=== Initial Trader Portfolios ===\n";
    for (auto* t : traders) {
        cout << "Trader " << t->id << " Cash: " << t->oms->track_cash()
             << " Portfolio Value: " << t->oms->portfolio_value(exchange) << "\n";
    }

    int trading_hours = 1;
    for (int hour = 0; hour < trading_hours; hour++) {
        cout << "\nHour " << (hour+1) << ":\n";
        for (auto* t : traders) t->action(exchange, hour);
        exchange.match_orders(hour);
    }

    cout << "\n=== Final Trader Portfolios ===\n";
    for (auto* t : traders) {
        cout << "Trader " << t->id << " Cash: " << t->oms->track_cash()
             << " Portfolio Value: " << t->oms->portfolio_value(exchange) << "\n";
        for (auto it = t->oms->portfolio.begin(); it != t->oms->portfolio.end(); ++it) {
            const string& sec = it->first;
            int qty = it->second;
            cout << "   " << sec << ": " << qty << "\n";
        }
    }
}
