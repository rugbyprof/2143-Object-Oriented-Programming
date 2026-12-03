## Final Exam — Practice Questions

Every question here is a **variation** of one you have already seen on a quiz, worksheet, or test. The concept is the same; the details are not. Class names, values, call order, and sometimes the trap itself have been changed, so **read the code**. Don't answer from memory of the original.

The tag after each question (for example `W06 Q7`) tells you where the original lives, so you can go back and compare. Answers are in the [Practice Key](F01-Practice-Key.md). Try every question before you look.

Unless a question says otherwise, assume every snippet has `#include <iostream>`, `<string>`, `<vector>`, `<memory>` and `using namespace std;`.

| Part | Topic                                    | Sources                 |
| :--- | :--------------------------------------- | :---------------------- |
| 1    | Classes, Access Control, Stacks & Queues | Q01, W01, T01           |
| 2    | Constructors & Initializer Lists         | Q02, W02, W04, T01, T02 |
| 3    | Friends, Streams & Operator Overloading  | Q03, W02, W03, T01      |
| 4    | Inheritance                              | Q04, W05, T02           |
| 5    | Polymorphism                             | Q06, W06, T02           |
| 6    | Templates                                | Q07, W07                |
| 7    | Object Lifetime & Ownership              | W08 (and W03, W04)      |
| 8    | Designing with Objects                   | W09                     |

---

## Part 1 — Classes, Access Control, Stacks & Queues

### Question 1 · multiple choice · `T01 Q1`

Members of a class declared with the **`class`** keyword, before any access label appears, are:

- **A.** public
- **B.** protected
- **C.** private
- **D.** whatever access the first method has

### Question 2 · multiple choice · `T01 Q2–3`

A queue built on a **circular array** keeps two indexes, `front` and `rear`, but an array-based stack needs only `top`. That is because a queue:

- **A.** keeps its items sorted
- **B.** adds at one end and removes at the other
- **C.** stores twice as much data
- **D.** can never be resized

### Question 3 · class syntax · `Q01`

Write **only the data members** (no methods, no constructors) for each class. Assume `struct Node { int data; Node* next; };` already exists.

- **(a)** A `Stack` of ints built on a **singly linked list**.
- **(b)** A `Queue` of ints built on a **circular array** that can hold `capacity` items.

### Question 4 · find the error · `W01 Find the Error`

For each case: does it compile? If not, why not? If it compiles, what goes wrong when it runs?

**Case A**

```cpp
class Queue {
    int* array;
    int front;
    int rear;
    int size() {
        return rear - front;
    }
public:
    Queue() {
        array = new int[10];
        front = 0;
        rear = 0;
    }
};

int main() {
    Queue Q;
    cout << Q.size() << endl;
}
```

**Case B**

```cpp
class Stack {
    Node* top;
public:
    Stack() {
    }
    void push(int x) {
        Node* n = new Node{x, top};
        top = n;
    }
};
```

**Case C**: which numbered line fails, and why does the other one work?

```cpp
struct Point {
    int x;
    int y;
};

class Pixel {
    int x;
    int y;
    string color;
};

int main() {
    Point p;
    p.x = 3;      // (1)
    Pixel q;
    q.x = 3;      // (2)
}
```

### Question 5 · find the bug · `T01 Part 3`

```cpp
class Thermostat {
    double target;
    Thermostat(double start) {
        target = start;
    }
public:
    double getTarget() {
        return target;
    }
    void setTarget(double t) {
        target = t;
    }
};

int main() {
    Thermostat t(70.5);
    cout << t.getTarget() << endl;
}
```

Does this compile? Name the **exact** cause (not just "something is private") and give the fix.

### Question 6 · short answer · `W01 Short Answer`

- **(a)** Is a stack LIFO or FIFO? What about a queue?
- **(b)** If `top` were public in an array-based `Stack`, write one line in `main()` that would break the stack's invariant.
- **(c)** Using a `Queue` as your example, define **encapsulation** and **abstraction** in one sentence each.

### Question 7 · matching · `T01 Part 2`

Match each OOP concept to the **example** that shows it.

| Concept       | Letter |
| :------------ | :----: |
| Encapsulation |        |
| Inheritance   |        |
| Polymorphism  |        |

- **A.** A `Manager` class reuses everything in `Employee` and adds a `reports` member.
- **B.** `array` and `top` are private; callers can only `push()` and `pop()`.
- **C.** One `draw()` call does different things depending on which kind of shape receives it.

---

## Part 2 — Constructors & Initializer Lists

### Question 8 · write the code · `Q02`

```cpp
class Queue {
    int* array;
    int capacity;
    int front;
    int rear;
public:
    Queue() {
        array = new int[10];
        capacity = 10;
        front = 0;
        rear = 0;
    }
};
```

Add an **overloaded constructor** so that `Queue Q(250);` gives `Q` room for 250 items. Use a member initializer list.

### Question 9 · from usage to class · `T01 Parts 4 & 6`

```cpp
1   Flight F0;
2   Flight F1("AA", 1427, "DFW", "LAX", 3.5);
3   Flight F2("WN", 88, "AUS", "DEN");
4   F2.setGate("B12");
5   F1.delay(45);
6   F1.board();
```

Write the class **definition** (declarations only, no bodies). Every class needs a default constructor, the overloaded constructor(s) the usage shows, and a getter and setter for every data member. Add any other methods the usage calls. Use sensible names and types.

### Question 10 · implement the methods · `T01 Part 5`

```cpp
class Odometer {
private:
    double total;
    double trip;
public:
    Odometer();
    void Drive(double miles);
    void ResetTrip();
    double getTotal();
    double getTrip();
};
```

Implement `Drive` and `ResetTrip` **outside** the class. `Drive` adds `miles` to **both** `total` and `trip`. `ResetTrip` sets **only** the trip back to zero.

### Question 11 · predict the output · `T02 Q1–3, W04 Q7 & Constructor Challenge`

```cpp
class Lamp {
    string room;
    int watts;
public:
    Lamp() : room("None"), watts(40) {
        cout << "D ";
    }
    Lamp(string r) : room(r), watts(75) {
        cout << "O1 ";
    }
    Lamp(string r, int w) : room(r), watts(w) {
        cout << "O2 ";
    }
    Lamp(const Lamp& other) : room(other.room), watts(other.watts) {
        cout << "C ";
    }
    int getWatts() const {
        return watts;
    }
};

int main() {
    Lamp a("Desk");          // (1)
    Lamp b;                  // (2)
    Lamp c = a;              // (3)
    Lamp d("Floor", 60);     // (4)
    b = d;                   // (5)
    Lamp e(b);               // (6)
    cout << "| " << c.getWatts() << " " << e.getWatts() << endl;
}
```

- **(a)** Write the complete output.
- **(b)** Which constructor builds `c` on line (3)? Why, when the line contains `=`?
- **(c)** What runs on line (5), and what does it print?

### Question 12 · multiple choice · `T02 Q4, W02 Short Answer`

Which data member **must** be given its value in a constructor's initializer list?

- **A.** `string label;`
- **B.** `Engine& engine;`
- **C.** `int* data;`
- **D.** `double rate;`

### Question 13 · find the error · `W04 Q12`

```cpp
class Logger {
    ostream& out;
public:
    Logger(ostream& o) {
        out = o;
    }
};

int main() {
    Logger log(cout);
}
```

Does it compile? Why or why not? Rewrite the constructor so it works.

### Question 14 · multiple choice · `T02 Q5, W02 Short Answer`

