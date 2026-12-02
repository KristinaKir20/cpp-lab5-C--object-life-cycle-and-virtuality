// Виртуальные методы, перекрытие, виртуальный деструктор
#include <iostream>
using namespace std;

class Base {
public:
    Base()  { cout << "Base() ctor\n"; }
    virtual ~Base() { cout << "Base() dtor\n"; }   // виртуальный деструктор!

    // невиртуальный метод - перекрывается, но не переопределяется
    void nonVirtual() { cout << "Base::nonVirtual\n"; }

    // виртуальный метод - переопределяется
    virtual void virtualMethod() { cout << "Base::virtualMethod\n"; }

    // сценарий: method1 вызывает method2
    void callNonVirt() {
        cout << "Base::callNonVirt -> ";
        method2_nonvirt();          // решается на этапе КОМПИЛЯЦИИ по типу this
    }
    void callVirt() {
        cout << "Base::callVirt -> ";
        method2_virt();             // решается во время ВЫПОЛНЕНИЯ по реальному типу
    }

    void method2_nonvirt()        { cout << "Base::method2_nonvirt\n"; }
    virtual void method2_virt()   { cout << "Base::method2_virt\n"; }

    // "виртуальный конструктор" в C++ невозможен, используют такой паттерн:
    virtual Base* clone() const { return new Base(*this); }
};

class Desc : public Base {
public:
    Desc()  { cout << "Desc() ctor\n"; }
    ~Desc() override { cout << "Desc() dtor\n"; }

    void nonVirtual()                 { cout << "Desc::nonVirtual (перекрыт)\n"; }
    void virtualMethod() override     { cout << "Desc::virtualMethod (переопределён)\n"; }

    void method2_nonvirt()            { cout << "Desc::method2_nonvirt (перекрыт)\n"; }
    void method2_virt() override      { cout << "Desc::method2_virt (переопределён)\n"; }

    Base* clone() const override      { return new Desc(*this); }
};

// отдельная пара классов без виртуального деструктора — чтобы показать проблему
class BadBase {
public:
    BadBase()  { cout << "BadBase() ctor\n"; }
    ~BadBase() { cout << "BadBase() dtor (НЕ виртуальный)\n"; }
};
class BadDesc : public BadBase {
public:
    BadDesc()  { cout << "BadDesc() ctor\n"; }
    ~BadDesc() { cout << "BadDesc() dtor\n"; }
};

int main() {
    cout << "==== 1. Невиртуальный vs виртуальный метод ====\n";
    Desc d;
    Base*  pb = &d;
    Desc*  pd = &d;

    pb->nonVirtual();      // Base::nonVirtual  (по указателю на Base)
    pd->nonVirtual();      // Desc::nonVirtual  (по указателю на Desc)
    pb->virtualMethod();   // Desc::virtualMethod  (виртуальный — по реальному типу)
    pd->virtualMethod();   // Desc::virtualMethod

    cout << "\n==== 2. method1 вызывает method2 ====\n";
    cout << "-- через Base* на объект Desc --\n";
    pb->callNonVirt();     // Base::callNonVirt -> Base::method2_nonvirt (статическое связывание)
    pb->callVirt();        // Base::callVirt    -> Desc::method2_virt  (динамическое связывание)

    cout << "\n==== 3. Виртуальный деструктор ====\n";
    cout << "-- delete через Base* на Desc (деструктор виртуальный) --\n";
    Base* p1 = new Desc();
    delete p1;             // вызовутся ОБА деструктора, Desc потом Base

    cout << "\n-- delete через BadBase* на BadDesc (деструктор НЕ виртуальный!) --\n";
    BadBase* p2 = new BadDesc();
    delete p2;             // вызовется только ~BadBase -> UB, утечка полей BadDesc

    cout << "\n==== 4. Виртуальный конструктор через clone() ====\n";
    Base* orig = new Desc();
    Base* copy = orig->clone();     // создастся именно Desc
    copy->virtualMethod();          // Desc::virtualMethod
    delete orig;
    delete copy;

    return 0;
}