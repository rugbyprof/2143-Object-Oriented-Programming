## Final Exam — Practice Questions · Answer Key

Answers for [F01-Practice.md](F01-Practice.md). Every predict-the-output and compiles-or-not answer was checked by compiling and running the code (clang, C++20). Model answers are one correct version; equivalent code earns the same credit.

---

## Part 1 — Classes, Access Control, Stacks & Queues

**1. C**, private. (`struct` is the one that defaults to public.)

**2. B**, adds at one end and removes at the other. A stack works at one end only, so one index is enough.

**3.**

```cpp
// (a) linked-list stack
class Stack {
private:
    Node* top;       // head of the list; nullptr when empty
};

// (b) circular-array queue
class Queue {
private:
    int* array;      // heap buffer
    int capacity;    // number of slots
    int front;       // index to dequeue from
    int rear;        // index to enqueue at
    int count;       // items stored (tells full from empty)
};
```

Watch for: a linked-list stack needs only **one** pointer. The array version needs `int top`; this one doesn't. An extra `count` (or a "one empty slot" convention) is what lets a circular queue tell full from empty. No methods or constructors were asked for.

**4.**

- **Case A: does not compile.** `size()` comes before `public:`, so it is private. `Q.size()` in `main()` is outside the class.
- **Case B: compiles, undefined behavior.** The constructor never sets `top`, so it holds garbage. The first `push` links the new node to that garbage address, and any later traversal or `pop` follows a wild pointer. Fix: `Stack() : top(nullptr) {}`.
- **Case C: line (2) fails.** `Pixel` is a `class`, so `x` is private by default. `Point` is a `struct`, so its members are public by default, and line (1) is fine.

**5. Does not compile.** The constructor `Thermostat(double)` is declared **above** `public:`, so it is private, and `Thermostat t(70.5);` in `main()` can't call it. Fix: move the constructor below `public:`. Saying "`target` is private" is true but is **not** the reason; the error is on the constructor call.

**6.**

- **(a)** A stack is LIFO (last in, first out). A queue is FIFO (first in, first out).
- **(b)** Any direct write, such as `S.top = 500;` or `S.top = -7;`. `top` no longer matches what's really in the array.
- **(c)** *Encapsulation:* the queue bundles its array, `front`, and `rear` with the methods that use them, and makes the data private so outside code can't corrupt it. *Abstraction:* callers see only `enqueue()`, `dequeue()`, and `isEmpty()`, and never learn whether it's an array or a linked list.

**7.** Encapsulation **B**, Inheritance **A**, Polymorphism **C**.

---

## Part 2 — Constructors & Initializer Lists

**8.**

```cpp
Queue(int size) : array(new int[size]), capacity(size), front(0), rear(0) {
}
```

The parameter must actually be **used** as the `new[]` size. Writing `new int[10]` with an unused parameter is the classic miss. `capacity` must match too, or bounds checks will be wrong.

**9.**

```cpp
class Flight {
private:
    string airline;
    int number;
    string origin;
    string destination;
    double hours;        // only known from line 2
    string gate;         // only known from setGate() on line 4
public:
    // Lines 2 and 3 use different constructors (5 args vs 4):
    Flight();
    Flight(string, int, string, string, double);
    Flight(string, int, string, string);

    string getAirline();
    int getNumber();
    string getOrigin();
    string getDestination();
    double getHours();
    string getGate();
    void setAirline(string);
    void setNumber(int);
    void setOrigin(string);
    void setDestination(string);
    void setHours(double);
    void setGate(string);

    void delay(int);     // takes minutes; changes state, not a plain setter
    void board();
};
```

Grading points: a default constructor even though line 1 gives no data; **both** overloads (or a comment noting lines 2 and 3 differ); `gate` found from line 4; `delay` takes a parameter; `board()` declared.

**10.**

```cpp
void Odometer::Drive(double miles) {
    total += miles;
    trip += miles;
}

void Odometer::ResetTrip() {
    trip = 0;
}
```

Both need `Odometer::`. `Drive` must **add** (`+=`) to the old values. `ResetTrip` must leave `total` alone.

**11.**

- **(a)** `O1 D C O2 C | 75 60`
- **(b)** The **copy constructor**. `c` doesn't exist yet, so `Lamp c = a;` is copy-*initialization*, not assignment.
- **(c)** The **assignment operator** (compiler-provided). `b` already exists, so no constructor runs and nothing prints. That's also why `e`, copied from `b` *after* line 5, has 60 watts, not 40.

**12. B**, `Engine& engine;`. A reference must be bound when it is created; it can't be "assigned later" in the body. (`const` members, members with no default constructor, and base classes are the other must-use-the-list cases.)

**13. Does not compile.** The reference member `out` must be initialized in the initializer list. By the time the body runs it's too late, and `out = o;` would try to *assign* streams anyway, which is not allowed.

```cpp
Logger(ostream& o) : out(o) {
}
```

**14. D.** Members initialize in **declaration** order (`low`, then `high`), not list order. `low(high - 1)` runs while `high` is still garbage. It compiles; clang warns `field 'high' is uninitialized when used here`.

**15. Line (2) fails**: *call to constructor of 'Timer' is ambiguous*. `Timer(int)` and `Timer(int, int = 0)` both match one `int` equally well. Line (1) is fine; only the two-argument version matches it. Fixes: delete `Timer(int m)`, **or** remove the default argument (`Timer(int m, int s)`), **or** merge them into `Timer(int m = 0, int s = 0)`.

