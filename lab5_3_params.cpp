// Передача объектов в функции: by value / by pointer / by reference
#include <iostream>
using namespace std;

class Base {
public:
    Base()                { cout << "  Base()      [addr=" << this << "]\n"; }
    Base(Base*  obj)      { cout << "  Base(Base*) [addr=" << this << "]\n"; }
    Base(Base&  obj)      { cout << "  Base(Base&) [addr=" << this << "]\n"; }
    virtual ~Base()       { cout << "  ~Base()     [addr=" << this << "]\n"; }
    virtual void who()    { cout << "  I'm Base\n"; }
};

class Desc : public Base {
public:
    Desc()                { cout << "  Desc()      [addr=" << this << "]\n"; }
    Desc(Desc*  obj)      { cout << "  Desc(Desc*)[addr=" << this << "]\n"; }
    Desc(Desc&  obj)      { cout << "  Desc(Desc&)[addr=" << this << "]\n"; }
    ~Desc() override      { cout << "  ~Desc()     [addr=" << this << "]\n"; }
    void who() override   { cout << "  I'm Desc\n"; }
    void onlyDesc()       { cout << "  onlyDesc()\n"; }
};

void func1(Base obj) {          // по значению -> КОПИЯ (и срезка до Base)
    cout << "[func1] получили копию, addr=" << &obj << "\n";
    obj.who();
    // Desc* d = dynamic_cast<Desc*>(&obj);  // всегда nullptr: уже Base!
}
void func2(Base* obj) {         // по указателю -> без копии
    cout << "[func2] указатель addr=" << obj << "\n";
    obj->who();
    if (Desc* d = dynamic_cast<Desc*>(obj)) d->onlyDesc();
}
void func3(Base& obj) {         // по ссылке -> без копии, объект тот же
    cout << "[func3] ссылка, адрес=" << &obj << "\n";
    obj.who();
    if (Desc* d = dynamic_cast<Desc*>(&obj)) d->onlyDesc();
}

int main() {
    cout << "========== Объект Base ==========\n";
    {
        cout << "Создаём Base b\n";
        Base b;
        cout << "-- func1(b) [by value] --\n";   func1(b);   // копия + dtor в конце
        cout << "-- func2(&b) [by pointer] --\n"; func2(&b);
        cout << "-- func3(b) [by reference] --\n"; func3(b);
        cout << "Конец блока, ~Base\n";
    }

    cout << "\n========== Объект Desc ==========\n";
    {
        cout << "Создаём Desc d\n";
        Desc d;
        cout << "-- func1(d) [by value] --\n";   func1(d);   // СРЕЗКА: копируется только Base-часть
        cout << "-- func2(&d) [by pointer] --\n"; func2(&d);
        cout << "-- func3(d) [by reference] --\n"; func3(d);
        cout << "Конец блока, ~Desc + ~Base\n";
    }

    cout << "\n========== Desc через Base* ==========\n";
    {
        Base* p = new Desc();
        cout << "-- func1(*p) --\n";  func1(*p);
        cout << "-- func2(p)  --\n";  func2(p);
        cout << "-- func3(*p) --\n";  func3(*p);
        delete p;
    }
    return 0;
}