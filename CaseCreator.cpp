#include <iostream>
#include <fstream>
#include <random>

int RandomNumber(int a, int b) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(a, b);
    return dist(gen);
};

int main() {
    std::ofstream file("Case3.txt");
    if (file.is_open()) {
        for (int i = 0; i<50; i++) {
            file << i+1 << " ";
            file << RandomNumber(1,10)*10 << " ";
            file << RandomNumber(2,10)*500 << "\n";
        };
        file.close();
    };

    return 0;
};