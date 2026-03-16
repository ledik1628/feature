#include <iostream>
#include <string>

// Контекст: Автомат
class VendingMachine;

// Абстрактное состояние
class State {
public:
    virtual void insertCoin(VendingMachine* vm) = 0;
    virtual void dispense(VendingMachine* vm) = 0;
    virtual void ejectCoin(VendingMachine* vm) = 0; // добавили возврат монеты
};

// Конкретные состояния
class NoCoinState : public State {
public:
    void insertCoin(VendingMachine* vm) override;
    void dispense(VendingMachine* vm) override {
        std::cout << "Вставьте монету сначала!" << std::endl;
    }
    void ejectCoin(VendingMachine* vm) override {
        std::cout << "Монет нет, возвращать нечего." << std::endl;
    }
};

class HasCoinState : public State {
public:
    void insertCoin(VendingMachine* vm) override {
        std::cout << "Монета уже вставлена!" << std::endl;
    }
    void dispense(VendingMachine* vm) override;
    void ejectCoin(VendingMachine* vm) override;
};

// новое состояние: напитки кончились
class SoldOutState : public State {
public:
    void insertCoin(VendingMachine* vm) override;
    void dispense(VendingMachine* vm) override {
        std::cout << "Напитки кончились!" << std::endl;
    }
    void ejectCoin(VendingMachine* vm) override {
        std::cout << "Автомат пуст, монета возвращена." << std::endl;
    }
};

// новое состояние: выигрыш
class WinnerState : public State {
public:
    void insertCoin(VendingMachine* vm) override {
        std::cout << "Подождите, сначала заберите выигрыш!" << std::endl;
    }
    void dispense(VendingMachine* vm) override;
    void ejectCoin(VendingMachine* vm) override {
        std::cout << "Монета возвращена (режим выигрыша)." << std::endl;
    }
};

class VendingMachine {
private:
    State* currentState;
    int count; // количество напитков
    int winCounter; // простой счетчик для имитации шанса выигрыша

public:
    VendingMachine(int numberDrinks) {
        count = numberDrinks;
        currentState = new NoCoinState();
        winCounter = 0; // сбрасываем счетчик выигрыша
    }

    ~VendingMachine() {
        delete currentState;
    }

    void setState(State* s) {
        delete currentState;
        currentState = s;
    }

    void insertCoin() {
        // если напитков нет, сразу переходим в состояние SoldOut
        if (count == 0) {
            std::cout << "Извините, вы продали все напитки!" << std::endl;
            setState(new SoldOutState());
            return;
        }
        currentState->insertCoin(this);
    }

    void dispense() {
        currentState->dispense(this);
    }

    void ejectCoin() {
        currentState->ejectCoin(this);
    }

    // геттеры и сеттеры для доступа из состояний
    int getCount() { return count; }
    void releaseDrink() {
        if (count > 0) count--;
    }

    bool isWinner() {
        winCounter++;
        return (winCounter % 4) == 0;
    }

    State** getStatePtr() { return &currentState; } // чтобы состояния могли менять его
};

// Реализация NoCoinState
void NoCoinState::insertCoin(VendingMachine* vm) {
    std::cout << "Монета вставлена." << std::endl;
    *(vm->getStatePtr()) = new HasCoinState();
}

// реализация HasCoinState
void HasCoinState::dispense(VendingMachine* vm) {
    vm->releaseDrink();
    std::cout << "Напиток выдан!" << std::endl;

    // проверка на выигрыш
    if (vm->isWinner() && vm->getCount() > 0) {
        std::cout << "УРА! Вы выиграли еще один напиток!" << std::endl;
        *(vm->getStatePtr()) = new WinnerState();
    }
    else {
        *(vm->getStatePtr()) = new NoCoinState();
    }
}

void HasCoinState::ejectCoin(VendingMachine* vm) {
    std::cout << "Монета возвращена." << std::endl;
    *(vm->getStatePtr()) = new NoCoinState();
}

// реализация SoldOutState
void SoldOutState::insertCoin(VendingMachine* vm) {
    std::cout << "Операция отменена: напитки кончились. Монета возвращена." << std::endl;
    *(vm->getStatePtr()) = new NoCoinState();
}

// реализация WinnerState
void WinnerState::dispense(VendingMachine* vm) {
    std::cout << "Выдача выигрышного напитка..." << std::endl;
    vm->releaseDrink();
    std::cout << "Заберите свой второй напиток!" << std::endl;
    *(vm->getStatePtr()) = new NoCoinState();
}


// ПОЧЕМУ STATE ЛУЧШЕ, ЧЕМ IF-ELSE?
//
// читаемость: В main классе (VendingMachine) нет огромных условий. Код становится короче.
//
// егче добавлять новое Когда нам понадобилось добавить состояние WinnerState или SoldOutState, мы просто создали новый класс
// Нам не пришлось лазить внутрь старых методов и ломать их логику
// Если бы мы писали на if-else, пришлось бы переписывать каждое действие
// (insertCoin, dispense), добавляя новые проверки везде
//
// меньше ошибок: логика каждого состояния изолирована в своем классе
// труднее случайно забыть проверить какое-то условие в общей куче кода


int main() {
    // создаем автомат с 2 напитками для теста
    VendingMachine vm(2);

    std::cout << "--- Тест 1: Попытка выдачи без монеты ---" << std::endl;
    vm.dispense();

    std::cout << "\n--- Тест 2: Вставка монеты и выдача ---" << std::endl;
    vm.insertCoin();
    vm.dispense();

    std::cout << "\n--- Тест 3: Возврат монеты (ejectCoin) ---" << std::endl;
    vm.insertCoin();
    vm.ejectCoin(); // новая функция
    vm.dispense(); // должно снова просить монету

    std::cout << "\n--- Тест 4: Покупка до конца и проверка SoldOut ---" << std::endl;
    // докупаем остатки (если повезло с выигрышем, их может быть больше)
    while (vm.getCount() > 0) {
        vm.insertCoin();
        vm.dispense();
    }

    // пытаемся купить, когда пусто
    vm.insertCoin();
    vm.dispense();   // должно сказать "Напитки кончились!"

    return 0;
}