```cpp
class Range {
    int low;
    int high;
public:
    Range(int x) : high(x), low(high - 1) {
    }
    void print() const {
        cout << low << " " << high << endl;
    }
};
// main():  Range r(10);  r.print();
```

Which statement is true?

- **A.** It prints `9 10`, because the list sets `high` first.
- **B.** Compile error: the initializer list is in the wrong order.
- **C.** It prints `10 9`.
- **D.** `low` holds garbage, because members are initialized in the order they are **declared**.

### Question 15 · find the error · `W02 Case D`

```cpp
class Timer {
    int minutes;
    int seconds;
public:
    Timer(int m) : minutes(m), seconds(0) {
    }
    Timer(int m, int s = 0) : minutes(m), seconds(s) {
    }
};

int main() {
    Timer a(5, 30);    // (1)
    Timer b(5);        // (2)
}
```

Which line fails to compile, and why? Give **two** different fixes.

### Question 16 · does it compile? · `W04 Q5`

```cpp
class Player {
    string name;
    int health;
public:
    Player(string n) : name(n), health(100) {
    }
    Player(string playerName) : name(playerName), health(50) {
    }
};
```

A student says the second constructor is a new overload because its parameter has a different name. Are they right? Explain.

### Question 17 · write the class · `W04 Write the Class (Book)`

Write a class `Laptop` with private members `brand` (string), `ramGB` (int), and `price` (double). Use **initializer lists** for all four constructors:

- a default constructor: `"Generic"`, `8`, `0.0`
- `Laptop(string b, int r)`: price is `0.0`
- `Laptop(string b, int r, double p)`
- a copy constructor

Then fill in the table.

```cpp
Laptop a;
Laptop b("Dell", 16);
Laptop c("Apple", 24, 1599.99);
Laptop d = c;
```

| Object | Constructor that runs | brand | ramGB | price |
| :----- | :-------------------- | :---- | :---- | :---- |
| a      |                       |       |       |       |
| b      |                       |       |       |       |
| c      |                       |       |       |       |
| d      |                       |       |       |       |

---

## Part 3 — Friends, Streams & Operator Overloading

### Question 18 · find the bug · `Q03 Find the Bug`

```cpp
class Rect {
    int width;
    int height;
public:
    Rect(int width, int height) {
        width = width;
        height = height;
    }
    int area() const {
        return width * height;
    }
};

int main() {
    Rect r(4, 5);
    cout << r.area() << endl;    // expected 20
}
```

What is wrong, and why doesn't the compiler stop it? Rewrite the constructor correctly.

### Question 19 · write the code · `Q03 Write the Code, T01 Overload ostream`

```cpp
class Coordinate {
    string label;
    double lat;
    double lon;
public:
    Coordinate(string l, double a, double b) : label(l), lat(a), lon(b) {
    }
    // (a) your friend declaration goes here
};
```

With `Coordinate c("Campus", 33.87, -98.52);` the line

```cpp
cout << "Meet at " << c << " at noon." << endl;
```

must print:

```
Meet at Campus: (33.87, -98.52) at noon.
```

- **(a)** Write the `friend` declaration that goes inside the class.
- **(b)** Write the `operator<<` definition below the class. Print **only** the part of the output that comes from the object.

### Question 20 · multiple choice · `W02 Case A`

Suppose `operator<<` is instead written as a **member** of `Coordinate`: `ostream& operator<<(ostream& os);`. Which line compiles?

- **A.** `cout << c;`
- **B.** `c << cout;`
- **C.** both
- **D.** neither

### Question 21 · short answer · `W02 Short Answer`

Your `operator<<` returns `ostream&`. Suppose it returned `void` instead. Which part of `cout << a << b << endl;` would fail, and why?

### Question 22 · find the error · `W03 Case B`

```cpp
class Fraction {
    int num;
    int den;
public:
    Fraction(int n = 0, int d = 1) : num(n), den(d) {
    }
    bool operator==(const Fraction& rhs) {
        return num * rhs.den == rhs.num * den;
    }
};

bool same(const Fraction& a, const Fraction& b) {
    return a == b;
}
```

Does `same` compile? Why or why not? Fix it with one word.

### Question 23 · find the error · `W03 Case C`

A student writes `operator<` for `Fraction` like this:

```cpp
bool operator<(const Fraction& rhs) const {
    return num < rhs.num;
}
```

It compiles. Give a pair of fractions for which it returns the **wrong** answer, then fix it. (Assume denominators are positive.)

### Question 24 · find the error · `W03 Case D`

```cpp
class Fraction {
    int num;
    int den;
public:
    Fraction(int n = 0, int d = 1) : num(n), den(d) {
    }
    Fraction operator*(const Fraction& rhs) const {
        return Fraction(num * rhs.num, den * rhs.den);
    }
};

int main() {
    Fraction a(1, 2);
    Fraction b = a * 3;   // (1)
    Fraction c = 3 * a;   // (2)
}
```

Which line does not compile? Why does the other one work? How do you make both work?

### Question 25 · fill in the blank · `W03 Fill in the Blank`

- **(a)** Inside a member function, the object the function was called on is `________`. (`this` is only a pointer to it.)
- **(b)** Written as a **member**, `operator+` takes ____ parameter(s). Written as a **non-member**, it takes ____.
- **(c)** `operator=` should return `________` so that `a = b = c;` works.
- **(d)** A member function that does not change the object should be marked `________`.

---

## Part 4 — Inheritance

### Question 26 · predict the output · `Q04 Q1, T02 Q7`

```cpp
class Seed {
public:
    Seed() {
        cout << "S ";
    }
    ~Seed() {
        cout << "~S ";
    }
};

class Sprout : public Seed {
public:
    Sprout() {
        cout << "Sp ";
    }
    ~Sprout() {
        cout << "~Sp ";
    }
};

class Tree : public Sprout {
public:
    Tree() {
        cout << "T ";
    }
    ~Tree() {
        cout << "~T ";
    }
};

int main() {
    cout << "go ";
    Tree t;
    {
        Sprout s;
        cout << "| ";
    }
    cout << "done ";
}
```

Write the complete output. Watch **when** each object leaves scope.

### Question 27 · who can see what? · `Q04 Q2, T02 Q9–12`

```cpp
class Vehicle {
    int mileage;
protected:
    string vin;
public:
    Vehicle(string v, int m) : mileage(m), vin(v) {
    }
    int getMileage() const {
        return mileage;
    }
};

class Truck : public Vehicle {
public:
    Truck(string v, int m) : Vehicle(v, m) {
    }
    void report() {
        cout << vin;            // (A)
        cout << mileage;        // (B)
        cout << getMileage();   // (C)
    }
};

int main() {
    Truck t("1FT", 120000);
    cout << t.getMileage();     // (D)
    cout << t.vin;              // (E)
}
```

- **(a)** Which lines do **not** compile?
- **(b)** A classmate says line (B) fails "because `mileage` isn't inherited." What's the correct reason?
- **(c)** The header is changed to `class Truck : Vehicle` (no keyword). Which **additional** line now fails, and why?
- **(d)** With `class Truck : protected Vehicle`, what access does `getMileage()` have inside `Truck`?

### Question 28 · override, overload, or neither? · `Q04 Q3, W05 Q6–7, T02 Q14`

```cpp
class Shape {
public:
    void draw();
    double area();
    double area(int precision);
};

class Circle : public Shape {
public:
    void draw();
    void resize(double factor);
};
```

