#include <iostream>
#include <string>


class Button {
public:
    virtual std::string render() = 0;
};

class ScrollBar {
public:
    virtual std::string render() = 0;
};

class CheckBox{
public:
    virtual std::string render() = 0;
};


// Конкретные продукты для Windows
class WinButton : public Button {
public:
    std::string render() override { return "Windows Кнопка"; }
};

class WinScrollBar : public ScrollBar {
public:
    std::string render() override { return "Windows Скроллбар"; }
};

class WinCheckBox : public CheckBox {
public:
    std::string render() override { return "Windows чекбоксы"; }
};

// Конкретные продукты для macOS
class MacButton : public Button {
public:
    std::string render() override { return "macOS Кнопка"; }
};

class MacScrollBar : public ScrollBar {
public:
    std::string render() override { return "macOS Скроллбар"; }
};

class MacCheckBox : public CheckBox {
public:
    std::string render() override { return "macOS чекбоксы"; }
};

class LinuxButton : public Button {
public:
    std::string render() override { return "Linux Кнопка"; }
};

class LinuxScrollBar : public ScrollBar {
public:
    std::string render() override { return "Linux Скроллбар"; }
};

class LinuxCheckBox : public CheckBox {
public:
    std::string render() override { return "Linux чекбоксы"; }
};

// Абстрактная фабрика
class UIFactory {
public:
    virtual Button* createButton() = 0;
    virtual ScrollBar* createScrollBar() = 0;
    virtual CheckBox* createCheckBox() = 0;
};

// Конкретные фабрики
class WinFactory : public UIFactory {
public:
    Button* createButton() override { return new WinButton(); }
    ScrollBar* createScrollBar() override { return new WinScrollBar(); }
    CheckBox* createCheckBox() override { return new WinCheckBox(); }
};

class MacFactory : public UIFactory {
public:
    Button* createButton() override { return new MacButton(); }
    ScrollBar* createScrollBar() override { return new MacScrollBar(); }
    CheckBox* createCheckBox() override { return new MacCheckBox(); }
};

class LinuxFactory : public UIFactory {
public:
    Button* createButton() override { return new LinuxButton(); }
    ScrollBar* createScrollBar() override { return new LinuxScrollBar(); }
    CheckBox* createCheckBox() override { return new LinuxCheckBox(); }
};

int main() {
    // Выбираем фабрику по платформе
    setlocale(LC_ALL, "ru");
    UIFactory* factory = new WinFactory();  // Или MacFactory
    Button* btn = factory->createButton();
    ScrollBar* sb = factory->createScrollBar();
    std::cout << btn->render() << " и " << sb->render() << std::endl;  // Вывод: Windows Кнопка и Windows Скроллбар

    UIFactory* factory2 = new LinuxFactory();  // Или MacFactory
    Button* btn2 = factory2->createButton();
    ScrollBar* sb2 = factory2->createScrollBar();
    CheckBox* chb2 = factory2->createCheckBox();
    std::cout << btn2->render() << " и " << sb2->render() << chb2->render() << std::endl;  // Вывод: Windows Кнопка и Windows Скроллбар

    delete btn; delete sb; delete factory;
    return 0;
}