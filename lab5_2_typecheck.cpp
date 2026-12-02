// Проверка принадлежности классу и безопасное приведение типов
#include <iostream>
#include <string>
#include <typeinfo>
using namespace std;

class Base {
public:
    virtual ~Base() {}
    virtual string classname() { return "Base"; }
    virtual bool   isA(const string& name) { return name == "Base"; }
    virtual void   helloBase()  { cout << "hello from Base\n"; }
};

class Desc : public Base {
public:
    string classname() override { return "Desc"; }
    bool   isA(const string& name) override {
        // Desc является и Desc, и Base
        return name == "Desc" || Base::isA(name);
    }
    void helloDesc() { cout << "hello from Desc\n"; }
};

class Desc2 : public Desc {
public:
    string classname() override { return "Desc2"; }
    bool   isA(const string& name) override {
        return name == "Desc2" || Desc::isA(name);
    }
    void helloDesc2() { cout << "hello from Desc2\n"; }
};

int main() {
    Base* arr[3] = { new Base(), new Desc(), new Desc2() };

    cout << "==== 1. classname() ====\n";
    for (auto p : arr) cout << p->classname() << "  ";
    cout << "\n\n";
    // Проблемы classname():
    //  * нужно сравнивать СТРОКИ — опечатки ловятся только в рантайме;
    //  * нужно знать ВСЕ возможные имена классов;
    //  * нельзя спросить "является ли объект Base", не перечисляя наследников.

    cout << "==== 2. isA() ====\n";
    for (auto p : arr) {
        cout << p->classname() << ": "
             << "isA(Base)="  << p->isA("Base")
             << " isA(Desc)="  << p->isA("Desc")
             << " isA(Desc2)=" << p->isA("Desc2") << "\n";
    }
    // isA решает проблему: проверяет отношение наследования по цепочке.

    cout << "\n==== 3. ОПАСНОЕ приведение (C-style / reinterpret) ====\n";
    Base*  b = new Base();
    Desc*  dDanger = (Desc*)b;     // компилятор не проверит!
    cout << "Приведение прошло, но объект — не Desc.\n";
    // dDanger->helloDesc();  // <-- здесь была бы UB. Не вызываем.
    delete b;

    cout << "\n==== 4. Безопасное приведение: dynamic_cast ====\n";
    Base* mixed = new Desc();
    if (Desc* d = dynamic_cast<Desc*>(mixed)) {
        cout << "dynamic_cast успешно: ";
        d->helloDesc();
    } else {
        cout << "не Desc\n";
    }
    // проверка неуспеха
    Base* pure = new Base();
    if (dynamic_cast<Desc*>(pure) == nullptr)
        cout << "dynamic_cast вернул nullptr для чистого Base\n";
    delete mixed;
    delete pure;

    cout << "\n==== 5. Ручная безопасная проверка через isA ====\n";
    Base* obj = new Desc2();
    if (obj->isA("Desc")) {
        Desc* d = (Desc*)obj;   // теперь приведение корректно, т.к. проверили
        d->helloDesc();
    }
    delete obj;

    for (auto p : arr) delete p;
    return 0;
}