| Pair                                       | OVERRIDDEN / OVERLOADED / NEITHER |
| :----------------------------------------- | :-------------------------------- |
| `Shape::area()` / `Shape::area(int)`       |                                   |
| `Shape::draw()` / `Circle::draw()`         |                                   |
| `Shape::area()` / `Circle::resize(double)` |                                   |

Inside `Circle::draw()`, write the line that runs `Shape`'s version first.

### Question 29 · find the error · `T02 Q8, W05 Case B`

```cpp
class Account {
protected:
    string owner;
public:
    Account(string o) : owner(o) {
    }
};

class Savings : public Account {
    double rate;
public:
    Savings(double r) : rate(r) {
    }
};

int main() {
    Savings s(0.04);
}
```

What happens, and why? Rewrite the `Savings` constructor so it works.

### Question 30 · write the code · `Q04 Write the Code, T02 B1, W05 Q8`

```cpp
class Vehicle {
protected:
    string make;
    int wheels;
public:
    Vehicle(string m, int w) : make(m), wheels(w) {
    }
    virtual ~Vehicle() {
    }
    virtual void describe() const {
        cout << make << " with " << wheels << " wheels" << endl;
    }
};
```

Write a class `ElectricCar` that **publicly** inherits from `Vehicle`. An electric car has an `int rangeMiles` and always has **4** wheels. Give it a constructor `ElectricCar(string m, int r)` that **chains** to the `Vehicle` constructor. Override `describe()` so it prints the `Vehicle` line first (by calling the base version), then `Range: 310 miles` (using the real range).

### Question 31 · multiple choice · `T02 Q15`

Which of these should **not** be modeled with inheritance?

- **A.** `Truck : Vehicle`
- **B.** `Savings : Account`
- **C.** `Room : House`
- **D.** `Square : Shape`

### Question 32 · multiple choice · `T02 Q13`

Inside `ElectricCar::describe()`, which line runs `Vehicle`'s version?

- **A.** `describe();`
- **B.** `this->describe();`
- **C.** `Vehicle::describe();`
- **D.** `super.describe();`

---

## Part 5 — Polymorphism

### Question 33 · predict the output · `Q06 Q1–4, W06 Q1, T02 Q16–18`

```cpp
class Appliance {
public:
    virtual ~Appliance() {
    }
    void start() {                       // NOT virtual
        cout << "A-start ";
    }
    virtual void stop() {
        cout << "A-stop ";
    }
};

class Toaster : public Appliance {
public:
    void start() {
        cout << "T-start ";
    }
    void stop() override {
        cout << "T-stop ";
    }
    void pop() {
        cout << "pop ";
    }
};

int main() {
    Toaster t;
    Appliance* ap = &t;    // base POINTER to a Toaster
    Appliance& ar = t;     // base REFERENCE to a Toaster
    t.start();      // (a)
    ap->start();    // (b)
    ar.start();     // (c)
    ap->stop();     // (d)
    ar.stop();      // (e)
}
```

- **(a)** What does each line (a)–(e) print?
- **(b)** `Appliance::start()` is made `virtual`. Which lines change? Which line can **never** change, and why?
- **(c)** The line `ap->pop();` is added to `main()`. What happens?

### Question 34 · multiple choice · `Q06 Q5, T02 Q19–20`

**(i)** Which call has the version that runs chosen at **run time**?

- **A.** `area(3.0);` where `area(int)` and `area(double)` both exist
- **B.** `Smaller(4, 9);` where `Smaller` is a function template
- **C.** `ar.stop();` where `stop()` is virtual and `ar` is an `Appliance&`
- **D.** `ap->start();` where `start()` is **not** virtual

**(ii)** Function overloading, operator overloading, and templates are all examples of:

- **A.** dynamic binding
- **B.** compile-time (static) polymorphism
- **C.** object slicing
- **D.** run-time polymorphism

### Question 35 · `virtual`, `override`, and the signature rules · `Q06 Q6–7, W06 Q5, T02 Q21–22`

Treat each numbered line as the **only** function in `Savings`. Write **OK** or **ERROR**, with the reason.

```cpp
class Account {
public:
    virtual ~Account() {
    }
    virtual void deposit(double amount);
    virtual string summary() const;
    void audit();                                // NOT virtual
};

class Savings : public Account {
public:
    void deposit(int amount) override;           // (1)
    string summary() override;                   // (2)
    void audit() override;                       // (3)
    void Deposit(double amount) override;        // (4)
    string summary() const override;             // (5)
    void deposit(double amount);                 // (6)  no 'override'
};
```

| Line  | OK / ERROR | Reason |
| :---: | :--------- | :----- |
|  (1)  |            |        |
|  (2)  |            |        |
|  (3)  |            |        |
|  (4)  |            |        |
|  (5)  |            |        |
|  (6)  |            |        |

### Question 36 · multiple choice · `Q06 Q8, W06 Q6, T02 Q23`

The word `override` is deleted from line (2) above, so it now compiles. Given `Account* a = new Savings();`, which version does `a->summary();` run?

- **A.** `Savings::summary()`
- **B.** `Account::summary()`, because `Savings`'s version hides it instead of overriding it
- **C.** both, base version first
- **D.** it crashes at run time

### Question 37 · predict the output · `Q06 Q9–12, W06 Q7–8, T02 Q24–25`

```cpp
class Employee {
protected:
    string name;
public:
    Employee(string n) : name(n) {
    }
    virtual ~Employee() {
    }
    virtual void title() {
        cout << name << endl;
    }
};

class Manager : public Employee {
public:
    Manager(string n) : Employee(n) {
    }
    void title() override {
        cout << "Manager " << name << endl;
    }
};

class Intern : public Employee {
public:
    Intern(string n) : Employee(n) {
    }
    void title() override {
        cout << "Intern " << name << endl;
    }
};

void showVal(Employee e) {
    e.title();
}
void showRef(Employee& e) {
    e.title();
}
void showPtr(Employee* e) {
    e->title();
}

int main() {
    Manager kim("Kim");
    Intern lee("Lee");
    showPtr(&kim);                            // (a)
    showVal(lee);                             // (b)
    showRef(lee);                             // (c)
    vector<Employee> staff = {kim, lee};
    staff[0].title();                         // (d)
    vector<Employee*> team = {&kim, &lee};
    team[0]->title();                         // (e)
}
```

- **(a)** What does each line (a)–(e) print?
- **(b)** Lines (b) and (d) ignore `virtual`. What is this problem called?
- **(c)** What **one-character** change to `showVal` fixes line (b)?

### Question 38 · virtual destructors · `Q06 Q13–16, W06 Q12–14, T02 Q26–27`

```cpp
class Sensor {
public:
    ~Sensor() {                          // not virtual
        cout << "~Sensor ";
    }
};

class Camera : public Sensor {
    char* frame;
public:
    Camera() : frame(new char[4096]) {
    }
    ~Camera() {
        cout << "~Camera ";
        delete[] frame;
    }
};

int main() {
    Sensor* s = new Camera();
    delete s;
    cout << "| ";
    Camera c;
}
```

- **(a)** As written, what does the program print? (Careful: there are **two** objects.)
- **(b)** What leaks?
- **(c)** The fix is one word. Which word, and where?
- **(d)** After the fix, what does the program print?
- **(e)** Finish the rule: "If a class has ________, give it a ________."

### Question 39 · one loop, many types · `T02 B2, W06 Q9`

