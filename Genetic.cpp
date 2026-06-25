#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>

struct Order {
    int weight;
    int money;
};

const int N = 50;          // количество заказов (Редактировать, если надо)
const int MAX_WEIGHT = 200;
const int POP_SIZE = 1000;
const int GENERATIONS = 5000;
const double MUTATION_RATE = 0.05;

std::vector<Order> orders;

// Ген — это 0 или 1 (взяли заказ или нет)
struct Individual {
    std::vector<int> genes;
    int fitness;

    Individual() {
        genes.resize(N);
        fitness = 0;
    };
};

// Фитнес-функция
int calculateFitness(Individual &ind) {
    int totalWeight = 0;
    int totalMoney = 0;

    for (int i = 0; i < N; i++) {
        if (ind.genes[i] == 1) {
            totalWeight += orders[i].weight;
            totalMoney += orders[i].money;
        };
    };

    if (totalWeight > MAX_WEIGHT) {
        int penalty = (totalWeight - MAX_WEIGHT) * 1000;
        return totalMoney - penalty;
    };

    return totalMoney;
};

// Случайный индивид
Individual randomIndividual() {
    Individual ind;
    for (int i = 0; i < N; i++) {
        ind.genes[i] = rand() % 2;
    };
    ind.fitness = calculateFitness(ind);
    return ind;
};

// Турнирный отбор
Individual selection(std::vector<Individual> &population) {
    int i1 = rand() % POP_SIZE;
    int i2 = rand() % POP_SIZE;
    return (population[i1].fitness > population[i2].fitness) ? population[i1] : population[i2];
};

// Кроссовер (одноточечный)
Individual crossover(Individual &p1, Individual &p2) {
    Individual child;
    int point = rand() % N;

    for (int i = 0; i < N; i++) {
        if (i < point)
            child.genes[i] = p1.genes[i];
        else
            child.genes[i] = p2.genes[i];
    };

    return child;
}

// Мутация
void mutate(Individual &ind) {
    for (int i = 0; i < N; i++) {
        if ((double)rand() / RAND_MAX < MUTATION_RATE) {
            ind.genes[i] = 1 - ind.genes[i];
        };
    };
};

int main() {
    srand(time(0));

    // Чтение данных
    std::ifstream file("Case3.txt");
    orders.resize(N);

    for (int i = 0; i < N; i++) {
        int x, w, m;
        file >> x >> w >> m;
        orders[x - 1] = {w, m};
    };
    file.close();

    // Инициализация популяции
    std::vector<Individual> population(POP_SIZE);
    for (int i = 0; i < POP_SIZE; i++) {
        population[i] = randomIndividual();
    };

    // Основной цикл
    for (int gen = 0; gen < GENERATIONS; gen++) {
        std::vector<Individual> newPopulation;

        for (int i = 0; i < POP_SIZE; i++) {
            Individual p1 = selection(population);
            Individual p2 = selection(population);

            Individual child = crossover(p1, p2);
            mutate(child);

            child.fitness = calculateFitness(child);
            newPopulation.push_back(child);
        };

        population = newPopulation;
    };

    // Найти лучший результат
    Individual best = population[0];
    for (auto &ind : population) {
        if (ind.fitness > best.fitness)
            best = ind;
    };

    // Вывод
    std::cout << "Orders: ";
    int TotalWeight = 0;
    int MaxMoney = 0;

    for (int i = 0; i < N; i++) {
        if (best.genes[i] == 1) {
            std::cout << i + 1 << " " << orders[i].weight << " " << orders[i].money << "\n";
            TotalWeight = TotalWeight + orders[i].weight;
            MaxMoney = MaxMoney + orders[i].money;
        };
    };
    std::cout << "\n";
    std::cout << "Weight: " << TotalWeight << "\n";
    std::cout << "Max money: " << MaxMoney << "\n";

    return 0;
};