# Assignment: Composition over Inheritance

## Objective

Research and understand the principle **Composition over Inheritance** in Object-Oriented Programming (OOP).

The goal is to understand the differences between inheritance and composition, why composition is often preferred, and when each approach is appropriate.

Your research must include practical examples and real design scenarios, not just theoretical explanations.

## Rules for Using AI and Working Independently

You may use AI tools (ChatGPT, Claude, Copilot, etc.) to help you learn, but the analysis and conclusions must be yours.

**Good uses of AI**
- Explaining a concept you don't understand, then checking it against a real reference.
- Asking for feedback on a draft *you* wrote ("what is unclear or missing?").
- Fixing grammar or translation of text you wrote.
- Helping with compiler errors, build setup, or boilerplate code that you then read, understand, and adapt.

**Not acceptable**
- Submitting AI-generated text as your own analysis, especially for Part 4 and Part 5. **Part 5 must be written in your own words.**
- Having AI write all of your code or all of your report and pasting it in.
- Using references you have not opened yourself. AI tools often invent books, papers, and links. Fake references count as academic misconduct.
- Copying from, sharing with, or letting another student copy your report or code. Discussing ideas is fine; the written report, the code, and the examples must be your own.

**Your responsibilities**
1. **Check everything AI tells you.** AI makes confident mistakes about design patterns. You are responsible for every statement and line of code you submit.
2. **Run your code.** Do not submit code you have never compiled and run.
3. **Disclose your AI use.** Add a short *AI Use Statement* at the end of your report (see Submission Requirements). If you did not use AI, say so.
4. **Be ready to explain.** Some students will be asked, after submission, to explain their design and make a small change to their code in a short (5-10 minute) oral check. If you cannot explain your own work, the related sections may receive no credit.

Disclosed and sensible AI use will not be penalized. Hidden AI use, fake references, and copied work will.

## Part 1 – Fundamental Concepts

Research and explain the following topics:

1. **Inheritance**
   - What is inheritance?
   - What problems does it solve?
   - What are its advantages and disadvantages?
   - Explain IS-A relationships.

2. **Composition**
   - What is composition?
   - How does it differ from inheritance?
   - Explain HAS-A relationships.
   - How does composition support code reuse?

3. **Composition vs. Inheritance**
   - Compare the two approaches in terms of:
     - Code reuse
     - Coupling
     - Flexibility
     - Extensibility
     - Maintainability
     - Testing
   - Present this comparison as **one table**, with a short justification in each cell (not just "better" or "worse").

4. **Composition over Inheritance**
   - What does this principle mean?
   - Why is it recommended?
   - What problems does it attempt to prevent?
   - Does it mean inheritance should never be used?

Explain in your own words and cite your sources. Pasted definitions will receive low marks.

## Part 2 – Practical Examples

Find or develop at least **three practical examples** demonstrating inheritance and composition.

For each example:

1. Describe the business scenario or problem.
2. Present a possible inheritance-based design.
3. Explain its limitations or potential problems.
4. Present an alternative composition-based design.
5. Compare the two designs and explain why one is more appropriate.

Possible scenarios:

- Payment methods: Credit Card, Debit Card, QR Payment, Cash.
- Vehicles: Cars, Motorcycles, Electric Vehicles.
- Employees: Full-time, Part-time, Contractors.
- Notification systems: Email, SMS, Push Notifications.
- Game characters: Different movement, attack, and defense behaviors.
- File storage: Local Storage, Cloud Storage, Database Storage.

You may choose your own scenarios.

At least one example must include actual source code.

To keep reports original, the three examples must be from **different domains**, and **at least one must be your own scenario** (not from the list above). In the example with source code, the program must print your name and student ID when it runs, and the report must include the **real console output**.

## Part 3 – Design Problems and Refactoring

Study situations where inheritance can lead to poor software design.

Discuss at least three of the following:

- Deep inheritance hierarchies.
- Fragile Base Class Problem.
- Tight coupling between parent and child classes.
- Inappropriate IS-A relationships.
- Subclass explosion caused by combining multiple independent features.
- Liskov Substitution Principle violations.
- Difficulty changing behavior at runtime.

For at least one problem:

1. Present a problematic design using inheritance.
2. Explain why the design is problematic (show evidence, for example a failing test, a behavior that breaks after a base-class change, or the number of subclasses needed).
3. Refactor it using composition.
4. Explain how the new design improves the original one, and mention at least one thing that became harder or more verbose.

Include source code and a class diagram where appropriate.

You may reuse a Part 2 example for the refactoring, but explain the problem in more depth than you did in Part 2.

## Part 4 – Critical Thinking and Trade-offs

Research and discuss the following questions:

1. Is composition always better than inheritance? Why or why not?
2. What are the disadvantages of composition?
3. Can excessive composition make a design unnecessarily complicated?
4. When is inheritance a good design choice?
5. How does composition relate to the Strategy and Decorator design patterns?
6. How does composition help follow the Open/Closed Principle and Dependency Inversion Principle?

Provide examples to support your arguments.

## Part 5 – Personal Conclusion

Based on your research, answer:

- What are the most important lessons you learned?
- What signs would make you reconsider an inheritance-based design?
- What guidelines would you follow when deciding between inheritance and composition?

Your conclusion should reflect your own understanding rather than simply repeat definitions from references. Mention at least one specific moment from *this* assignment (a bug, a surprise, a decision you changed, or something a reference or AI tool got wrong). **This part must be written without AI.**

## Submission Requirements

Submit a report in PDF format (recommended length: 12-25 pages) containing:

- Fundamental concepts and research.
- Practical examples and comparisons.
- Source code for relevant examples.
- Class diagrams where appropriate.
- Critical analysis and personal conclusions.
- References and sources.
- **AI Use Statement** (see below).

Also submit the **source code** (a ZIP or a repository link) with a short `README` explaining how to build and run it. Each source file should start with a comment containing your name and student ID. Working in a Git repository is encouraged; several commits over several days show your progress.

Use clear section headings that match the Parts and numbering in this document, so your answers are easy to find.

**References:** list at least 6 sources, including at least 2 authoritative ones (for example, the *Design Patterns* book, *Effective Java*, or official language documentation). For each, give the author, title, year, and URL or ISBN, and cite it in the text, e.g. [3].

**AI Use Statement (put at the end of the report):**

```
I used / did not use AI tools for this assignment.
Tools used: ____________________
How I used them (1-3 sentences): ____________________
I checked all references and ran all submitted code. Part 5 is my own writing.
Name / Student ID / Date:
```

Source code must be readable and include enough explanation to understand the design decisions.

You may use C++, Java, C#, or another OOP language.

**Important:** Do not simply claim that composition is better than inheritance. Explain the actual design problems, trade-offs, and reasons behind your choices.

## Evaluation Criteria

| Criteria | Weight |
|---|---:|
| Understanding of fundamental concepts | 20% |
| Quality and relevance of practical examples | 25% |
| Analysis of design problems and refactoring | 25% |
| Critical thinking and understanding of trade-offs (Parts 4 and 5) | 20% |
| Report quality and references | 10% |
| **Total** | **100%** |

Marks may be reduced for code that does not run, output that does not match the report, missing or fake references, a missing AI Use Statement, or work you cannot explain in the oral check.