```cpp
class Pet {
protected:
    string name;
public:
    Pet(string n) : name(n) {
    }
    virtual ~Pet() {
    }
    virtual void greet() {
        cout << name << " looks at you" << endl;
    }
    virtual void trick() {
        cout << name << " sits" << endl;
    }
};

class Dog : public Pet {
public:
    Dog(string n) : Pet(n) {
    }
    void greet() override {
        cout << name << " wags" << endl;
    }
    void trick() override {
        cout << name << " rolls over" << endl;
    }
};

class Cat : public Pet {
public:
    Cat(string n) : Pet(n) {
    }
    void trick() override {
        cout << name << " ignores you" << endl;
    }
};

class Parrot : public Pet {
public:
    Parrot(string n) : Pet(n) {
    }
    void greet() override {
        Pet::greet();
        cout << name << " says hello" << endl;
    }
};

vector<unique_ptr<Pet>> pets;
pets.push_back(make_unique<Dog>("Rex"));
pets.push_back(make_unique<Cat>("Tom"));
pets.push_back(make_unique<Parrot>("Polly"));
pets.push_back(make_unique<Pet>("Blob"));
for (auto& p : pets) {
    p->greet();
    p->trick();
}
```

| Object            | `p->greet()` prints | `p->trick()` prints |
| :---------------- | :------------------ | :------------------ |
| `Dog("Rex")`      |                     |                     |
| `Cat("Tom")`      |                     |                     |
| `Parrot("Polly")` |                     |                     |
| `Pet("Blob")`     |                     |                     |

### Question 40 · abstract classes · `W06 Q15–16, T02 Q28–29`

```cpp
class Plan {
protected:
    string label;
public:
    Plan(string l) : label(l) {
    }
    virtual ~Plan() {
    }
    virtual double monthlyFee() const = 0;
    string getLabel() const {
        return label;
    }
};

class Basic : public Plan {
public:
    Basic() : Plan("basic") {
    }
    double monthlyFee() const override {
        return 9.99;
    }
};

class Family : public Plan {
    int members;
public:
    Family(int m) : Plan("family"), members(m) {
    }
    double monthlyFee() {
        return 5.0 * members;
    }
};
```

| Code                                    | Compiles? Y / N |
| :-------------------------------------- | :-------------: |
| `Plan p("trial");`                      |                 |
| `Plan* p = new Basic();`                |                 |
| `Family f(4);`                          |                 |
| `Basic b;` then `Plan& r = b;`          |                 |
| `vector<Plan*> plans;`                  |                 |
| `Basic b;` then `cout << b.getLabel();` |                 |

Why is `Family` still abstract? What single change makes it concrete, and what keyword would have caught the mistake?

### Question 41 · write the code · `T02 B3, W06 Q17–18`

Use the `Shape` class below.

```cpp
class Shape {
protected:
    string label;
public:
    Shape(string l) : label(l) {
    }
    virtual ~Shape() {
    }
    virtual double area() const = 0;
    string getLabel() const {
        return label;
    }
};
```

- **(a)** Write a **concrete** class `Trapezoid` with three `double` members (`top`, `bottom`, `height`), a constructor `Trapezoid(double t, double b, double h)` that chains `Shape("trapezoid")`, and an `area()` that returns `(top + bottom) / 2 * height`.
- **(b)** Write `double averageArea(const vector<Shape*>& shapes)`. It returns the average area of the shapes, or `0` if the vector is empty. It must work for any `Shape`, including ones written next year.

### Question 42 · under the hood · `W06 Q19–20, T02 Q30`

Using the `Pet` classes from Question 39, write which class's version fills each vtable slot.

| vtable   | `greet` slot | `trick` slot |
| :------- | :----------- | :----------- |
| `Pet`    |              |              |
| `Dog`    |              |              |
| `Cat`    |              |              |
| `Parrot` |              |              |

True or false:

- **(a)** Every `Dog` object stores its own copy of the vtable.
- **(b)** Adding the first virtual function to a class usually makes each object a little bigger.
- **(c)** A call to a non-virtual function is looked up through the vtable.
- **(d)** `main()` sets each object's vptr.

### Question 43 · short answer · `W06 Q10, W06 Case D`

- **(a)** You add a `Hamster` to the pet program. With the virtual-function design, what code changes? With an `if (type == "dog") ... else if ...` design, what changes, and what happens if you forget one branch?
- **(b)** `Dog` gains a method `fetch()` that `Pet` does not have. Given `Pet* p = new Dog("Rex");`, what happens with `p->fetch();`? State the rule in one sentence: the pointer's type decides ________; the object's type decides ________.

---

## Part 6 — Templates

For Questions 44–47, use this function template:

```cpp
template <typename T>
T Smaller(T first, T second) {
    return first < second ? first : second;
}
```

### Question 44 · fill in the blank · `Q07 Q1, W07 Q1`

Word bank: **argument · compile · deduction · instantiation · parameter · run · specialization · typename · virtual**

- **(a)** In `template <typename T>`, `T` is a template ________. In `Smaller<int>(7, 2.5)`, `int` is a template ________.
- **(b)** When the compiler works out `T` from `Smaller(8, 3)`'s arguments, it is doing template argument ________.
- **(c)** The real `int Smaller(int, int)` the compiler generates is an ________ of the template. It is generated at ________ time.
- **(d)** `template <class T>` means exactly the same as `template <________ T>`.

### Question 45 · what is T? what prints? · `Q07 Q2, W07 Q2`

For each call, write the type the compiler uses for `T` and what `cout << Smaller(...)` prints. If the call does not compile, write **ERROR**.

| Call                                            | T is… | Prints |
| :---------------------------------------------- | :---- | :----- |
| (a) `Smaller(8, 3)`                             |       |        |
| (b) `Smaller(1.5, 2.5)`                         |       |        |
| (c) `Smaller(7, 2.5)`                           |       |        |
| (d) `Smaller<int>(7, 2.5)`                      |       |        |
| (e) `Smaller('b', 'B')`                         |       |        |
| (f) `Smaller(string("zebra"), string("Apple"))` |       |        |

Why can't the compiler pick a `T` for call (c)? Give one fix **other than** writing `<double>`.

### Question 46 · what a template requires · `W07 Q3–4`

```cpp
template <typename T>
T Spread(const vector<T>& values) {
    T low = values[0];
    T high = values[0];
    for (const T& value : values) {
        if (value < low) {
            low = value;
        }
        if (high < value) {
            high = value;
        }
    }
    return high - low;
}
```

- **(a)** List every operation `Spread` needs from `T`.
- **(b)** Write the result, or **ERROR** plus the missing operation:
  - `Spread(vector<int>{3, 9, 4})`
  - `Spread(vector<double>{2.5, 1.0, 4.0})`
  - `Spread(vector<string>{"b", "a"})`

### Question 47 · make it fit · `W07 Q5`

```cpp
class Card {
public:
    explicit Card(int rank) : rank_(rank) {
    }
    int Rank() const {
        return rank_;
    }
private:
    int rank_;
};

Card low = Smaller(Card(10), Card(3));    // ERROR
```

Write the **one** function (outside the class) that makes the last line compile and pick the lower rank. Do not change `Smaller` or `Card`.

### Question 48 · class template definitions · `W07 Q6`

```cpp
template <typename T>
class Pair {
public:
    Pair(const T& first, const T& second);
    const T& First() const;
    void Swap();              // exchange first_ and second_
private:
    T first_;
    T second_;
};
```

Write all three member functions **outside** the class, in the same header. What two things does every out-of-class template member definition need?

