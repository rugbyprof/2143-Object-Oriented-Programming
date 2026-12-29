# 2143 Object-Oriented Programming: Spring 2027 Schedule

- **Semester:** Tuesday, January 19 – Friday, May 7, 2027
- **Spring Break:** March 15 – 19 (no class Tue 3/16 or Thu 3/18)
- **Meets:** Tuesday & Thursday, 12:30 p.m. – 1:50 p.m., BO 103
- **Exams:** Thu Feb 11 (week 4), Thu Mar 25 (week 9), Thu Apr 29 (week 14)
- **Final Exam:** Thursday, May 13, 10:30 a.m. – 12:30 p.m. (comprehensive, C++ only)

>[!IMPORTANT]
> **Due-date rule:** everything is due on a **class day**, uploaded to your course repo by **11:59 p.m.** A week's worksheet is due the **following Tuesday**.
>
> **Programs (P01, P02, PY01, and P03):** bring a **printed copy of your program's README** to class on the due date. It must contain a detailed discussion of your solution and instructions for building and running it. Upload the code and README to your repo by 11:59 p.m. that day.
>
> **Quizzes** (when given) take the **last 10–15 minutes of class on Thursdays**, in weeks without an exam.
>
> This schedule is tentative. Class questions may change the pace; exam dates are firm once confirmed in class, and each exam has a study guide.

---

## Units

| Weeks   | Unit                                                     | Assessment              |
| ------- | -------------------------------------------------------- | ----------------------- |
| 1 – 3   | Classes and natural interfaces                           | Exam 1 (Thu Feb 11)     |
| 5 – 8   | Lifetime, ownership, resources, relationships            | Exam 2 (Thu Mar 25)     |
| 10 – 13 | Inheritance, polymorphism, templates and the STL, design | Exam 3 (Thu Apr 29)     |
| 13 – 15 | Object-oriented programming in Python                    | PY01 (Tue May 4)        |
| 1 – 13  | Everything in C++                                        | Final Exam (Thu May 13) |

---

## Week by week

