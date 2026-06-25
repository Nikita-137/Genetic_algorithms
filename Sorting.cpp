#include <iostream>
#include <vector>
#include <fstream>

class Order {
    public:
    int weight;
    int money;
    //Конструкторы
    Order() { //Дефолт
        weight = 0;
        money = 0;
    };
    Order(int a, int b) {
        weight = a;
        money = b;
    };
    //Функции
    double Count() {
        double x;
        x = money/weight;
        return x;
    };
};

int main() {
    const int N = 10;
    // Считывания данных из файла
    std::ifstream file("Case2.txt");
    std::vector<Order> orders;
    orders.resize(N);
    if (file.is_open()) {
        for (int i = 0; i<N; i++) {
            int x;
            int w;
            int m;

            file >> x >> w >> m;

            orders[x-1] = Order(w, m);
        };
    };
    file.close();

    //Тестовая демонстрация массива
    /*for (int  i= 0; i<5; i++) {
        std::cout << i << " ";
        std::cout << "Weight: " << orders[i].weight << " ";
        std::cout << "Money: " << orders[i].money << "\n"; 
    };*/

    std::vector<int> OrdersIndex;
    OrdersIndex.resize(N);
    for (int i = 0; i<N; i++) {
        OrdersIndex[i] = i+1;
    };

    for (int i = 0; i<N; i++) {
        for (int j = i; j<N; j++) {
            if (orders[i].Count() < orders[j].Count()) {
                Order crutch;
                crutch = orders[i];
                orders[i] = orders[j];
                orders[j] = crutch;

                int crutchInt;
                crutchInt = OrdersIndex[i];
                OrdersIndex[i] = OrdersIndex[j];
                OrdersIndex[j] = crutchInt;
            };
        };
    };

    //Тестовая демонстрация отсортированного массива массива
    for (int  i= 0; i<N; i++) {
        std::cout << OrdersIndex[i] << " ";
        std::cout << "Weight: " << orders[i].weight << " ";
        std::cout << "Money: " << orders[i].money << " "; 
        std::cout << "M/W: " << orders[i].Count() << "\n";
    };

    int MaxWeigth = 200; 
    int MaxMoney = 0;

    
    int WeightRemain = MaxWeigth;
    int k = 0;
    std::cout << "Orders: ";
    while(WeightRemain > 0 && k<N) {
        if (orders[k].weight<=WeightRemain) {
            std::cout << OrdersIndex[k] << " ";
            MaxMoney = MaxMoney + orders[k].money;
            WeightRemain = WeightRemain - orders[k].weight;
        };
        k = k + 1;
    };
    std::cout << "\n";
    std::cout << "MaxMoney: " << MaxMoney << "\n";

    return 0;
};