### Question 49 · compiles? Y / N · `W07 Q7–8`

```cpp
template <typename T, size_t Slots>
class Shelf {
public:
    bool Add(const T& item);
private:
    array<T, Slots> items_{};
    size_t count_ = 0;
};

template <typename T = int>
class Tally {
public:
    void Double() {
        value_ = value_ * 2;
    }
private:
    T value_{};
};
```

|   #   | Code                                         | Y / N | Why not? |
| :---: | :------------------------------------------- | :---: | :------- |
|   1   | `Shelf<string, 6> books;`                    |       |          |
|   2   | `Shelf<int, 3> a;  Shelf<int, 3> b;  a = b;` |       |          |
|   3   | `Shelf<int, 3> a;  Shelf<int, 5> b;  a = b;` |       |          |
|   4   | `int n = 4;  Shelf<int, n> c;`               |       |          |
|   5   | `constexpr int k = 4;  Shelf<int, k> d;`     |       |          |
|   6   | `Tally<> turns;`                             |       |          |
|   7   | `Tally<string> s;`                           |       |          |
|   8   | `Tally<string> s;  s.Double();`              |       |          |

What do lines 7 and 8 together show about class templates?

True or false:

- **(a)** `Pair<int>` and `Pair<double>` are the same type.
- **(b)** `Pair p{1, 2};` compiles and makes a `Pair<int>`.
- **(c)** Template member definitions belong in a `.cpp` file, the same as for ordinary classes.

### Question 50 · trace it · `W07 Q10`

Use the `Stack<T>` from W07: `Push` adds to the back of a `vector<T>`, `Pop` removes and returns the back (and throws `underflow_error` if empty), `Peek` returns the back, and `Size` returns the count.

```cpp
Stack<int> s;
s.Push(4);
s.Push(8);
cout << s.Pop() << "\n";    // (a)
s.Push(15);
s.Push(16);
cout << s.Peek() << "\n";   // (b)
cout << s.Size() << "\n";   // (c)
cout << s.Pop() << "\n";    // (d)
cout << s.Pop() << "\n";    // (e)
cout << s.Size() << "\n";   // (f)
s.Pop();
s.Pop();                    // (g)
```

Write (a)–(f). What happens at (g)?

### Question 51 · write the method · `W07 Q11–12`

- **(a)** Write `int Count(const T& item) const` as it would appear **inside** `Stack<T>`. It returns how many times `item` appears.
- **(b)** What new requirement does `Count` put on `T`? Can you still make a `Stack<Card>` if `Card` doesn't meet it?
- **(c)** Why does `Stack<T>` **hold** a `vector<T>` instead of inheriting from `vector<T>`? Name two things a user could do to the stack that would break last-in, first-out if it inherited.

### Question 52 · passing behavior in · `W07 Q18–19`

```cpp
template <typename T, typename Predicate>
vector<T> Filter(const vector<T>& items, Predicate keep) {
    vector<T> result;
    for (const T& item : items) {
        if (keep(item)) {
            result.push_back(item);
        }
    }
    return result;
}

bool IsOdd(int value) {
    return value % 2 != 0;
}

class Below {
public:
    explicit Below(int limit) : limit_(limit) {
    }
    bool operator()(int value) const {
        return value < limit_;
    }
private:
    int limit_;
};
```

Use `vector<int> scores = {55, 91, 37, 80, 64, 99};`

| Expression                                      | Result |
| :---------------------------------------------- | :----- |
| `Filter(scores, IsOdd)`                         |        |
| `Filter(scores, Below(65))`                     |        |
| `Filter(scores, [](int v) { return v >= 90; })` |        |

Write a function object class `Outside` so that `Filter(scores, Outside(50, 90))` keeps the scores **below 50 or above 90**. What does it return for `scores`? Why can't a plain function like `IsOdd` do this job as neatly?

### Question 53 · predict the order · `W07 Q20–21`

```cpp
template <typename T, typename Compare = less<T>>
class SortedList {
public:
    void Insert(const T& item) {
        auto position = items_.begin();
        while (position != items_.end() && compare_(*position, item)) {
            ++position;
        }
        items_.insert(position, item);
    }
private:
    vector<T> items_;
    Compare compare_;
};

struct ByLength {
    bool operator()(const string& left, const string& right) const {
        return left.size() < right.size();
    }
};
```

| List                                                                           | Contents, front to back |
| :----------------------------------------------------------------------------- | :---------------------- |
| `SortedList<int>` after inserting 3, 1, 3, 2                                   |                         |
| `SortedList<int, greater<int>>` after inserting 2, 7, 2, 9                     |                         |
| `SortedList<string, ByLength>` after inserting "goblin", "imp", "troll", "elf" |                         |

Are `SortedList<int>` and `SortedList<int, greater<int>>` the same type?

### Question 54 · specialization · `W07 Q22–23`

Use the W07 `Formatter` and `Show`: the **primary** template prints with `<<`, `Formatter<bool>` prints `yes`/`no`, `Formatter<string>` wraps the value in double quotes, and the **partial** specialization `Formatter<vector<T>>` prints `[a, b, ...]` by calling `Formatter<T>` on each element. `Show(label, value)` prints `label = <formatted value>`.

| Call                                                        | Prints |
| :---------------------------------------------------------- | :----- |
| `Show("hp", 42);`                                           |        |
| `Show("ratio", 0.5);`                                       |        |
| `Show("ready", false);`                                     |        |
| `Show("class", string("Rogue"));`                           |        |
| `Show("bag", vector<string>{"rope", "torch"});`             |        |
| `Show("map", vector<vector<bool>>{{true}, {false, true}});` |        |
| `Show("title", "Boss");`                                    |        |

Explain the last row: what is `T`, and which `Formatter` runs?

### Question 55 · CRTP · `W07 Q26–27`

```cpp
template <typename Derived>
class Comparable {
public:
    friend bool operator<(const Derived& left, const Derived& right) {
        return left.LessThan(right);
    }
    friend bool operator>(const Derived& left, const Derived& right) {
        return right.LessThan(left);
    }
    friend bool operator==(const Derived& left, const Derived& right) {
        return !left.LessThan(right) && !right.LessThan(left);
    }
};

template <typename Derived>
class Counted {
public:
    Counted() {
        ++alive_;
    }
    Counted(const Counted&) {
        ++alive_;
    }
    ~Counted() {
        --alive_;
    }
    static int Alive() {
        return alive_;
    }
private:
    static inline int alive_ = 0;
};

class Token : public Comparable<Token>, public Counted<Token> {
public:
    explicit Token(int value) : value_(value) {
    }
    bool LessThan(const Token& other) const {
        return value_ < other.value_;
    }
private:
    int value_;
};

class Badge : public Comparable<Badge>, public Counted<Badge> {
    /* same idea, compares levels */
};

Token five(5);
Token nine(9);
cout << (five < nine);              // (a)
cout << (five > nine);              // (b)
cout << (five == Token(5));         // (c)
{
    Token t(1);
    Token copy = t;
    Token other(2);
    cout << Token::Alive();         // (d)
}
cout << Token::Alive();             // (e)
Badge gold(3);
Badge silver = gold;
cout << Counted<Badge>::Alive();    // (f)
```

- Write (a)–(f). (`bool` prints as `1` or `0`.)
- Why does `Badge` get its own count, separate from `Token`'s?
- Does `five < gold` compile? Is that good or bad?

### Question 56 · concepts · `W07 Q28–29`