**16. No, it does not compile** (*constructor cannot be redeclared*). Overloads are told apart by parameter **types**, never names. Both take one `string`, so they are the same signature declared twice.

**17.**

```cpp
class Laptop {
    string brand;
    int ramGB;
    double price;
public:
    Laptop() : brand("Generic"), ramGB(8), price(0.0) {
    }
    Laptop(string b, int r) : brand(b), ramGB(r), price(0.0) {
    }
    Laptop(string b, int r, double p) : brand(b), ramGB(r), price(p) {
    }
    Laptop(const Laptop& other) : brand(other.brand), ramGB(other.ramGB), price(other.price) {
    }
};
```

| Object | Constructor                 | brand     | ramGB | price   |
| :----- | :-------------------------- | :-------- | :---- | :------ |
| a      | `Laptop()`                  | "Generic" | 8     | 0.0     |
| b      | `Laptop(string, int)`       | "Dell"    | 16    | 0.0     |
| c      | `Laptop(string, int, double)` | "Apple" | 24    | 1599.99 |
| d      | `Laptop(const Laptop&)`     | "Apple"   | 24    | 1599.99 |

---

## Part 3 — Friends, Streams & Operator Overloading

**18.** Inside the body, `width` and `height` mean the **parameters**, which hide the members. So `width = width;` assigns the parameter to itself, and the members are never set; `area()` returns garbage. It's legal C++, so the compiler doesn't stop it.

```cpp
Rect(int width, int height) : width(width), height(height) {
}
```

In the initializer list, `width(width)` is unambiguous: the outer name is the member, the inner one the parameter. Renaming the parameters (`w`, `h`) and assigning in the body also works.

**19.**

```cpp
// (a) inside the class
friend ostream& operator<<(ostream& os, const Coordinate& c);

// (b) below the class
ostream& operator<<(ostream& os, const Coordinate& c) {
    return os << c.label << ": (" << c.lat << ", " << c.lon << ")";
}
```

`Meet at`, `at noon.`, and `endl` come from the caller, not from the operator. The function must take `ostream&` **first**, take the object as `const Coordinate&`, and return the stream.

**20. B**, `c << cout;`. A member operator's left operand is always `*this`, so `cout << c` would need a member of `ostream`, which you can't add.

**21.** `cout << a << b` parses as `(cout << a) << b`. If the first call returns `void`, the second `<<` has `void` on its left, so it doesn't compile. Returning the stream (`ostream&`) is what lets the calls chain.

**22. Does not compile** (*invalid operands … 'const Fraction' and 'const Fraction'*). `a` is a `const Fraction&`, and only `const` member functions can be called on it. Fix: `bool operator==(const Fraction& rhs) const`.

**23.** Any pair where the bigger numerator belongs to the smaller value. For example `2/3 < 3/8` returns **true** (2 < 3), but 0.667 > 0.375. Fix by cross-multiplying:

```cpp
bool operator<(const Fraction& rhs) const {
    return num * rhs.den < rhs.num * den;
}
```

**24. Line (2) fails** (*invalid operands … 'int' and 'Fraction'*). `a * 3` works because `a` is a `Fraction`: its member `operator*` is found, and `3` converts to `Fraction(3)` for the parameter. In `3 * a` the left operand is an `int`, which has no member `operator*` for a `Fraction`. Fix: make `operator*` a **non-member** (usually a `friend`) taking `(const Fraction&, const Fraction&)`, so both sides can convert.

**25.** (a) `*this` · (b) one · two · (c) `Fraction&` (a reference to `*this`) · (d) `const`

---

## Part 4 — Inheritance

**26.** `go S Sp T S Sp | ~Sp ~S done ~T ~Sp ~S`

`t` is built base-first (`S Sp T`). The inner `s` (`S Sp`) dies at the inner `}`, after the `|`, in reverse (`~Sp ~S`). `t` lives until the end of `main`, so its destructors come **after** `done`.

**27.**

- **(a)** **(B) and (E)**.
- **(b)** `mileage` **is** inherited: every `Truck` contains it. It is `private`, so only `Vehicle`'s own code may touch it. "Not inherited" is the classic wrong reason.
- **(c)** **(D)** now fails too. No keyword on a `class` means **private** inheritance, so `getMileage()` becomes private in `Truck` and `main()` can't call it. (A) and (C) are inside `Truck` and still compile.
- **(d)** **protected**. Protected inheritance caps everything public at protected.

**28.**

| Pair                                      | Answer |
| :---------------------------------------- | :----- |
| `Shape::area()` / `Shape::area(int)`       | OVERLOADED: same name, different parameters, same class |
| `Shape::draw()` / `Circle::draw()`         | OVERRIDDEN: same signature, redefined in the derived class. (Without `virtual` it is technically *hiding*; either term is accepted.) |
| `Shape::area()` / `Circle::resize(double)` | NEITHER: different names |

Calling the base version: `Shape::draw();`. Writing plain `draw();` would call `Circle::draw()` again, forever.

**29. Does not compile.** `Savings(double)` never chains to an `Account` constructor, so the compiler tries `Account()`, which doesn't exist. Fix:

