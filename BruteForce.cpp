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
    /*for (int  i= 0; i<N; i++) {
        std::cout << i << " ";
        std::cout << "Weight: " << orders[i].weight << " ";
        std::cout << "Money: " << orders[i].money << "\n"; 
    };*/

    int MaxWeigth = 200; 
    int MaxMoney = 0;
    std::vector<int> BestOrders;
    BestOrders.resize(N);
    for (int i = 0; i<N; i++) {
        BestOrders[i] = 0;
    };

    std::vector<int> acceptedOrders;
    acceptedOrders.resize(N);
    for (int i = 0; i<N; i++) {
        acceptedOrders[i] = 0;
    };

    while(acceptedOrders[0]<2) {
        // Основной алгоритм
        // Тестовая демонстрация
        /*for (int i = 0; i<N; i++) {
            std:: cout << acceptedOrders[i] << " ";
        };*/
        //std::cout << "\n";
        int CaseWeight = 0;
        int CaseMoney = 0;
        for (int i = 0; i<N; i++) {
            if (acceptedOrders[i] == 1) {
                CaseWeight = CaseWeight + orders[i].weight;
                CaseMoney = CaseMoney + orders[i].money;
            };
        };
        if (CaseWeight <= MaxWeigth) {
            if (CaseMoney >= MaxMoney) {
                MaxMoney = CaseMoney;
                for (int i = 0; i<N; i++) {
                    BestOrders[i] = acceptedOrders[i];
                };
            };
        };
        //std:: cout << "- " << CaseWeight << "- " << CaseMoney << "\n";
        
        // Следующий случай
        acceptedOrders[N-1] = acceptedOrders[N-1]+1;
        for (int i = N-1; i>0; i--) {
            if (acceptedOrders[i]>=2) {
                acceptedOrders[i] = acceptedOrders[i] - 2;
                acceptedOrders[i-1] = acceptedOrders[i-1] + 1;
            };
        };
    };
    //std::cout << "\n";
    std::cout << "Orders: ";
    for (int i = 0; i<N; i++) {
        if (BestOrders[i] == 1) {
            std::cout << i+1 << " ";
        };
    };
    std::cout << "\n";
    std::cout << "MaxMoney: " << MaxMoney << "\n";
    return 0;
};