```cpp
template <typename T>
concept Rankable = requires(const T& item) {
    { item.Label() } -> convertible_to<string>;
    { item.Points() } -> totally_ordered;
};
```

| Type                                                                  | Satisfies `Rankable`? Y / N | If N, why? |
| :-------------------------------------------------------------------- | :-------------------------: | :--------- |
| `struct Hero { string Label() const; int Points() const; };`          |                             |            |
| `struct Rock { string Name() const; int Weight() const; };`           |                             |            |
| `double`                                                              |                             |            |
| `struct Ghost { string Label() const; string Points() const; };`      |                             |            |
| `struct Bot { int Label() const; int Points() const; };`              |                             |            |
| `struct Drone { string Label() const; int Points(); };`               |                             |            |
| `struct Robot { const char* Label() const; double Points() const; };` |                             |            |

Then write a concept `Addable` that is satisfied when `a + b` compiles for `const T& a, const T& b`, and the first line of a function template `Sum` that only accepts a `vector` of `Addable` things.

### Question 57 · find the error · `W07 Find the Error`

**Case A** (three files): `Pair.h` holds only the class declaration. `Pair.cpp` holds the member definitions. `main.cpp` includes `Pair.h` and does `Pair<int> p(1, 2); cout << p.First();`. Each `.cpp` compiles. What fails, at which step, and what is the fix?

**Case B**: find **two** mistakes.

```cpp
template <typename T>
class Pair {
public:
    void Swap();
private:
    T first_;
    T second_;
};

void Pair::Swap() {
    T temp = first_;
    first_ = second_;
    second_ = temp;
}
```

**Case C**: what's wrong? If the user really must choose the size, how should `Shelf` be redesigned?

```cpp
int slots;
cout << "How many slots? ";
cin >> slots;
Shelf<string, slots> shelf;
```

**Case D**: why can't the compiler work out the type, when `Pair p{1, 2};` worked?

```cpp
Stack s;
s.Push(2.5);
```

### Question 58 · pick the tool · `W07 Q25, Q30`

Write **TEMPLATE**, **VIRTUAL**, or **BOTH**.

- **(a)** A `RingBuffer` that stores audio samples (`float`) in one program and chat messages (`string`) in another
- **(b)** A photo editor that loads filter plugins by name from a config file at run time
- **(c)** A `Histogram` that counts `int`s, `char`s, or `string`s
- **(d)** A turn loop over a mixed army of `Archer`s and `Knight`s that calls `act()` on each
- **(e)** One `Make<Derived>(name)` function that builds any `Unit` subclass and returns a `unique_ptr<Unit>`

---

## Part 7 — Object Lifetime & Ownership

Questions 59, 64, and 67 use this `Tracer`. It prints when an object is born (`+`), copied (`copy:`, name plus `'`), moved (`move:`, name plus `*`, and the source is renamed `~`), or destroyed (`-`).

```cpp
class Tracer {
public:
    Tracer(const string& name) : name_(name) {
        cout << "+" << name_ << " ";
    }
    Tracer(const Tracer& other) : name_(other.name_ + "'") {
        cout << "copy:" << name_ << " ";
    }
    Tracer(Tracer&& other) noexcept : name_(other.name_ + "*") {
        other.name_ = "~";
        cout << "move:" << name_ << " ";
    }
    ~Tracer() {
        cout << "-" << name_ << " ";
    }
private:
    string name_;
};
```

### Question 59 · when do objects die? · `W08 Q1–2`

```cpp
void Inspect(Tracer t) {
    cout << "inspect ";
}
void Borrow(const Tracer& t) {
    cout << "borrow ";
}

int main() {
    Tracer x("X");
    Tracer* h = new Tracer("H");
    {
        Tracer y("Y");
        Inspect(x);
        Borrow(y);
        Tracer z("Z");
    }
    Tracer* leak = new Tracer("L");
    delete h;
    cout << "end ";
}
```

- **(a)** Write the complete output, in order.
- **(b)** Which object is created but never destroyed? Why doesn't the pointer `leak` going out of scope destroy it?
- **(c)** Why does `Inspect` print a copy but `Borrow` doesn't?

### Question 60 · which special member runs? · `W08 Q3`

`Playlist` has all five special members written (destructor, copy constructor, copy assignment, move constructor, move assignment). `void Play(Playlist p);` takes a copy; `void Inspect(const Playlist& p);` borrows.

| Line                         | Runs |
| :--------------------------- | :--- |
| `Playlist a(20);`            |      |
| `Playlist b(a);`             |      |
| `Playlist c = b;`            |      |
| `b = c;`                     |      |
| `Play(a);`                   |      |
| `Inspect(a);`                |      |
| `Playlist& r = a;`           |      |
| `Playlist d = std::move(c);` |      |

Choose from: **ctor**, **copy ctor**, **copy assign**, **move ctor**, **none**.

### Question 61 · find the bug · `W08 Q4–5`

```cpp
class Gradebook {
public:
    explicit Gradebook(int count) : scores_(new double[count]), count_(count) {
    }
    ~Gradebook() {
        delete[] scores_;
    }
    // copy constructor written correctly (deep copy)
private:
    double* scores_;
    int count_;
};
```

Each `operator=` below has exactly **one** serious bug. Name it.

**Version 1**

```cpp
Gradebook& operator=(const Gradebook& other) {
    if (this == &other) {
        return *this;
    }
    scores_ = new double[other.count_];
    for (int i = 0; i < other.count_; ++i) {
        scores_[i] = other.scores_[i];
    }
    count_ = other.count_;
    return *this;
}
```

**Version 2** (hint: `g = g;`)

```cpp
Gradebook& operator=(const Gradebook& other) {
    delete[] scores_;
    scores_ = new double[other.count_];
    for (int i = 0; i < other.count_; ++i) {
        scores_[i] = other.scores_[i];
    }
    count_ = other.count_;
    return *this;
}
```

**Version 3**: this one copies correctly. Which line no longer compiles, `a = b;` or `a = b = c;`? Why?

```cpp
void operator=(const Gradebook& other) {
    if (this == &other) {
        return;
    }
    // ... correct deep copy ...
}
```

Finally: with **no** `operator=` written at all, what goes wrong after `a = b;`?

### Question 62 · write it correctly · `W08 Q6–7`

- **(a)** Write a correct copy assignment operator for `Gradebook`. Handle self-assignment, don't leak, deep copy, and return the right thing.
- **(b)** Write the **move constructor** `Gradebook(Gradebook&& other) noexcept`. What must happen to `other`, and what goes wrong if you skip that step?
- **(c)** Why can a move constructor promise `noexcept` when a deep copy can't?

### Question 63 · Rule of Zero · `W08 Q11–12`

- **(a)** Rewrite `Gradebook` (constructor, `Set(int i, double score)`, `Get(int i)`, `Count()`) so it needs **none** of the five special members and still copies and moves correctly.
- **(b)** Who now does the work the hand-written destructor and copy operations used to do?
- **(c)** A teammate adds an empty `~Gradebook() {}` "just to be safe." What does that cost?

### Question 64 · copy or move? · `W08 Q9–10`

Run in order. `Build()` is `Tracer Build() { return Tracer("B"); }`, and `v` is a `vector<Tracer>` that has already called `v.reserve(4);`.