```cpp
Savings(string o, double r) : Account(o), rate(r) {
}
```

Assigning `owner = o;` in the body does not help; the base has to be built **before** the body runs.

**30.**

```cpp
class ElectricCar : public Vehicle {
    int rangeMiles;
public:
    ElectricCar(string m, int r) : Vehicle(m, 4), rangeMiles(r) {
    }
    void describe() const override {
        Vehicle::describe();
        cout << "Range: " << rangeMiles << " miles" << endl;
    }
};
```

Rubric (1 point each): `: public Vehicle` · `int rangeMiles` · `Vehicle(m, 4)` in the list · `rangeMiles` set · `describe() const` with a matching signature (missing `const` hides instead of overriding) · calls `Vehicle::describe()` then prints the range.

**31. C**, `Room : House`. A room is not a kind of house; a house **has** rooms (composition).

**32. C**, `Vehicle::describe();`

---

## Part 5 — Polymorphism

**33.**

- **(a)** (a) `T-start` · (b) `A-start` · (c) `A-start` · (d) `T-stop` · (e) `T-stop`. `start()` isn't virtual, so through a base pointer or reference it is bound at compile time to `Appliance`. `stop()` is virtual, so both run the real object's version.
- **(b)** (b) and (c) change to `T-start`. (a) never changes: it is called directly on a `Toaster` object, so there's nothing to look up.
- **(c)** **Compile error**: `Appliance` has no member `pop`. The pointer's type decides what you may call.

**34.** (i) **C**. Only a virtual function called through a base pointer or reference is chosen at run time. (ii) **B**, compile-time (static) polymorphism.

**35.**

| Line | Verdict | Reason |
| :--: | :------ | :----- |
| (1)  | ERROR   | Parameter is `int`; the base takes `double`. Different signature, so nothing to override. |
| (2)  | ERROR   | Missing `const`. The base is `summary() const`. |
| (3)  | ERROR   | `audit()` isn't virtual in `Account`; only virtual functions can be overridden. |
| (4)  | ERROR   | `Deposit` ≠ `deposit`. C++ is case-sensitive, so there's no such virtual in the base. |
| (5)  | OK      | Exact match. |
| (6)  | OK      | Exact match. `virtual` is inherited, and `override` is optional (but recommended). |

**36. B.** Without `const`, `Savings::summary()` is a **new** function that hides the base one; it never fills the `summary` slot in the vtable. No error, wrong output: exactly the bug `override` catches.

**37.**

- **(a)** (a) `Manager Kim` · (b) `Lee` · (c) `Intern Lee` · (d) `Kim` · (e) `Manager Kim`
- **(b)** **Object slicing.** Passing by value, or storing in a `vector<Employee>`, copies just the `Employee` part. The new object really *is* a plain `Employee`, so `virtual` has nothing to find.
- **(c)** Add `&`: `void showVal(Employee& e)`.

**38.**

- **(a)** `~Sensor | ~Camera ~Sensor`. Deleting through a `Sensor*` with a non-virtual destructor runs only `~Sensor`. The local `c` is a `Camera` (not reached through a base pointer), so its destructors are correct even now.
- **(b)** The 4096-char `frame` array of the heap `Camera`.
- **(c)** `virtual`, in front of `~Sensor()` (the **base** destructor).
- **(d)** `~Camera ~Sensor | ~Camera ~Sensor`
- **(e)** "If a class has **any virtual functions**, give it a **virtual destructor**."

**39.**

| Object            | `p->greet()`                            | `p->trick()`      |
| :---------------- | :-------------------------------------- | :---------------- |
| `Dog("Rex")`      | Rex wags                                | Rex rolls over    |
| `Cat("Tom")`      | Tom looks at you                        | Tom ignores you   |
| `Parrot("Polly")` | Polly looks at you / Polly says hello   | Polly sits        |
| `Pet("Blob")`     | Blob looks at you                       | Blob sits         |

`Cat`'s greet and `Parrot`'s trick fall back to the inherited `Pet` versions. `Parrot::greet()` calls `Pet::greet()` first, so it prints two lines.

**40.**

| Code                                    | Y / N | Why |
| :-------------------------------------- | :---: | :-- |
| `Plan p("trial");`                      | N     | `Plan` is abstract |
| `Plan* p = new Basic();`                | Y     | a pointer to abstract is fine; the object is a concrete `Basic` |
| `Family f(4);`                          | N     | `Family` is still abstract |
| `Basic b;` then `Plan& r = b;`          | Y     | |
| `vector<Plan*> plans;`                  | Y     | |
| `Basic b;` then `cout << b.getLabel();` | Y     | prints `basic` |

`Family::monthlyFee()` is missing `const`, so it doesn't override the pure virtual `monthlyFee() const`, and `Family` stays abstract. Fix: `double monthlyFee() const override`. Writing `override` would have flagged the exact line.

**41.**

```cpp
// (a)
class Trapezoid : public Shape {
    double top;
    double bottom;
    double height;
public:
    Trapezoid(double t, double b, double h) : Shape("trapezoid"), top(t), bottom(b), height(h) {
    }
    double area() const override {
        return (top + bottom) / 2 * height;
    }
};

// (b)
double averageArea(const vector<Shape*>& shapes) {
    if (shapes.empty()) {
        return 0;
    }
    double sum = 0;
    for (Shape* s : shapes) {
        sum += s->area();
    }
    return sum / shapes.size();
}
```

