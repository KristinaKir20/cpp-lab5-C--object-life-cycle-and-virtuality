// Умные указатели и управление временем жизни
#include <iostream>
#include <memory>
#include <vector>
using namespace std;

class Base {
public:
    string tag;
    Base(string t = "?") : tag(t) { cout << "  Base(\"" << tag << "\") ctor [addr=" << this << "]\n"; }
    ~Base()                      { cout << "  ~Base(\"" << tag << "\") dtor [addr=" << this << "]\n"; }
    void hello()                 { cout << "  hello from \"" << tag << "\"\n"; }
};

// ---- передача/возврат unique_ptr ----
void takeUniqueByRef(unique_ptr<Base>& p) {
    cout << "[takeUniqueByRef] указатель внутри функции всё ещё у p\n";
    p->hello();
}
void takeUniqueByValue(unique_ptr<Base> p) {
    cout << "[takeUniqueByValue] владение перемещено внутрь функции\n";
    p->hello();
}   // при выходе p разрушается -> объект удаляется
unique_ptr<Base> makeUnique(string tag) {
    return make_unique<Base>(tag);
}

// ---- передача/возврат shared_ptr ----
void takeShared(shared_ptr<Base> p) {
    cout << "[takeShared] use_count=" << p.use_count() << "\n";
    p->hello();
}   // счётчик уменьшится
shared_ptr<Base> makeShared(string tag) {
    return make_shared<Base>(tag);
}

int main() {
    cout << "===== 1. unique_ptr: базовое использование ====\n";
    {
        unique_ptr<Base> up = make_unique<Base>("U1");
        up->hello();
        // уникальное владение: перемещаем
        unique_ptr<Base> up2 = move(up);   // up теперь пуст
        cout << "up is " << (up ? "not null" : "null") << "\n";
    }   // здесь автоматически ~Base

    cout << "\n===== 2. unique_ptr: передача по ссылке ====\n";
    {
        auto up = make_unique<Base>("U2");
        takeUniqueByRef(up);      // объект жив
    }

    cout << "\n===== 3. unique_ptr: передача по значению (move) ====\n";
    {
        auto up = make_unique<Base>("U3");
        // takeUniqueByValue(up);  // НЕ скомпилируется: копирование запрещено
        takeUniqueByValue(move(up));
        cout << "после move up is " << (up ? "not null" : "null") << "\n";
    }

    cout << "\n===== 4. unique_ptr: возврат из функции ====\n";
    {
        auto up = makeUnique("U4");
        up->hello();
    }

    cout << "\n===== 5. unique_ptr в контейнере ====\n";
    {
        vector<unique_ptr<Base>> v;
        v.push_back(make_unique<Base>("V1"));
        v.push_back(make_unique<Base>("V2"));
        for (auto& p : v) p->hello();
    }   // все объекты уничтожены вместе с vector

    cout << "\n===== 6. shared_ptr: разделяемое владение ====\n";
    {
        auto sp1 = make_shared<Base>("S1");
        cout << "sp1.use_count=" << sp1.use_count() << "\n";
        {
            auto sp2 = sp1;                // копия -> счётчик++
            cout << "sp1.use_count=" << sp1.use_count() << "\n";
            takeShared(sp1);               // +1 на время вызова
            cout << "sp1.use_count после вызова=" << sp1.use_count() << "\n";
        }   // sp2 ушёл -> use_count вернулся к 1
        cout << "sp1.use_count в конце блока=" << sp1.use_count() << "\n";
    }   // последний shared_ptr удалил объект

    cout << "\n===== 7. shared_ptr возврат из функции ====\n";
    {
        auto sp = makeShared("S2");
        auto sp2 = sp;                     // use_count=2
        cout << "use_count=" << sp.use_count() << "\n";
    }

    cout << "\n===== 8. Сравнение с обычным локальным объектом ====\n";
    {
        Base local("LOCAL");               // dtor в конце блока
        auto up = make_unique<Base>("SMART"); // dtor тоже в конце блока
    }
    cout << "  разница: unique_ptr можно ПЕРЕМЕЩАТЬ/возвращать из функции,\n"
            "  при этом время жизни управляется RAII, а не областью видимости.\n";

    return 0;
}