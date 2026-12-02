// Возврат объектов из функций и жизненный цикл
#include <iostream>
using namespace std;

class Base {
public:
    Base()               { cout << "  Base()      [addr=" << this << "]\n"; }
    Base(Base*  obj)     { cout << "  Base(Base*) [addr=" << this << "]\n"; }
    Base(Base&  obj)     { cout << "  Base(Base&) [addr=" << this << "]\n"; }
    ~Base()              { cout << "  ~Base()     [addr=" << this << "]\n"; }
};

class Desc : public Base {
public:
    Desc()               { cout << "  Desc()      [addr=" << this << "]\n"; }
    Desc(Desc*  obj)     { cout << "  Desc(Desc*)[addr=" << this << "]\n"; }
    Desc(Desc&  obj)     { cout << "  Desc(Desc&)[addr=" << this << "]\n"; }
    ~Desc()              { cout << "  ~Desc()     [addr=" << this << "]\n"; }
};

// 1-3: статический локальный объект
Base  func1() { static Base b; cout << "[func1] return by value\n"; return b; }
Base* func2() { static Base b; cout << "[func2] return by pointer\n"; return &b; }
Base& func3() { static Base b; cout << "[func3] return by reference\n"; return b; }

// 4-6: динамический объект через new
Base  func4() { Base* p = new Base(); cout << "[func4] new + return by value\n"; return *p; }       // утечка
Base* func5() { cout << "[func5] new + return by pointer\n"; return new Base(); }
Base& func6() { Base* p = new Base(); cout << "[func6] new + return by reference\n"; return *p; }   // утечка, если не delete

int main() {
    cout << "===== 1. Статический, возврат по значению ====\n";
    { Base r = func1(); }   // копия static -> dtor копии; static умирает при выходе из программы

    cout << "\n===== 2. Статический, возврат по указателю ====\n";
    { Base* r = func2(); (void)r; }   // копии нет, static живёт до конца программы

    cout << "\n===== 3. Статический, возврат по ссылке ====\n";
    { Base& r = func3(); (void)r; }   // копии нет, static живёт до конца программы

    cout << "\n===== 4. new + возврат по значению (УТЕЧКА) ====\n";
    { Base r = func4(); }   // копия *p; сам *p НИКТО не удалил -> утечка

    cout << "\n===== 5. new + возврат по указателю ====\n";
    {
        Base* r = func5();
        delete r;           // правильное использование
    }

    cout << "\n===== 6. new + возврат по ссылке (можно delete по &) ====\n";
    {
        Base& r = func6();
        delete &r;          // так приходится делать — и легко забыть -> чаще утечка
    }

    cout << "\n===== конец программы: статические объекты будут разрушены =====\n";
    return 0;
}