Check: `Trapezoid(2, 4, 3)` and `Trapezoid(1, 1, 1)` have areas 9 and 1, so the average is 5. Watch for: a missing `const` on `area()` (that leaves `Trapezoid` abstract); dividing by zero on an empty vector; naming any concrete class or casting in (b).

**42.**

| vtable   | `greet`   | `trick`   |
| :------- | :-------- | :-------- |
| `Pet`    | `Pet::`   | `Pet::`   |
| `Dog`    | `Dog::`   | `Dog::`   |
| `Cat`    | `Pet::`   | `Cat::`   |
| `Parrot` | `Parrot::`| `Pet::`   |

(a) **F**: there is one vtable per class, shared; each object holds only a vptr. (b) **T**: the hidden vptr is added (typically 8 bytes). (c) **F**: non-virtual calls are resolved at compile time. (d) **F**: the object's constructor sets the vptr.

**43.**

- **(a)** *Virtual:* write one new `Hamster` class (plus one line in a factory, if you use one). The loop doesn't change. *if/else:* add a branch in **every** function that tests the type. Forget one and there's no compiler error; the hamster silently does the wrong thing.
- **(b)** **Compile error**: `Pet` has no member `fetch`. The pointer's type decides **what you're allowed to call**; the object's type decides **which version runs** (if it's virtual).

---

## Part 6 — Templates

**44.** (a) parameter · argument · (b) deduction · (c) instantiation · compile · (d) `typename`

**45.**

| Call                                            | T        | Prints |
| :---------------------------------------------- | :------- | :----- |
| (a) `Smaller(8, 3)`                             | `int`    | 3      |
| (b) `Smaller(1.5, 2.5)`                         | `double` | 1.5    |
| (c) `Smaller(7, 2.5)`                           | —        | ERROR  |
| (d) `Smaller<int>(7, 2.5)`                      | `int`    | 2      |
| (e) `Smaller('b', 'B')`                         | `char`   | B      |
| (f) `Smaller(string("zebra"), string("Apple"))` | `string` | Apple  |

(c): the first argument says `T` is `int`, the second says `double`. Deduction needs **one** consistent `T` and won't convert to make them agree. Fixes: `Smaller(7.0, 2.5)` or `Smaller(static_cast<double>(7), 2.5)`.

(d) is the new trap: you **forced** `T = int`, so 2.5 is converted to `int` (truncated to 2), and the smaller of 7 and 2 is 2. clang warns about the conversion.

(e) and (f): characters compare by character code, and every uppercase letter comes before every lowercase one (`'B'` is 66, `'b'` is 98). Strings compare one character at a time the same way, so `"Apple" < "zebra"`.

**46.**

- **(a)** Copy construction (`T low = values[0]`), `<`, copy assignment (`low = value`), `-` (`high - low`), and copying again to return by value.
- **(b)** `vector<int>{3, 9, 4}` → **6** · `vector<double>{2.5, 1.0, 4.0}` → **3** · `vector<string>{"b", "a"}` → **ERROR**: `string` has `<` but no `-`. The error points **inside** `Spread`, at `return high - low;`, with a note pointing back to the call.

**47.**

```cpp
bool operator<(const Card& left, const Card& right) {
    return left.Rank() < right.Rank();
}
```

A non-member works because `Rank()` is public. The template sets the rules ("`T` must support `<`"), and `Card` was made to fit them; the template didn't change.

**48.**

```cpp
template <typename T>
Pair<T>::Pair(const T& first, const T& second)
    : first_(first), second_(second) {
}

template <typename T>
const T& Pair<T>::First() const {
    return first_;
}

template <typename T>
void Pair<T>::Swap() {
    T temp = first_;
    first_ = second_;
    second_ = temp;
}
```

The two must-haves: repeat `template <typename T>` above **each** definition, and name the class as `Pair<T>::`, not `Pair::`.

**49.**

| #   | Y / N | Why not |
| :-: | :---: | :------ |
| 1   | Y     | |
| 2   | Y     | Same template arguments make the **same** type, so assignment works |
| 3   | N     | `Shelf<int, 3>` and `Shelf<int, 5>` are different types (*no viable overloaded '='*) |
| 4   | N     | `n` isn't a compile-time constant |
| 5   | Y     | `constexpr` makes it a compile-time constant |
| 6   | Y     | `Tally<int>`, using the default |
| 7   | Y     | nothing that needs `* 2` has been used yet |
| 8   | N     | no `string * int` |

Lines 7–8: a class template's member functions are generated only when called. A type can use part of a template's interface; the error waits until you call a method the type can't support.

True/false: (a) **F**, different template arguments make different, unrelated types. (b) **T**, class template argument deduction (CTAD). (c) **F**, template definitions go in the **header**; a `.cpp` gives linker errors (see Question 57, Case A).

**50.** (a) `8` · (b) `16` · (c) `3` · (d) `16` · (e) `15` · (f) `1`. Then `s.Pop()` removes the 4, and **(g)** throws `underflow_error` because the stack is empty.

**51.**

```cpp
int Count(const T& item) const {
    int count = 0;
    for (const T& current : items_) {
        if (current == item) {
            ++count;
        }
    }
    return count;
}
```

