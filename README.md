<picture>
  <source media="(prefers-color-scheme: dark)" srcset="./images/cmps-2143-header-dark.png">
  <source media="(prefers-color-scheme: light)" srcset="./images/cmps-2143-header.png">
  <img src="./images/cmps-2143-header.png" width="100%" alt="Midwestern State University — CMPS 2143 Object Oriented Programming in C++">
</picture>

# CMPS 2143 — Object-Oriented Programming in C++

## Course Information

### General Course Info
- __Days:__ TR 12:30 p.m. - 1:50 p.m. 
- [__Location:__](https://msutexas.edu/about/_assets/files/maps/campus-map-legend.pdf) BO 103
- [__Semester:__](https://msutexas.edu/registrar/schedule/spring/index.php) Tuesday January 19<sup>th</sup> - Friday May 7<sup>th</sup>, 2027
- [__Holidays:__](https://msutexas.edu/registrar/calendars) 
  - __Spring Break__ Monday March 15<sup>th</sup> - Friday March 19<sup>th</sup>
  - __Good Friday__ Friday March 26<sup>th</sup>
- [__Last Day for “W”:__](https://msutexas.edu/registrar/calendars) Wednesday April 28<sup>th</sup>
- [__Last Day of Class:__](https://msutexas.edu/registrar/calendars) Friday May 7<sup>th</sup>
- [__Final Exam:__](https://msutexas.edu/registrar/schedule/finalexamschedule.php) Thursday May 13<sup>th</sup> 10:30 a.m. - 12:30 p.m.

### Instructor and Contact

- **Instructor:** Dr. Terry Griffin
- **Office:** Bolin Hall 124-F
- **Office Phone:** (940) 397-4439
- **Email:** terry.griffin@msutexas.edu

### Office Hours

<p align="center">
<a href="./images/Griffin_Office_Spring_2027.svg" target="_blank"><img src="./images/Griffin_Office_Spring_2027.svg" alt="image host" width="600"/></a>
</p>

### Course Communication

- **Course Communication Platform:** Discord
- **Zoom:** https://msutexas-edu.zoom.us/j/9403974439
- **GitHub:** Course repository information will be provided in class.

Course announcements, assignment information, questions, and class discussion may be distributed through the course communication platform and GitHub.

### Textbook and Resources

**Required Textbook:** None

No textbook is required. Course materials will be provided by the instructor or made available through course resources.

Students will need access to a computer capable of compiling and running modern C++ programs, Git/GitHub, and other development tools introduced during the semester.

### Prerequisites

This course assumes prior programming experience.

Students should enter the course with experience in:

- variables, expressions, conditionals, loops, and functions;
- arrays and basic data structures;
- pointers and references;
- linked versus array-based structures;
- basic classes and member functions; and
- introductory C++ programming.

---

## Course Overview

### Course Description

This course develops object-oriented programming and software design skills using C++.

The course emphasizes the design of user-defined types that behave predictably and integrate naturally with the language and standard library. Students will study abstraction, encapsulation, object lifetime, resource management, operator overloading, composition, inheritance, polymorphism, generic programming, and modern C++ design practices.

Object-oriented programming will be presented as one collection of tools for software design rather than as a required solution for every programming problem. Particular attention will be given to choosing appropriate abstractions and relationships among program components.

### Learning Objectives

By the end of the course, students should be able to:

1. Design classes that represent meaningful software abstractions.
2. Distinguish between a class's public interface and its implementation.
3. Use constructors, access control, and class invariants to maintain valid object state.
4. Explain object lifetime, copying, assignment, movement, and destruction.
5. Apply RAII and modern C++ ownership techniques.
6. Explain and apply the Rule of Three, Rule of Five, and Rule of Zero.
7. Overload operators appropriately for user-defined types.
8. Design types with natural and predictable interfaces.
9. Distinguish among association, aggregation, composition, and inheritance.
10. Select composition or inheritance based on the relationship being modeled.
11. Implement runtime polymorphism using virtual functions and abstract interfaces.
12. Use templates and generic programming techniques.
13. Integrate user-defined types with standard containers and algorithms.
14. Recognize common problems involving ownership, object slicing, coupling, and poor abstraction.
15. Refactor object-oriented code toward clearer and more maintainable designs.
16. Evaluate whether an object-oriented solution is appropriate for a given problem.
17. Explain and defend significant software-design decisions.
18. Implement classes in Python and compare Python's object model with C++.

### Teaching Approach

A central theme of the course is the design of **useful user-defined types**.

C++ allows programmers to create types that can behave much like types built into the language. A well-designed class can be constructed, copied, moved, compared, printed, stored in containers, passed to algorithms, and used naturally through overloaded operators.

The course will therefore emphasize not simply how to create classes, but how to design classes with interfaces that are natural, predictable, and appropriate for the abstraction being represented.

Inheritance and runtime polymorphism are important object-oriented techniques, but they are not appropriate solutions for every problem. Students will compare inheritance with composition, generic programming, and other approaches and will be expected to select techniques based on the needs of the problem.

The objective is not to maximize the number of classes or inheritance relationships in a program.

The objective is to create useful abstractions.

### Major Course Themes

#### Classes as User-Defined Types

Classes will be treated as mechanisms for defining new types rather than simply grouping variables and functions.

Topics include:

- classes and objects; `struct` versus `class`;
- abstraction and encapsulation;
- public interfaces, access control, and member functions;
- header and implementation files;
- constructors, member initializer lists, and delegating constructors;
- the `this` pointer;
- `const` correctness;
- static members;
- class invariants; and
- `enum class`.

#### Overloading and Natural Interfaces

C++ allows user-defined types to participate in many of the same operations as built-in types.

Topics include:

- function overloading;
- arithmetic, comparison, and assignment operators;
- member versus non-member operators and `friend`;
- stream insertion and extraction, including file streams;
- indexing;
- conversion constructors, conversion operators, and `explicit`; and
- three-way comparison (`<=>`) where appropriate.

Operator overloading will be used to develop types whose operations are consistent with the abstraction they represent.

#### Object Lifetime, Ownership, and Resources

Students will study how objects are created, copied, moved, and destroyed, and who is responsible for cleaning up.

Topics include:

- stack versus heap and object lifetime;
- dynamic memory with `new` and `delete`;
- destructors;
- shallow versus deep copying;
- copy constructors and copy assignment;
- move constructors, move assignment, and `std::move`;
- the Rule of Three, Rule of Five, and Rule of Zero;
- `= default` and `= delete`;
- RAII;
- smart pointers (`unique_ptr`, `shared_ptr`); and
- exceptions and exception safety.

#### Object Relationships and Composition

Larger programs are constructed by combining objects with different responsibilities.

Topics include:

- association, aggregation, and composition;
- ownership in relationships;
- delegation; and
- UML class diagrams.

Composition will be compared with inheritance as an alternative method for constructing larger systems from smaller components.

#### Inheritance and Runtime Polymorphism

Inheritance will be studied as one mechanism for representing type relationships and supporting runtime polymorphism.

Topics include:

- base and derived classes and `protected` members;
- constructor chaining;
- overriding versus overloading;
- virtual functions, `override`, and `final`;
- virtual destructors;
- abstract classes and pure virtual functions as interfaces;
- base-class references and pointers;
- polymorphic containers (`vector<unique_ptr<Base>>`);
- object slicing; and
- substitutability.

Students will distinguish between inheritance used to represent meaningful type relationships and inheritance used only for code reuse.

#### Generic Programming and the Standard Library

C++ templates provide another form of polymorphism that does not depend on inheritance, and the standard library is built on them.

Topics include:

- function templates and class templates;
- compile-time versus runtime polymorphism;
- standard containers (`vector`, `list`, `deque`, `map`, `set`, stacks and queues);
- iterators and algorithms;
- lambdas;
- using user-defined types with standard containers and algorithms; and
- concepts, briefly.

#### Object-Oriented Design

The course will introduce principles intended to improve maintainability and reduce unnecessary complexity.

Topics include:

- cohesion and coupling;
- separation of concerns;
- selected SOLID principles (single responsibility, open/closed, Liskov substitution);
- design patterns used in course projects: Strategy, Factory, Adapter, Composite, and Observer;
- refactoring and code smells; and
- unit testing.

Design principles and patterns will be treated as tools rather than fixed rules.

#### Object-Oriented Programming in Python

The last part of the semester revisits the course's ideas in Python and compares the two languages.

Topics include:

- the Python object model, `self`, and `__init__`;
- instance and class attributes;
- encapsulation by convention and properties;
- class methods, static methods, and `@dataclass`;
- protocols and dunder methods (Python's operator overloading);
- inheritance, `super()`, and duck typing;
- abstract base classes and Protocols;
- modules and packages; and
- deterministic destruction in C++ versus reference counting and garbage collection in Python.

#### Supporting Tools

The following are introduced as needed within assignments and projects:

- build tools (CMake);
- Git/GitHub workflow;
- debugging; and
- terminal user interfaces for projects.

---

## Topics

> Tentative order. The exact pace may change based on class progress and student questions. Every exam has a study guide listing what it covers. The day-by-day plan is in [SCHEDULE.md](SCHEDULE.md).

- [ ] **Part I — Classes and Natural Interfaces (weeks 1 – 3)**
  - [ ] Tools: compiler, CMake, Git/GitHub; C++ refresher
  - [ ] From `struct` to `class`: encapsulation, access control, member functions
  - [ ] Header and implementation files
  - [ ] Constructors, member initializer lists, delegating constructors, `this`
  - [ ] `const` correctness, `static` members, class invariants, `enum class`
  - [ ] Function and operator overloading; member vs. non-member; `friend`
  - [ ] Stream operators and file streams; indexing; conversions and `explicit`
- [ ] **Part II — Lifetime, Ownership, and Relationships (weeks 5 – 8)**
  - [ ] Stack vs. heap, `new` / `delete`, destructors
  - [ ] Shallow vs. deep copy; copy constructor and copy assignment; Rule of Three
  - [ ] Move semantics; Rule of Five and Rule of Zero; `= default` / `= delete`
  - [ ] RAII and smart pointers
  - [ ] Exceptions and exception safety
  - [ ] Association, aggregation, composition; ownership in relationships
  - [ ] Delegation and UML class diagrams
- [ ] **Part III — Inheritance, Polymorphism, Templates, and Design (weeks 10 – 13)**
  - [ ] Base and derived classes, `protected`, constructor chaining
  - [ ] Overriding vs. overloading; `virtual`, `override`, `final`; virtual destructors
  - [ ] Abstract classes as interfaces; polymorphic containers; object slicing
  - [ ] Composition vs. inheritance; Strategy and Factory patterns
  - [ ] Function and class templates; compile-time vs. runtime polymorphism
  - [ ] Standard containers, iterators, algorithms, and lambdas
  - [ ] Cohesion, coupling, selected SOLID principles; Adapter, Composite, Observer; unit testing
- [ ] **Part IV — Object-Oriented Programming in Python (weeks 13 – 15)**
  - [ ] The Python object model: `self`, `__init__`, attributes, `__str__` / `__repr__`
  - [ ] Encapsulation by convention, properties, class and static methods, `@dataclass`
  - [ ] Dunder methods and protocols; inheritance, `super()`, duck typing
  - [ ] Composition, ABCs and Protocols; modules and packages; C++ vs. Python

## Course Calendar

Tentative; exam dates are confirmed in class. Holidays, the last day for a "W" and the final exam are listed in General Course Info. **Full day-by-day schedule with due dates: [SCHEDULE.md](SCHEDULE.md)**

| Week  | Dates           | Topics                                                                  | Assessment             |
| :---: | :-------------- | :---------------------------------------------------------------------- | :--------------------- |
|   1   | Jan 19 – Jan 21 | Course intro, tools, from `struct` to `class`                           |                        |
|   2   | Jan 26 – Jan 28 | Constructors, `const`, `static`, invariants                             | Q01                    |
|   3   | Feb 2 – Feb 4   | Function and operator overloading, streams, conversions                 | Q02                    |
|   4   | Feb 9 – Feb 11  | Value-type workshop and review                                          | **Exam 1** (Thu Feb 11) |
|   5   | Feb 16 – Feb 18 | Memory, destructors, copy semantics, Rule of Three                      | Q03                    |
|   6   | Feb 23 – Feb 25 | Move semantics, Rule of Five / Zero                                     | Q04                    |
|   7   | Mar 2 – Mar 4   | RAII, smart pointers, exceptions                                        | Q05; P01 assigned      |
|   8   | Mar 9 – Mar 11  | Object relationships, delegation, UML                                   | Q06                    |
|   —   | Mar 15 – Mar 19 | *Spring Break*                                                          |                        |
|   9   | Mar 23 – Mar 25 | Review                                                                  | **Exam 2** (Thu Mar 25) |
|  10   | Mar 30 – Apr 1  | Inheritance, virtual functions                                          | Q07; P01 due; P02 assigned |
|  11   | Apr 6 – Apr 8   | Abstract classes, polymorphism, composition vs. inheritance             | Q08                    |
|  12   | Apr 13 – Apr 15 | Templates and the standard library                                      | Q09; P02 due; P03 assigned |
|  13   | Apr 20 – Apr 22 | Design principles and testing; **Python begins**                        | Q10; PY01 assigned     |
|  14   | Apr 27 – Apr 29 | Python: encapsulation, properties, dataclasses                          | **Exam 3** (Thu Apr 29) |
|  15   | May 4 – May 6   | Python: protocols, inheritance, ABCs; final review                      | Q11; PY01 due; P03 due |
|   —   | Thu May 13      | **Final Exam**, 10:30 a.m. – 12:30 p.m.                                 |                        |

### Key Dates

- **Exam 1:** Thursday, February 11 (week 4), covering weeks 1 – 3
- **Exam 2:** Thursday, March 25 (week 9), covering weeks 5 – 8
- **Exam 3:** Thursday, April 29 (week 14), covering weeks 10 – 13 (C++)
- **Final Exam:** Thursday, May 13, 10:30 a.m. – 12:30 p.m., comprehensive, C++ only
- **Spring Break:** March 15 – 19
- **Quizzes:** when given, the last 10–15 minutes of class on Thursdays, in weeks without an exam
- **Due dates:** always a class day; uploads are due in your repo by **11:59 p.m.** Worksheets are due the Tuesday after the week they cover (see [SCHEDULE.md](SCHEDULE.md))
- **Programs:** P01 due Tue Mar 30 · P02 due Thu Apr 15 · PY01 due Tue May 4 · P03 due Thu May 6. Bring a printed copy of your program's README to class on the due date

---

## Coursework and Assessment

### Programming Assignments

Programming assignments will emphasize both correctness and software design.

Students will develop programs that demonstrate concepts such as:

- meaningful abstractions;
- appropriate class interfaces;
- constructors and object lifetime;
- operator overloading;
- resource ownership;
- composition;
- inheritance and polymorphism;
- templates;
- standard library integration; and
- maintainable program organization.

Assignments must compile and run successfully.

Students are responsible for understanding and being able to explain submitted code.

All work is due on a class day and must be uploaded to the student's course repository by 11:59 p.m. that day. Worksheets are due the Tuesday after the week they cover; exact dates are in [SCHEDULE.md](SCHEDULE.md).

### Projects

Four programming projects require students to combine several major course concepts into larger software solutions:

- **P01 — Image Tool, Part 1:** a `Color` class with overloaded operators, an RAII `Image` class (exceptions, static factories), a command-line parser, and six published image-adjustment formulas (BT.601 grayscale, sepia, contrast, gamma, …).
- **P02 — Party Battle:** heroes vs. monsters. A four-level hierarchy of ten character classes plus one of your own design, teams, and a `Battle` that runs them all without checking types (inheritance and runtime polymorphism). Graded by seeded, reproducible battle logs; an FTXUI arena view lets you watch or play.
- **PY01 — Battle Arena in Python:** a small, one-file version of the party battle, with a dataclass, a property that guards its data, class methods, and unit tests. Graded by seeded, reproducible battle logs.
- **P03 — Image Tool, Part 2:** a polymorphic filter pipeline, a `Matrix<T>` class template, convolution kernels, and Sobel edge detection, using the Strategy, Template Method, Adapter, Composite, and Factory patterns, with unit tests.

Every project submission has two parts:

1. **A printed copy of the program's README**, handed in at class on the due date. The README must include a detailed discussion of the solution and instructions for building and running the program.
2. **The code and README uploaded to the student's course repository** by 11:59 p.m. on the due date.

Project requirements may include:

- multiple interacting classes;
- appropriate object relationships;
- operator overloading;
- composition or inheritance;
- polymorphism;
- templates or standard library components;
- testing;
- documentation; and
- GitHub-based submission.

Project-specific requirements will be provided separately.

### Quizzes

Quizzes, when given, take the last 10–15 minutes of class on Thursdays in weeks without an exam.

Quizzes may cover:

- recent lecture material;
- programming assignments;
- assigned readings or examples;
- C++ syntax and behavior; and
- conceptual design questions.

Quiz scheduling may change when necessary because of examinations, holidays, projects, or changes in course pace.

### Examinations

Three major examinations are planned during the semester.

They are scheduled for:

- **Exam 1:** Week 4 (Thursday, February 11)
- **Exam 2:** Week 9 (Thursday, March 25)
- **Exam 3:** Week 14 (Thursday, April 29)

Examinations may include:

- conceptual questions;
- code reading;
- code tracing;
- short programming problems;
- class-design questions;
- comparisons among design alternatives; and
- material drawn from programming assignments.

Study guides will identify the major material students should prepare for each examination.

### Final Examination

The final examination will be comprehensive and will emphasize the major concepts developed throughout the semester. All of the code on it is in C++. Python is assessed through PY01, one worksheet, and one quiz, and not on the final.

Students should be prepared to:

- interpret and evaluate class designs;
- explain object lifetime and ownership;
- reason about copying and moving;
- use and interpret overloaded operators;
- compare composition and inheritance;
- reason about polymorphism;
- work with templates and generic programming; and
- evaluate alternative software designs.

The examination will emphasize understanding and application rather than memorization of isolated definitions.

### GitHub Portfolio

Students will maintain a GitHub repository containing their work from the course.

The portfolio should demonstrate both completed programming work and professional organization.

Course repositories may include:

- source files;
- header files;
- README files;
- documentation;
- sample input and output;
- test files;
- project materials; and
- other files required by assignments.

The GitHub portfolio will be evaluated separately as part of the final course grade.

---

## Grading

### Grade Weights

| Category                 |   Weight | Notes                        |
| :----------------------- | -------: | :--------------------------- |
| Exams (3)                |      40% | Weeks 4, 9, 14               |
| Quizzes                  |      20% | Thursdays, non-exam weeks    |
| Final Examination        |      15% | Date in General Course Info  |
| Programming Projects (4) |      10% | Printed README + repo upload |
| GitHub Portfolio         |      10% | Resume builder               |
| Participation            |       5% | Just show up                 |
| **Total**                | **100%** |                              |

### Grade Scale

| Grade | Percentage |
| :---: | ---------: |
|   A   |     90–100 |
|   B   |      80–89 |
|   C   |      70–79 |
|   D   |      60–69 |
|   F   |   Below 60 |

### Grading Notes

Grades will be based on demonstrated understanding of course concepts as well as successful completion of assigned work.

Programming work may be evaluated for:

- correctness;
- design;
- readability;
- documentation;
- appropriate use of C++ features;
- completeness; and
- the student's ability to explain the submitted solution.

Programming assignments, quizzes, and examinations may build on material introduced in earlier assignments.

---

<!-- BEGIN common-policies (source: _Common/syllabus/policies.md — edit there, not in a course README) -->

## Common Course Policies

### Attendance

Excessive absences will result in a reduction of your overall grade.

<!-- TBD: define "excessive" (number of absences) and the size of the reduction. A university catalog page (seen only in a search snippet; the page itself refused automated access) says that when attendance counts toward the grade, the instructor must tell students the specifics in writing at the start of the semester. -->

### Classroom Conduct

You are expected to pay attention in class. If you are overly involved with your own electronic devices, I will ask you to turn them off or put them away.

### Late Work

Late work may be accepted unless an assignment specifies that late submissions are not allowed.

Unless otherwise stated:

- the initial late penalty is **15 points**;
- an additional **5 points** may be deducted for each subsequent class period;
- penalties may continue until the assignment has lost up to 50 points; and
- extremely late work may be refused at the instructor's discretion.

Some assignments, particularly assignments near the end of the semester, may have firm deadlines and may not be accepted late.

### Missed Exams and Quizzes

I do not give makeup quizzes.

If you are going to miss an exam, inform me and we can possibly work something out. This is not a guarantee. I can replace a missed exam with your final exam score, but again, it depends on attendance, participation in class, paying attention, and the like.

### Testing Procedures

- Nothing is allowed on the desk except the exam and a pencil. Calculators are not necessary in my class.
- Everything else must be placed at the back of the room, or under your desk in a completely zipped bag.
- If I see a device such as an AirPod, a phone, or glasses with a camera, I will take your exam with no questions asked, and you will earn a zero.

### Use of Large Language Models and AI-Assisted Tools

Large language models and AI-assisted programming tools may be useful for:

- explanation;
- brainstorming;
- debugging;
- documentation;
- code review;
- learning unfamiliar syntax; and
- limited implementation assistance.

These tools should support learning rather than replace it.

Students remain responsible for:

- understanding submitted work;
- verifying generated information and code;
- testing generated solutions;
- complying with assignment-specific restrictions;
- identifying external assistance when required; and
- being able to explain and modify submitted work.

Submitting generated work that a student does not understand does not demonstrate mastery of course material.

Individual assignments may impose additional restrictions or requirements concerning AI-assisted tools.

### Recording of Classes

You do not have my permission to record lectures unless you have an approved accommodation that states it is necessary. In any case, you do not have my permission to post any audio or video of my lectures.

---

## Department Policies and Resources

### Academic Misconduct Policy

<!-- Verbatim from the Department of Computer Science Graduate Student Handbook 2024-2025:
     https://msutexas.edu/academics/scienceandmath/computer-science/_assets/files/cmps-graduate-handbook.pdf
     Paragraph 1 = its "Academic Dishonesty Policy" definition; the rest = its "Computer Science Program Academic Dishonesty Procedure".
     The department's Fall 2026 CMPS 1044 syllabus uses the same text, except "within the program" for "in the program"
     and "Office of Student Conduct" for "Office of Student Rights and Responsibilities". -->

Cheating, collusion, and plagiarism (the act of using source material of other persons, either published or unpublished, without following the accepted techniques of crediting, or the submission for credit of work not the individual's to whom credit is given). Additional guidelines on procedures in these matters may be found in the Office of Student Rights and Responsibilities.

The Department of Computer Science has adopted the following policy related to academic misconduct. The policy will be applied to all submission of work for credit as determined by the instructor of the course, e.g., assignments, quizzes and exams. (See below for link to MSU definitions.)

- 1st instance of cheating in the program: The student will be assigned a non-replaceable grade of zero for the assignment, project or exam. If the final grade in the course, does not result in a one letter grade reduction, the student will receive a one letter grade reduction in course.
- Further instances of cheating in any course within the program: The student will receive a grade of F in the course & be removed from the course.
- All instances of cheating will be reported to the Department Chair, the MCOSME Dean, the Dean of Graduate Students, if a graduate student, and the Office of Rights and Responsibilities, who may decide at their own discretion to impose a stiffer sanction based on knowledge of other instances of cheating at MSU Texas.

**Note: Letting a student look at your work is collusion and is academic misconduct!**

See Also: [MSU Student Handbook](https://msutexas.edu/student-life/_assets/files/handbook.pdf): Appendix E: Academic Misconduct Policy & Procedures.

### Computer Science Tutoring

Tutoring is offered in Bolin 123 and at the Moffett Library Computer Lab.

---

## University Policies and Resources

### Students Requiring Accommodations

I will always accommodate students in a way that benefits them. This doesn't always include the Disability Support Center. However, if that is the solution best for you, it is located in the Student Wellness Center, and their number is (940) 397-4140.

<!-- CHECK: the department's Fall 2026 CMPS 1044 syllabus says "Disability Support Services, located in the Student Wellness Center, (940) 397-4140". Confirm the office's current name and location before publishing. -->

### Midterm Progress Reports

I have to submit a midterm progress report. The choices given to professors do not explain all situations. For example, if we have had only a single exam, you would appear to be in academic distress, so that is what I have to report. Again, I will work with any student to explain or clarify.

### Campus Carry

<!-- Verbatim: Provost-supplied syllabus statement (quoted in the Fall 2025 MENG 1101 syllabus, which notes the statement is optional and aligns with Texas Tech University System legal guidance). Governing policy: MSU Operating Policy 02.41, Carrying Concealed Handguns on Campus. -->

Effective August 1, 2016, the Campus Carry law (Senate Bill 11) allows those licensed individuals to carry a concealed handgun in buildings on public university campuses, except in locations the University establishes as prohibited. The new Constitutional Carry law does not change this process. Concealed carry still requires a License to Carry permit, and openly carrying handguns is not allowed on college campuses. For more information, visit [Campus Carry](https://msutexas.edu/campus-carry/).

### Tobacco Policy

<!-- Verbatim: MSU Smoking/Tobacco Policy statement as used in Fall 2026 department syllabi; matches the policy wording on the Wellness Center's Tobacco FREE Campus FAQ (https://msutexas.edu/student-life/wellness-center/faq.php). -->

Midwestern State University seeks to provide a safe, healthy, pleasant environment for its faculty, staff, and students. To this end, the use of tobacco products, including smoke and smokeless tobacco, and the advertising, sale, free distribution, and discarding of tobacco products shall be prohibited in all indoor and outdoor facilities and in all university vehicles. The policy extends to faculty, staff, students, vendors, guests, and visitors.

<!-- END common-policies -->