|   #   | Line                         | Output |
| :---: | :--------------------------- | :----- |
|   1   | `Tracer p("P");`             |        |
|   2   | `Tracer q = std::move(p);`   |        |
|   3   | `Tracer r = q;`              |        |
|   4   | `Tracer s = Build();`        |        |
|   5   | `v.push_back(r);`            |        |
|   6   | `v.emplace_back("E");`       |        |
|   7   | `v.push_back(Tracer("N"));`  |        |
|   8   | `v.push_back(std::move(s));` |        |

- After line 2, what is `p`'s name? Is `p` still a valid object?
- Why did line 4 print no copy and no move?
- Why does line 7 print three things while line 6 prints one?

### Question 65 · true / false · `W08 Q8, Q11`

- **(a)** `std::move(x)` by itself moves nothing; it is only a cast.
- **(b)** A moved-from `string` is guaranteed to be empty.
- **(c)** Declaring a destructor (even an empty one) stops the compiler from generating the move operations.
- **(d)** A class whose members are all `string`, `vector`, and `unique_ptr` usually needs no hand-written special members.
- **(e)** A `unique_ptr` can be copied as long as the copy is `const`.

### Question 66 · deleted copies · `W08 Q13–14`

```cpp
class Socket {
public:
    explicit Socket(const string& address);
    ~Socket();                                     // closes the connection
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
};
```

| Code                                             | Compiles? Y / N | Why? |
| :----------------------------------------------- | :-------------: | :--- |
| `Socket s("10.0.0.1");`                          |                 |      |
| `Socket t(s);`                                   |                 |      |
| `void Send(Socket& sock);` then `Send(s);`       |                 |      |
| `void Send(Socket sock);` then `Send(s);`        |                 |      |
| `vector<Socket> pool;` then `pool.push_back(s);` |                 |      |

Classify each class as **Zero**, **Three/Five**, or **copying deleted**:

- **(a)** `Die` with an `int faces_`
- **(b)** `Deck` with a `vector<Card> cards_`
- **(c)** `Image` with `unsigned char* pixels_ = new unsigned char[w * h]`
- **(d)** `Army` with a `vector<unique_ptr<Unit>> units_` (copying an army makes no sense)
- **(e)** `Profile` with a `string name_` and a `vector<string> tags_`

### Question 67 · RAII and exceptions · `W08 Q15–16`

```cpp
void Risky(int n) {
    Tracer guard("g" + to_string(n));
    int* data = new int[50];
    if (n == 2) {
        throw runtime_error("bad");
    }
    delete[] data;
    cout << "ok" << n << " ";
}

int main() {
    try {
        Risky(1);
        Risky(2);
        Risky(3);
    } catch (const exception& e) {
        cout << "caught:" << e.what() << " ";
    }
}
```

- **(a)** Write the output.
- **(b)** Did `guard`'s destructor run when the exception was thrown? What leaked? Does `Risky(3)` run?
- **(c)** Change **one line** so nothing can leak, with no `delete` and no `try`.

### Question 68 · smart pointers · `W08 Q17`

```cpp
auto s1 = make_shared<Tracer>("S");
cout << s1.use_count();           // (a)
auto s2 = s1;
auto s3 = s2;
cout << s1.use_count();           // (b)
s2.reset();
cout << s1.use_count();           // (c)
weak_ptr<Tracer> w = s3;
cout << s3.use_count();           // (d)
{
    auto s4 = w.lock();
    cout << s1.use_count();       // (e)
}
s1.reset();
cout << w.expired();              // (f)
s3.reset();                       // (g) what prints?
cout << w.expired();              // (h)
auto u = make_unique<Tracer>("U");
unique_ptr<Tracer> u2 = std::move(u);
cout << (u == nullptr);           // (i)
// auto u3 = u2;                  // (j) compiles?
```

Write (a)–(j). (`bool` prints as `1`/`0`.)

### Question 69 · the cycle · `W08 Q18`

```cpp
class Owner {
    shared_ptr<Pet> pet_;        // ~Owner() prints "~Owner"
};
class Pet {
    shared_ptr<Owner> owner_;    // ~Pet() prints "~Pet"
};

{
    auto sam = make_shared<Owner>("Sam");
    auto rex = make_shared<Pet>("Rex");
    sam->Adopt(rex);       // pet_ holds rex
    rex->SetOwner(sam);    // owner_ holds sam
}
cout << "end";
```

- **(a)** Just before the `}`, what are `sam.use_count()` and `rex.use_count()`?
- **(b)** What prints? Why?
- **(c)** Change one member's type to fix it. Which one, and to what?

### Question 70 · ownership is a design decision · `W08 Q19–21`

Match each signature to its meaning.

| Signature                                   | Letter |
| :------------------------------------------ | :----: |
| `void Play(const Song& s)`                  |        |
| `void Enqueue(unique_ptr<Song> s)`          |        |
| `unique_ptr<Song> Load(const string& file)` |        |
| `void Share(shared_ptr<Song> s)`            |        |
| `void Preview(const Song* s)`               |        |
| `const Song& Current() const`               |        |

- **A.** Gives ownership to the caller.
- **B.** Borrows, read-only, and it might be null.
- **C.** Takes ownership; the caller gives it up.
- **D.** Lets the caller look at something this object owns.
- **E.** Becomes one of several owners.
- **F.** Borrows, read-only, never null.

Pick the member type: **value**, **reference**, **unique_ptr**, **shared_ptr**, or **weak_ptr**.

- **(a)** A `Deck` holds its `Card`s
- **(b)** A `Renderer` needs the `Window` that `main()` owns and that outlives it
- **(c)** An `Army` holds `Archer`s and `Knight`s through their base class `Unit`
- **(d)** Many `Tile`s draw from one `SpriteSheet`, which should be freed when the last tile is gone
- **(e)** A `Child` refers back to the `Parent` that owns it
- **(f)** `main()` holds the one `Difficulty` strategy chosen at run time

Why is `vector<Card>` right for a `Deck`, but `vector<Unit>` wrong for an `Army`?

### Question 71 · find the error · `W08 Find the Error`

All four compile. What's wrong with each?

**Case A**

```cpp
const vector<int>& MakeScores() {
    vector<int> scores = {90, 85, 77};
    return scores;
}
```

**Case B**

```cpp
vector<int> v = {1, 2, 3};
int* p = &v[0];
v.push_back(4);
v.push_back(5);
cout << *p;
```

**Case C**

```cpp
Widget* w = new Widget();
shared_ptr<Widget> a(w);
shared_ptr<Widget> b(w);
```

**Case D**

```cpp
vector<string> names = {"Ada"};
string taken = std::move(names[0]);
cout << names[0].size();
```

---

## Part 8 — Designing with Objects

### Question 72 · name the relationship · `W09 Q1–2`

Write **dependency**, **association**, **aggregation**, **composition**, or **inheritance**.

- **(a)** `class Deck { vector<Card> cards_; };`
- **(b)** `class Renderer { Window& window_; };`
- **(c)** `class Library { vector<Book*> books_; };` (books are donated and later moved to other libraries)
- **(d)** `double Shipping(const Order& order);` as a member of `PriceCalculator`
- **(e)** `class House { Room rooms_[6]; Roof roof_; };`
- **(f)** `class Poker : public CardGame { ... };`
- **(g)** `class Army { vector<unique_ptr<Unit>> units_; };`
- **(h)** `class Tile { shared_ptr<SpriteSheet> sheet_; };` (many tiles share one sheet)

A sports `Team` and its `Player`s: aggregation or composition? What single question decides it?

### Question 73 · is it really "is-a"? · `W09 Q3`

Use the W09 `Rectangle` and `Square` (`Square` overrides both setters to keep its width and height equal).