- **(b)** `T` must support `==`. Yes, `Stack<Card>` still compiles and works without it; only a **call** to `Count` would fail.
- **(c)** Public inheritance exposes all of `vector`: `s[0]` or `s.at(i)` reads the bottom, `s.insert(s.begin(), x)` pushes onto the bottom, `s.erase(...)` removes from the middle, and you can sort it. "A stack *is a* vector" is false. Composition exposes only the operations you choose.

**52.**

| Expression                            | Result          |
| :------------------------------------ | :-------------- |
| `Filter(scores, IsOdd)`               | 55 91 37 99     |
| `Filter(scores, Below(65))`           | 55 37 64        |
| `Filter(scores, [](int v) { return v >= 90; })` | 91 99 |

```cpp
class Outside {
public:
    Outside(int low, int high) : low_(low), high_(high) {
    }
    bool operator()(int value) const {
        return value < low_ || value > high_;
    }
private:
    int low_;
    int high_;
};
```

`Filter(scores, Outside(50, 90))` → **91 37 99**. `Filter` calls the predicate with one argument, so a plain function has nowhere to keep 50 and 90 (you'd need one function per range, or globals). A function object **carries its own state** in data members. A capturing lambda `[low, high](int v) { ... }` is the compiler writing that class for you.

**53.**

| List                                       | Contents               |
| :----------------------------------------- | :--------------------- |
| `SortedList<int>` ← 3, 1, 3, 2             | 1 2 3 3                |
| `SortedList<int, greater<int>>` ← 2, 7, 2, 9 | 9 7 2 2              |
| `SortedList<string, ByLength>` ← goblin, imp, troll, elf | elf imp troll goblin |

The tie trap: `Insert` only moves past items that are **strictly** shorter, so a new item goes **before** existing items of the same length. `elf` lands in front of `imp`. And no, `SortedList<int>` and `SortedList<int, greater<int>>` are **different types**, because the comparator is a template argument.

**54.**

| Call                                       | Prints                    |
| :----------------------------------------- | :------------------------ |
| `Show("hp", 42);`                          | `hp = 42`                 |
| `Show("ratio", 0.5);`                      | `ratio = 0.5`             |
| `Show("ready", false);`                    | `ready = no`              |
| `Show("class", string("Rogue"));`          | `class = "Rogue"`         |
| `Show("bag", vector<string>{"rope", "torch"});` | `bag = ["rope", "torch"]` |
| `Show("map", vector<vector<bool>>{{true}, {false, true}});` | `map = [[yes], [no, yes]]` |
| `Show("title", "Boss");`                   | `title = Boss` (no quotes) |

Last row: `"Boss"` is a `const char[5]`, not a `string`, so `T` is `char[5]`. A specialization must match **exactly** (no conversions), so the **primary** `Formatter` runs and prints with `<<`, without quotes. The `map` row works because the vector partial specialization calls itself again for the inner vectors, which call `Formatter<bool>`.

**55.** (a) `1` · (b) `0` · (c) `1` · (d) `5` · (e) `2` · (f) `2`

- (d) is `five`, `nine`, `t`, `copy`, and `other`. The temporary `Token(5)` from (c) is already gone. `Counted`'s copy constructor is what makes `copy` count.
- `Counted<Token>` and `Counted<Badge>` are **two different classes** generated from one template, so each has its own `static alive_`. (A plain base class would share one counter.)
- `five < gold` does **not** compile: `Comparable<Token>` only defines `operator<(const Token&, const Token&)`. That's good, because comparing a token to a badge is meaningless.

**56.**

| Type    | Y / N | Why |
| :------ | :---: | :-- |
| `Hero`  | Y     | |
| `Rock`  | N     | no `Label()` or `Points()` |
| `double`| N     | no member functions at all |
| `Ghost` | Y     | `string` supports `< > == …`, so it is `totally_ordered`. (A concept checks syntax, not meaning.) |
| `Bot`   | N     | `int` is not `convertible_to<string>` |
| `Drone` | N     | `Points()` isn't `const`, and the concept calls it on a `const T&` |
| `Robot` | Y     | `const char*` converts to `string`; `double` is totally ordered |

```cpp
template <typename T>
concept Addable = requires(const T& a, const T& b) {
    a + b;
};

template <Addable T>
T Sum(const vector<T>& values)

// also correct:
template <typename T>
    requires Addable<T>
T Sum(const vector<T>& values)
```

**57.**

- **Case A: link error** (*undefined symbols … `Pair<int>::Pair(int const&, int const&)`*). `main.cpp` sees only declarations and expects `Pair<int>`'s code to exist somewhere. `Pair.cpp` never uses `Pair<int>`, so it never generates it. Fix: put the definitions in `Pair.h`.
- **Case B: two mistakes.** (1) `template <typename T>` is missing above the definition (*unknown type name 'T'*). (2) `Pair::` must be `Pair<T>::`.
- **Case C:** a non-type template argument must be known at **compile** time; `slots` is read at run time. Redesign: take the capacity as a **constructor** argument, store it in a member, and use a `vector<T>` instead of `array<T, N>`.
- **Case D:** CTAD deduces only from **constructor** arguments. `Stack s;` passes none, and the compiler won't look ahead to `Push(2.5)`. Write `Stack<double> s;`.

**58.** (a) TEMPLATE · (b) VIRTUAL (the type isn't known until run time) · (c) TEMPLATE · (d) VIRTUAL · (e) BOTH (a template factory building a polymorphic hierarchy)

The rule: same behavior, different type → **template**. Different behavior chosen at run time → **virtual**.

---

## Part 7 — Object Lifetime & Ownership

**59.**

- **(a)** `+X +H +Y copy:X' inspect -X' borrow +Z -Z -Y +L -H end -X`
- **(b)** **L**. It was made with `new`, and nothing ever deletes it: a leak. Destroying a raw pointer destroys only the pointer variable (an address). A raw pointer doesn't **own** what it points to.
- **(c)** `Inspect` takes its parameter **by value**, so a copy (`X'`) is made and dies when `Inspect` returns. `Borrow` takes a `const&`, so nothing is copied. Also notice that `Z` dies before `Y`: locals die in reverse order of creation.

**60.** ctor · copy ctor · copy ctor · copy assign · copy ctor (by-value parameter) · none · none (just a reference) · move ctor

`Playlist c = b;` has an `=`, but `c` is being **created**, so a constructor runs. Assignment only happens to an object that already exists.

**61.**

- **Version 1:** it never `delete[]`s the old `scores_`, so **the old array leaks**.
- **Version 2:** it breaks on **self-assignment**. When `this == &other`, `delete[] scores_` frees the very array it's about to copy from, and then it reads freed memory.
- **Version 3:** `a = b = c;` fails. `b = c` returns `void`, and `a = void` makes no sense. Return `Gradebook&` and `*this`.
- **No `operator=` at all:** the compiler's version copies the **pointer**. `a`'s original array leaks, `a` and `b` share one array, and at the end both destructors `delete[]` it: a **double free**. (The Rule of Three: destructor, copy constructor, copy assignment.)

**62.**

```cpp
// (a)
Gradebook& operator=(const Gradebook& other) {
    if (this == &other) {
        return *this;
    }
    double* fresh = new double[other.count_];
    for (int i = 0; i < other.count_; ++i) {
        fresh[i] = other.scores_[i];
    }
    delete[] scores_;
    scores_ = fresh;
    count_ = other.count_;
    return *this;
}

// (b)
Gradebook(Gradebook&& other) noexcept
    : scores_(other.scores_), count_(other.count_) {
    other.scores_ = nullptr;
    other.count_ = 0;
}
```

- **(a)** Grading: self-check, free the old array, deep copy, update the members, return `*this`. Allocating **before** deleting (as shown) is a bonus: if `new` throws, the object is unchanged.
- **(b)** `other` must be emptied. If you skip it, both objects point at one array; when the temporary dies it `delete[]`s that array, leaving the new object dangling, and later there's a double free. (`delete[] nullptr` is safe, which is why we null it.)
- **(c)** Copying a pointer and an `int` can't fail. A deep copy calls `new`, which can throw `bad_alloc`.

**63.**

```cpp
class Gradebook {
public:
    explicit Gradebook(int count) : scores_(count, 0.0) {
    }
    void Set(int i, double score) {
        scores_[i] = score;
    }
    double Get(int i) const {
        return scores_[i];
    }
    int Count() const {
        return static_cast<int>(scores_.size());
    }
private:
    vector<double> scores_;
};
```

- **(b)** `vector<double>` does. Its own destructor, copy, and move are correct, and the compiler-generated versions for `Gradebook` just call them.
- **(c)** Declaring any destructor stops the compiler from generating the **move** operations, so every move quietly becomes a (slower) copy. Delete the useless destructor.

**64.**

| #   | Output                 | Why |
| :-: | :--------------------- | :-- |
| 1   | `+P`                   | |
| 2   | `move:P*`              | `std::move` lets `q` steal; `p` is renamed `~` |
| 3   | `copy:P*'`             | `q` is an lvalue, so it's copied |
| 4   | `+B`                   | copy elision: `B` is built directly in `s` |
| 5   | `copy:P*''`            | `r` is an lvalue, so it's copied |
| 6   | `+E`                   | constructed directly inside the vector |
| 7   | `+N move:N* -~`        | build a temporary, move it in, then the emptied temporary dies |
| 8   | `move:B*`              | |

- `p`'s name is `~`. Yes, it is still a valid object: it can be destroyed or given a new value. Just don't rely on its contents.
- Line 4 is **copy elision**: since C++17, returning a temporary builds it straight into the destination.
- `push_back` needs an already-built object, so it constructs a temporary and moves it. `emplace_back` passes the constructor **arguments** through and builds the element in place.

**65.** (a) **T** · (b) **F**: "valid but unspecified" · (c) **T** · (d) **T**: Rule of Zero · (e) **F**: `unique_ptr` is move-only

**66.**

| Code                                       | Y / N | Why |
| :----------------------------------------- | :---: | :-- |
| `Socket s("10.0.0.1");`                    | Y     | |
| `Socket t(s);`                             | N     | call to deleted copy constructor |
| `Send(Socket&)` then `Send(s);`            | Y     | borrowing copies nothing |
| `Send(Socket)` then `Send(s);`             | N     | pass-by-value needs the deleted copy constructor |
| `pool.push_back(s);`                       | N     | `push_back` copies. (Even `push_back(std::move(s))` fails: deleting the copy operations also stops the compiler from generating moves. Add `Socket(Socket&&) noexcept` to allow it.) |

Classify: (a) Zero · (b) Zero · (c) Three/Five (or better, use `vector<unsigned char>` and get Zero) · (d) copying deleted (a `unique_ptr` member already makes it move-only) · (e) Zero

**67.**

- **(a)** `+g1 ok1 -g1 +g2 -g2 caught:bad`
- **(b)** Yes. Leaving a scope through an exception still destroys its locals ("stack unwinding"). The 50-int `data` array from the **second** call leaked, because `delete[] data` was skipped. `Risky(3)` never runs: control jumps straight to the `catch`.
- **(c)** `vector<int> data(50);` (or `auto data = make_unique<int[]>(50);`), and remove the `delete[]` line.

**68.** (a) `1` · (b) `3` · (c) `2` · (d) `2` (a `weak_ptr` doesn't count) · (e) `3` · (f) `0` (`s3` still owns it) · (g) prints `-S` (the last owner let go) · (h) `1` · (i) `1` · (j) **No**: `unique_ptr` can't be copied.

**69.**

- **(a)** **2 and 2**. Each is held by its local variable **and** by the other object.
- **(b)** Only `end`. At the `}` each count drops to 1, never 0, because each keeps the other alive. Neither destructor runs: a leak, even with smart pointers.
- **(c)** `Pet::owner_` becomes `weak_ptr<Owner>`. The owner owns the pet; the pet only refers back. It then prints `~Owner ~Pet end`.

**70.** Play **F** · Enqueue **C** · Load **A** · Share **E** · Preview **B** · Current **D**

Member types: (a) value (`vector<Card>`) · (b) reference · (c) `vector<unique_ptr<Unit>>` · (d) `shared_ptr` · (e) `weak_ptr` (a raw pointer or reference is also fine if the parent always outlives the child) · (f) `unique_ptr`

`Card` is small, has no subclasses, and is cheap to copy, so a value is simplest: no heap, no ownership questions, Rule of Zero. `Unit` is **polymorphic**, so a `vector<Unit>` would slice every `Archer` down to a plain `Unit`. The objects must live behind a base pointer, and `unique_ptr` makes that owned and freed automatically.

**71.**

- **Case A:** returns a reference to a local. `scores` is destroyed when the function returns, so the reference dangles. Fix: return `vector<int>` **by value**; copy elision or a move makes it cheap.
- **Case B:** `push_back` may **reallocate**: the vector moves its elements to a bigger array and frees the old one, so `p` points into freed memory. Fix: keep an index, or take the address again after inserting.
- **Case C:** two `shared_ptr`s each built from the raw pointer have **separate** counts, so both delete the same `Widget`: a double free. Habit: never hand a raw `new` to a smart pointer yourself. Use `auto a = make_shared<Widget>();` and copy `a`.
- **Case D:** **use after move.** In practice it probably prints `0`, but the standard only promises "valid but unspecified." After `std::move(x)`, don't read `x` until you give it a new value.

---

## Part 8 — Designing with Objects

**72.** (a) composition · (b) association · (c) aggregation · (d) dependency · (e) composition · (f) inheritance · (g) composition (through `unique_ptr`) · (h) aggregation (shared)

The question: **"If the whole is destroyed, are the parts destroyed too?"** If a team folds, its players go on to other teams, so it is **aggregation**.

**73.** Prints `18 36`. `Resize` reasonably assumed that setting the width doesn't change the height. A `Square` has to break that assumption to stay square, so a `Square` can't stand in for a `Rectangle`. That violates the **Liskov Substitution Principle**. Nothing crashed, which makes the bug easy to miss. The fault is the **hierarchy**, not `Resize`: "is-a" in code means *behaves like*. Fix: don't derive one from the other; derive both from an abstract `Shape` with `Area()`, or make them immutable.

**74.**

| Hierarchy                    | Verdict    | Better |
| :--------------------------- | :--------- | :----- |
| `Smartphone : Battery`       | USE HAS-A  | `Battery battery_;` |
| `Queue : vector<int>`        | USE HAS-A  | `vector<int> items_;` (otherwise it exposes `insert`, `[]`, …) |
| `Archer : Unit`              | IS-A OK    | |
| `Playlist : Song`            | USE HAS-A  | `vector<Song> songs_;` (sharing a field is code reuse, not is-a) |
| `TuiView : GameView`         | IS-A OK    | exactly what P01's `unique_ptr<GameView>` relies on |
| `Student : Person`           | USE HAS-A  | An object can't change its class at run time. Give `Person` a `unique_ptr<Role> role_;` |

Rule of thumb: prefer **composition** over **inheritance**.

**75.**

- **(a)** `Store`, `Register`, `Sale`, `Customer`, `Item`: five classes, just to print a receipt.
- **(b)** `store.getRegister(2).getCurrentSale().getCustomer().getName()` (or the `getItems()` chain). The printer talks to strangers it reached by going *through* other objects.
- **(c)** A **business-rules** job. An emailed receipt would have to copy the total and discount logic, and the two copies drift apart; the rule can't be tested without printing.
- **(d)** Something like `double Sale::Total() const` (which applies the discount) and `string Sale::CustomerName() const`. The printer should take a `const Sale&` and just print what it is told.

**76.**

- **(a)** **7, 11, 3, 7** (3×2+1, 5×2+1, 1×2+1, then it wraps around to 3).
- **(b)**

  ```cpp
  FixedDice dice({5});
  Combat combat(dice);
  if (combat.Damage(1) == 11) {
      cout << "PASS roll 5\n";
  } else {
      cout << "FAIL roll 5\n";
  }
  ```

  With `rand()` inside `Damage`, you can't choose the roll, so the test passes only 1 time in 6. Injecting a `Dice&` lets the test decide the roll.
- **(c)** **Association** (a non-owning reference). The dice must outlive the `Combat`, or `dice_` dangles.

**77.**

| Strategy   | 12  | 15    | 18    |
| :--------- | :-- | :---- | :---- |
| `Standard` | hit | hit   | stand |
| `Timid`    | hit | stand | stand |
| `Bold`     | hit | hit   | hit   |

Strategy can (1) **change behavior while running**: the same `Dealer` switches strategies mid-game, but an object can't change its own class. It can also (2) **combine independent variations**: 3 hit styles × 3 betting styles is 3 + 3 small classes, against 9 dealer subclasses. Also accepted: strategies can be reused by other classes, and each is small enough to test alone.

**78.**

- **(a)** `nullptr`. The later `unit->Act()` dereferences null and crashes, far from the real mistake (a bad save file). Better: `throw invalid_argument("unknown kind: " + kind);` so it fails loudly at the cause, or check the result and skip the line with a warning.
- **(b)** Write the `Mage` class and add **one** registry entry. The loading loop, the army, and the battle code don't change.
- **(c)** **Open/Closed**: new kinds are added without editing the code that uses units. (Dependency Inversion is also accepted: the rest of the program depends only on `Unit`.)
- **(d)** From W06: a `Unit` returned by value would **slice** (and an abstract class can't be returned by value at all), so polymorphism needs a pointer. From W08: `unique_ptr` makes **ownership** obvious and frees the object automatically; a raw `Unit*` leaves "who deletes it?" unanswered.

**79.**

- **(a)** `[BEST Ana] [log] Ana=12 [BEST Bo] [log] Bo=15 [BEST Ana] [log] Ana=16 [log] Bo=16 [BEST Ana] [log] Ana=19`

  Listeners run in subscription order, so `[BEST …]` comes before `[log]`. They see the running total, not the points just added. Bo reaching 16 is **not** a new best, because 16 is not greater than 16.
- **(b)**

  ```cpp
  board.Subscribe([announced = false](const string& who, int total) mutable {
      if (!announced && total >= 15) {
          announced = true;
          cout << "[FIRST 15] ";
      }
  });
  ```

  **0** lines of `ScoreBoard` change; that's the point of Observer. In the run above it fires once, on Bo's 15. (A `bool` declared next to `best` and captured by reference is also accepted.)
- **(c)** A **dangling reference**: the lambda still refers to `best` after its stack frame is gone, so the next `Record` reads and writes dead memory (undefined behavior). Fix: capture by value with `mutable`, or keep the state in something that lives as long as the board.

**80.** (a) Strategy · (b) Factory · (c) Observer · (d) Facade · (e) Adapter · (f) RAII · (g) Strategy

**81.**

**(a)** Any five of these:

| Problem                                                     | Breaks |
| :---------------------------------------------------------- | :----- |
| Everything is `public` (`chips` can be set to anything)     | Encapsulation / class invariants (W01) |
| `cout` / `cin` inside the game class                        | SRP, and P01's "no I/O in the game" rule |
| `aiLevel` string plus an `if` / `else if` chain             | Open/Closed. Use an `AiStrategy` (Strategy). |
| `Card* deck = new Card[52]` with no destructor              | Leak, and copies are shallow: Rule of Three / Zero (W08). Use a `Deck deck_;` |
| `string hand[5]`, cards stored as strings                   | Missing abstraction: a `Hand` made of `Card`s |
| `run()` is 90+ lines of input, rules, and output            | Low cohesion, a "god method". Also untestable: no injection seam. |

**(b)** Model sketch (accept any design with clear jobs and clear ownership):

```text
Card          value type: rank, suit; ToString()                    (Rule of Zero)
Hand          ◆ vector<Card> cards_; Add(), Clear(), Rank()          (hand ranking lives here)
Deck          ◆ vector<Card> cards_; Shuffle(), Deal(); stacked ctor for tests
AiStrategy    abstract: virtual bool ShouldFold(const Hand&) const = 0
                 ──▷ EasyAi, MediumAi, HardAi
PokerGame     ◆ Deck deck_; ◆ Hand player_, ai_; int chips_ (private, validated)
              ◆ unique_ptr<AiStrategy> ai_style_;
              actions Bet() / Draw() / Showdown(); const queries; NO cout/cin
GameView      abstract: virtual void run() = 0  ──▷ ConsoleView, TuiView
ConsoleView   ── PokerGame& game_  (association: borrows, doesn't own)
main()        ◆ PokerGame game; ◆ unique_ptr<GameView> view (chosen from argv); view->run()
```

Look for: no public data, no I/O in the game, a strategy (or at least a virtual) instead of the string chain, value or `unique_ptr` members instead of raw `new`, and one `Hand` class reused for both player and AI.