| Wk  | Date        | Topic                                                                                                                                        | In class                                               | Due (11:59 p.m.)                                                        |
| --- | ----------- | -------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------ | ----------------------------------------------------------------------- |
| 1   | Tue Jan 19  | Course intro · tools: compiler, CMake, VS Code, Git/GitHub · C++ refresher                                                                   | Build and run a starter project; clone the course repo |                                                                         |
|     | Thu Jan 21  | From `struct` to `class`: encapsulation, `public` / `private`, member functions, header and implementation files                             | Array-based `Stack` class                              |                                                                         |
| 2   | Tue Jan 26  | Constructors: default, parameterized, overloaded · member initializer lists · delegating constructors · `this`                               | `Point`, `Time` classes                                | **W01**                                                                 |
|     | Thu Jan 28  | `const` correctness · `static` members · class invariants · `enum class`                                                                     |                                                        | **Q01** in class (W01: classes and access control)                      |
| 3   | Tue Feb 2   | Function and operator overloading: arithmetic and comparison operators, member vs. non-member, `friend`                                      |                                                        | **W02**                                                                 |
|     | Thu Feb 4   | Stream operators `<<` / `>>` and file streams · indexing `[]` · conversion constructors and operators · `explicit` · `<=>` where appropriate |                                                        | **Q02** in class (W02: constructors, `const`, `static`)                 |
| 4   | Tue Feb 9   | Value-type workshop: a `Fraction` class end to end · Exam 1 review ([study guide](./Assignments/T01/))                                |                                                        | **W03**                                                                 |
|     | Thu Feb 11  | **Exam 1 (weeks 1 – 3)**                                                                                                                     |                                                        |                                                                         |
| 5   | Tue Feb 16  | Memory and lifetime: stack vs. heap, `new` / `delete`, destructors                                                                           |                                                        |                                                                         |
|     | Thu Feb 18  | Shallow vs. deep copy · copy constructor · copy assignment · Rule of Three                                                                   | Dynamic array class                                    | **Q03** in class (W03: operator overloading and streams)                |
| 6   | Tue Feb 23  | Move semantics: lvalues and rvalues, move constructor and move assignment, `std::move`                                                       |                                                        | **W04**                                                                 |
|     | Thu Feb 25  | Rule of Five and Rule of Zero · `= default` / `= delete`                                                                                     |                                                        | **Q04** in class (W04: lifetime and copy semantics)                     |
| 7   | Tue Mar 2   | RAII · `std::unique_ptr`, `std::shared_ptr` (`weak_ptr` briefly)                                                                             |                                                        | **W05**                                                                 |
|     | Thu Mar 4   | Exceptions: `throw` / `try` / `catch`, custom exception classes, exception safety with RAII · **P01 kickoff**                                |                                                        | **Q05** in class (W05: move semantics, Rule of Five / Zero)             |
| 8   | Tue Mar 9   | Object relationships: association, aggregation, composition · who owns what                                                                  | `Card` / `Deck` / `Hand`                               | **W06**                                                                 |
|     | Thu Mar 11  | Delegation · UML class diagrams · designing a small system                                                                                   |                                                        | **Q06** in class (W06: RAII, smart pointers, exceptions)                |
| —   | Mar 15 – 19 | **Spring Break**                                                                                                                             |                                                        |                                                                         |
| 9   | Tue Mar 23  | Exam 2 review ([study guide](./Assignments/T02/))                                                                                            |                                                        | **W07**                                                                 |
|     | Thu Mar 25  | **Exam 2 (weeks 5 – 8)**                                                                                                                     |                                                        |                                                                         |
| 10  | Tue Mar 30  | Inheritance: base and derived classes, `protected`, constructor chaining, is-a vs. has-a                                                     |                                                        | **P01** (printed README in class)                                       |
|     | Thu Apr 1   | Overriding vs. overloading · `virtual` functions · `override` / `final` · virtual destructors · **P02 kickoff**                              |                                                        | **Q07** in class (W07: object relationships)                            |
| 11  | Tue Apr 6   | Abstract classes as interfaces · pure virtual functions · polymorphic containers (`vector<unique_ptr<Base>>`) · object slicing               |                                                        | **W08**                                                                 |
|     | Thu Apr 8   | Composition vs. inheritance · Strategy and Factory patterns                                                                                  |                                                        | **Q08** in class (W08: inheritance)                                     |
| 12  | Tue Apr 13  | Function and class templates · compile-time vs. runtime polymorphism                                                                         |                                                        | **W09**                                                                 |
|     | Thu Apr 15  | Standard library: containers, iterators, algorithms, lambdas · user-defined types in containers · **P03 kickoff**                            |                                                        | **Q09** in class (W09: polymorphism); **P02** (printed README in class) |
| 13  | Tue Apr 20  | Design: cohesion and coupling, selected SOLID principles, Adapter / Composite / Observer, unit testing                                       |                                                        | **W10**                                                                 |
|     | Thu Apr 22  | **Python 1:** Python for C++ programmers · the object model, `self`, `__init__`, instance vs. class attributes, `__str__` / `__repr__`       | Battle Arena lessons [1](./Lectures/Python_OOP_Lessons/Lesson_01.md) and [5](./Lectures/Python_OOP_Lessons/Lesson_05.md) · **PY01 kickoff** | **Q10** in class (W10: templates and the standard library)              |
| 14  | Tue Apr 27  | **Python 2:** encapsulation without access modifiers (`_name`, properties) · class and static methods · `@dataclass`                         | Lessons [3](./Lectures/Python_OOP_Lessons/Lesson_03.md) and [6](./Lectures/Python_OOP_Lessons/Lesson_06.md) · **W12 handed out** | **W11**                                            |
|     | Thu Apr 29  | **Exam 3 (weeks 10 – 13, C++)** ([study guide](./Assignments/T03/))                                                                          |                                                        |                                                                         |
| 15  | Tue May 4   | **Python 3:** protocols and dunder methods (Python's operator overloading) · inheritance, `super()`, duck typing                             | Lessons [4](./Lectures/Python_OOP_Lessons/Lesson_04.md) and [2](./Lectures/Python_OOP_Lessons/Lesson_02.md) | **[W12](./Assignments/W12/)**; **[PY01](./Assignments/PY01/)** (printed README in class) |
|     | Thu May 6   | **Python 4:** composition, ABCs and Protocols · modules and packages · C++ vs. Python OOP · final review ([study guide](./Assignments/T04/)) | Lessons [8](./Lectures/Python_OOP_Lessons/Lesson_08.md) and [7](./Lectures/Python_OOP_Lessons/Lesson_07.md) | **Q11** in class (W12: small Python classes); **P03** (printed README in class) |
| —   | Thu May 13  | **Final Exam**, 10:30 a.m. – 12:30 p.m.                                                                                                      |                                                        |                                                                         |

---

## Assignments at a glance

All due dates are class days; uploads are due in your repo by 11:59 p.m.

| Item      | Topic                                                                                                                                                                                                                                                          | Assigned                  | Due        |
| --------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------- | ---------- |
| W01       | Classes and access control                                                                                                                                                                                                                                     | Week 1                    | Tue Jan 26 |
| W02       | Constructors, `const`, `static`                                                                                                                                                                                                                                | Week 2                    | Tue Feb 2  |
| W03       | Operator overloading and streams                                                                                                                                                                                                                               | Week 3                    | Tue Feb 9  |
| W04       | Lifetime and copy semantics                                                                                                                                                                                                                                    | Week 5                    | Tue Feb 23 |
| W05       | Move semantics, Rule of Five / Zero                                                                                                                                                                                                                            | Week 6                    | Tue Mar 2  |
| W06       | RAII, smart pointers, exceptions                                                                                                                                                                                                                               | Week 7                    | Tue Mar 9  |
| W07       | Object relationships                                                                                                                                                                                                                                           | Week 8                    | Tue Mar 23 |
| W08       | Inheritance                                                                                                                                                                                                                                                    | Week 10                   | Tue Apr 6  |
| W09       | Polymorphism                                                                                                                                                                                                                                                   | Week 11                   | Tue Apr 13 |
| W10       | Templates and the standard library                                                                                                                                                                                                                             | Week 12                   | Tue Apr 20 |
| W11       | Designing with objects                                                                                                                                                                                                                                         | Week 13                   | Tue Apr 27 |
| W12       | Small Python classes                                                                                                                                                                                                                                           | Week 14                   | Tue May 4  |
| P01       | Image Tool, Part 1: `Color` operators, an RAII `Image` class, command-line parsing, six image-adjustment formulas                                                                                                                                              | Thu Mar 4                 | Tue Mar 30 |
| P02       | Party Battle: heroes vs. monsters, a four-level hierarchy of ten character classes plus one of your own, teams that own their members, and a `Battle` graded by seeded logs (inheritance, abstract classes, virtual functions, Observer, dependency injection) | Thu Apr 1                 | Thu Apr 15 |
| PY01      | Battle Arena in Python: a dataclass, properties, class methods, and unit tests, checked against seeded logs                                                                                                                                                    | Thu Apr 22                | Tue May 4  |
| P03       | Image Tool, Part 2: filter hierarchy and pipeline, `Matrix<T>`, convolution kernels, Sobel edges (Strategy, Template Method, Adapter, Composite, Factory; unit tests)                                                                                          | Thu Apr 15                | Thu May 6  |
| Q01 – Q11 | Quizzes, last 10–15 minutes of class                                                                                                                                                                                                                           | Thursdays, non-exam weeks | in class   |