```cpp
void Resize(Rectangle& shape) {
    shape.SetHeight(3);
    shape.SetWidth(6);
    cout << shape.Area() << " ";
}

Rectangle r;
Square s;
Resize(r);
Resize(s);
```

What prints? Nothing crashed, so what went wrong, which principle does it break, and whose "fault" is it?

### Question 74 · is-a or has-a? · `W09 Q4, T02 Q15`

Write **IS-A OK** or **USE HAS-A**. For HAS-A, name the member it should be.

- **(a)** `class Smartphone : public Battery`
- **(b)** `class Queue : public vector<int>`
- **(c)** `class Archer : public Unit` (always used through `Unit&`)
- **(d)** `class Playlist : public Song` ("both have a title")
- **(e)** `class TuiView : public GameView`
- **(f)** `class Student : public Person`, but a student may graduate and become an alumnus

### Question 75 · coupling and cohesion · `W09 Q5`

```cpp
void ReceiptPrinter::Print(const Store& store) {
    cout << store.getRegister(2).getCurrentSale().getCustomer().getName() << endl;
    double total = 0;
    for (const Item& item : store.getRegister(2).getCurrentSale().getItems()) {
        total += item.getPrice() * item.getQuantity();
    }
    if (total > 100) {
        total = total * 0.9;    // loyalty discount
    }
    cout << "Total: " << total << endl;
}
```

- **(a)** List every class the printer has to know about.
- **(b)** Quote one expression that breaks the Law of Demeter.
- **(c)** Is the discount rule a printing job or a business-rules job? What goes wrong when you add an emailed receipt?
- **(d)** Apply "tell, don't ask": what method should `Sale` have?

### Question 76 · dependency inversion · `W09 Q6`

```cpp
class Dice {
public:
    virtual ~Dice() = default;
    virtual int Roll() = 0;
};

class FixedDice : public Dice {          // replays a list, then wraps around
public:
    explicit FixedDice(vector<int> rolls) : rolls_(rolls) {
    }
    int Roll() override {
        int value = rolls_[next_ % rolls_.size()];
        ++next_;
        return value;
    }
private:
    vector<int> rolls_;
    size_t next_ = 0;
};

class Combat {
public:
    explicit Combat(Dice& dice) : dice_(dice) {
    }
    int Damage(int bonus) {
        return dice_.Roll() * 2 + bonus;
    }
private:
    Dice& dice_;
};
```

- **(a)** `FixedDice dice({3, 5, 1}); Combat combat(dice);` Four calls to `combat.Damage(1)` return ___, ___, ___, ___.
- **(b)** Write a test that checks a roll of 5 with bonus 1 does 11 damage. Why couldn't you write it reliably if `Damage` called `rand()` directly?
- **(c)** `Combat` stores `Dice&`. What is that relationship, and who must outlive whom?

### Question 77 · Strategy · `W09 Q7–8`

A `Dealer` holds a `unique_ptr<HitStrategy>` and answers `"hit"` or `"stand"` by asking it. `Timid` hits below 13, `Standard` hits below 17, and `Bold` hits below 19.

| Dealer's strategy                         | total 12 | total 15 | total 18 |
| :---------------------------------------- | :------: | :------: | :------: |
| `Standard` (from the constructor)         |          |          |          |
| after `SetStrategy(make_unique<Timid>())` |          |          |          |
| after `SetStrategy(make_unique<Bold>())`  |          |          |          |

Give **two** things the Strategy design can do that `TimidDealer` / `StandardDealer` / `BoldDealer` subclasses can't do easily.

### Question 78 · Factory · `W09 Q9`

```cpp
unique_ptr<Unit> MakeUnit(const string& kind, const string& name) {
    static const map<string, function<unique_ptr<Unit>(const string&)>> registry = {
        {"archer", [](const string& n) {
             return make_unique<Archer>(n);
         }},
        {"knight", [](const string& n) {
             return make_unique<Knight>(n);
         }},
    };
    auto found = registry.find(kind);
    if (found == registry.end()) {
        return nullptr;
    }
    return found->second(name);
}
```

- **(a)** `MakeUnit("mage", "Zed")` returns ________. The loader pushes it into the army, and much later the game calls `unit->Act()`. What happens? What's a better choice?
- **(b)** To add a `Mage`, list every place that changes. Does the loading loop change?
- **(c)** Which SOLID principle does a factory protect?
- **(d)** Give two reasons the factory returns `unique_ptr<Unit>` instead of `Unit` or `Unit*`.

### Question 79 · Observer · `W09 Q10–11`

Use the W09 `ScoreBoard`: `Record(player, points)` adds to that player's total, then calls every listener, **in the order they subscribed**, with `(player, newTotal)`.

```cpp
ScoreBoard board;
int best = 0;
board.Subscribe([&best](const string& who, int total) {
    if (total > best) {
        best = total;
        cout << "[BEST " << who << "] ";
    }
});
board.Subscribe([](const string& who, int total) {
    cout << "[log] " << who << "=" << total << " ";
});
board.Record("Ana", 12);
board.Record("Bo", 15);
board.Record("Ana", 4);
board.Record("Bo", 1);
board.Record("Ana", 3);
```

- **(a)** Write everything printed, in order.
- **(b)** Write a `Subscribe` call that prints `[FIRST 15]` only the **first** time anyone's total reaches 15 or more. How many lines of `ScoreBoard` change?
- **(c)** The first listener captures `best` by reference. If that code were inside a function that returned while `board` lived on, what bug would the next `Record` hit?

### Question 80 · which pattern fits? · `W09 Q15`

Choose from: **Strategy**, **Factory**, **Observer**, **Facade**, **Adapter**, **RAII**.

- **(a)** A game's difficulty (easy, normal, hard) can change in the middle of a level
- **(b)** A map file lists tiles by name ("grass", "water"), and the game must build the right `Tile` subclass
- **(c)** When the score changes, the HUD, the save system, and the trophy tracker all update
- **(d)** A payment library needs eight calls to charge a card; you want `payments.Charge(amount)`
- **(e)** A library's `Sensor` has `ReadCelsius()`, but your code expects `Temperature()`
- **(f)** A file must be closed even if parsing it throws
- **(g)** Sales tax is computed by a state-specific rule chosen at checkout

### Question 81 · design review · `W09 Q16–17`

A student turns in this poker design. It works. Review it the way a senior developer would.

```cpp
class PokerGame {
public:
    string hand[5];                   // e.g. "QS"
    int chips = 100;
    Card* deck = new Card[52];
    string aiLevel = "easy";          // "easy", "medium", or "hard"

    void run() {
        while (true) {
            cout << "Your hand: ";
            for (int i = 0; i < 5; ++i) {
                cout << hand[i] << " ";
            }
            cout << "\nBet how much? ";
            int bet;
            cin >> bet;
            // ... 90 more lines: dealing, ranking hands, AI turn, payouts ...
            if (aiLevel == "easy" && aiScore() < 10) {
                // fold
            } else if (aiLevel == "medium" && aiScore() < 20) {
                // fold
            } else if (aiLevel == "hard" && aiScore() < 30) {
                // fold
            }
        }
    }
    int aiScore();
    // no destructor
};
```

- **(a)** Find **five** problems. For each, quote the code and name the principle or rule it breaks (encapsulation, SRP, Open/Closed, Rule of Three/Zero, missing abstraction, cohesion, …).
- **(b)** Sketch a better design: each class, its one job, its key data members **with types** (so ownership is clear), and the relationships between classes.
