#include <iostream>
#include <string>

class IMsg {
public:
    std::string msg;
    virtual std::string get_text() = 0;
    virtual ~IMsg() = default;
};

class SMessage : public IMsg {
public:
    explicit SMessage(std::string msg) {
        this->msg = msg;
    }
    std::string get_text()override {
        return msg;
    }
};

class IMessageDecorator : public IMsg {
public:
    IMsg* obj;

    explicit IMessageDecorator(IMsg* obj) : obj(obj) {}
    ~IMessageDecorator() {
        delete obj;
    }
};

class ImportantMessage : public IMessageDecorator {
public:
    explicit ImportantMessage(IMsg* obj) : IMessageDecorator(obj) {}

    std::string get_text()override {
        return "{important}" + obj->get_text();
    }
};

class SignedMessage : public IMessageDecorator {
public:
    explicit SignedMessage(IMsg* obj) : IMessageDecorator(obj) {}

    std::string get_text()override {
        return obj->get_text() + "--Admin";
    }
};

class ToUpperMessage : public IMessageDecorator {
public:
    explicit ToUpperMessage(IMsg* obj) : IMessageDecorator(obj) {}

    std::string get_text()override {
        std::string* newStr = new std::string;
        for (char c : obj->get_text()) {
            *newStr += std::toupper(c);
        }
        msg = *newStr;
        return msg;
    }
};

class SquareBracketMessage : public IMessageDecorator {
public:
    explicit SquareBracketMessage(IMsg* obj) : IMessageDecorator(obj) {}

    std::string get_text()override {
        return "[" + obj->get_text() + "]";
    }
};


class ShifrMessage : public IMessageDecorator {
private:
    int start;
    int end;
public:
    explicit ShifrMessage(int start, int end, IMsg* obj) : IMessageDecorator(obj), start(start), end(end) {}

    std::string get_text()override {
        if (0 > start || obj->get_text().length() <= end) {
            throw std::exception();
        }
        std::string* newStr = new std::string;
        for (int i = 0; i < obj->get_text().length(); i++) {
            if (i >= start && i <= end) {
                *newStr += '*';
            }
            else{
                *newStr += obj->get_text()[i];
            }

        }
        msg = *newStr;
        return msg;
    }
};

/// <summary>
/// /////////////////////////////////
/// </summary>

class ICoffee {
public:
    virtual double get_cost() = 0;
    virtual std::string get_description() = 0;
    virtual ~ICoffee() = default;
};

class Coffee : public ICoffee {
public:
    double get_cost()override{
        return 50.0;
    }
    std::string get_description()override {
        return "Coffee";
    }
};

class ICoffeeDecorator : public ICoffee {
public:
    ICoffee* obj;

    explicit ICoffeeDecorator(ICoffee* obj) : obj(obj){}
    ~ICoffeeDecorator() {
        delete obj;
    }
};

class Milk : public ICoffeeDecorator {
public: 
    explicit Milk(ICoffee* obj) : ICoffeeDecorator(obj) {}

    double get_cost()override {
        return obj->get_cost() + 5.5;
    }
    std::string get_description()override {
        return obj->get_description() + "Plus milk";
    }
};


class Sugar : public ICoffeeDecorator {
public:
    explicit Sugar(ICoffee* obj) : ICoffeeDecorator(obj) {}

    double get_cost()override {
        return obj->get_cost() + 1.0;
    }
    std::string get_description()override {
        return obj->get_description() + "Plus sugar";
    }
};

class Chocolate : public ICoffeeDecorator {
public:
    explicit Chocolate(ICoffee* obj) : ICoffeeDecorator(obj) {}

    double get_cost()override {
        return obj->get_cost() + 10.0;
    }
    std::string get_description()override {
        return obj->get_description() + "Plus chocolate";
    } 
};
//class CoffeeWithMilk : public Coffee
//{
//public:
//    double get_cost() {
//        return 55.0;
//    }
//    std::string get_description() {
//        return "Coffee with milk";
//    }
//};
//
//class CoffeeWithMilkAndSugar : public Coffee
//{
//public:
//    double get_cost() {
//        return 57.5;
//    }
//    std::string get_description() {
//        return "Coffee with milk and sugar";
//    }
//};
//
//class CoffeeWithMilkAndSugarAndChocolate : public Coffee
//{
//public:
//    double get_cost() {
//        return 60.0;
//    }
//    std::string get_description() {
//        return "Coffee with milk and sugar and chocolate";
//    }
//};

int main()
{
    ICoffee* defaultCoffee = new Coffee();

    ICoffee* defaultCoffee1 = new Milk(new Coffee());

    ICoffee* defaultCoffee2 = new Sugar(new Milk(new Coffee()));

    ICoffee* defaultCoffee3 = new Chocolate(new Sugar(new Milk(new Coffee())));

    std::cout << defaultCoffee->get_cost() << defaultCoffee->get_description() << std::endl;
    std::cout << defaultCoffee1->get_cost() << defaultCoffee1->get_description() << std::endl;
    std::cout << defaultCoffee2->get_cost() << defaultCoffee2->get_description() << std::endl;
    std::cout << defaultCoffee3->get_cost() << defaultCoffee3->get_description() << std::endl;

    delete defaultCoffee;
    delete defaultCoffee1;
    delete defaultCoffee2;
    delete defaultCoffee3;


    IMsg* defMsg1 = new SMessage("hello");

    IMsg* defMsg2 = new ImportantMessage(new SMessage("hello"));

    IMsg* defMsg3 = new SignedMessage(new ImportantMessage(new SMessage("hello")));

    IMsg* defMsg4 = new ToUpperMessage(new SignedMessage(new ImportantMessage(new SMessage("hello"))));

    IMsg* defMsg5 = new SquareBracketMessage(new ToUpperMessage(new SignedMessage(new ImportantMessage(new SMessage("hello")))));

    IMsg* defMsg6 = new ShifrMessage(2, 5,new SquareBracketMessage(new ToUpperMessage(new SignedMessage(new ImportantMessage(new SMessage("hello"))))));

    std::cout << defMsg1->get_text() << std::endl;
    std::cout << defMsg2->get_text() << std::endl;
    std::cout << defMsg3->get_text() << std::endl;
    std::cout << defMsg4->get_text() << std::endl;
    std::cout << defMsg5->get_text() << std::endl;
    try {
        std::cout << defMsg6->get_text() << std::endl;
    }
    catch (...) {
        std::cout << "invalid range\n";
    }

    delete defMsg1;
    delete defMsg2;
    delete defMsg3;
    delete defMsg4;
    delete defMsg5;
    delete defMsg6;









    //Coffee* obj2 = new CoffeeWithMilk();
    //Coffee* obj3 = new CoffeeWithMilkAndSugar();
    //Coffee* obj4 = new CoffeeWithMilkAndSugarAndChocolate();

    //std::cout << obj1->get_cost() << " " << obj1->get_description() << std::endl;
    //std::cout << obj2->get_cost() << " " << obj2->get_description() << std::endl;
    //std::cout << obj3->get_cost() << " " << obj3->get_description() << std::endl;
    //std::cout << obj4->get_cost() << " " << obj4->get_description() << std::endl;

    //delete obj1;
    //delete obj2;
    //delete obj3;
    //delete obj4;
}