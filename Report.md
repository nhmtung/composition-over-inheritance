# Composition vs. Inheritance: Khi nào nên "có", khi nào nên "là"?

> **Họ và tên:** Ngô Huy Mạnh Tùng  
> **Lớp:** 25CTT2  
> **MSSV:** 25120152

---

## Phần 1 - Khái niệm cơ bản

### 1. Kế thừa (Inheritance)

#### Kế thừa là gì?

Hãy tưởng tượng bạn được thừa hưởng một gia tài từ cha ông. Bạn có sẵn mọi thứ mà không cần phải gây dựng lại từ đầu. Trong lập trình hướng đối tượng, **kế thừa** hoạt động y hệt như vậy.

Kế thừa cho phép ta tạo ra một lớp mới (gọi là **lớp dẫn xuất** - derived class) dựa trên một lớp đã có (gọi là **lớp cơ sở** - base class). Lớp con sẽ tự độngViewController động "thừa hưởng" toàn bộ Gen (thuộc tính) và Kỹ năng (phương thức) của lớp cha. Chưa hết, lớp con còn có thể:

- Học thêm kỹ năng mới (bổ sung chức năng).
    
- Mở rộng vốn hiểu biết (thêm dữ liệu).
    
- Thay đổi cách hành xử (ghi đè phương thức).
    

Trong C++, có 3 kiểu kế thừa: **public**, **protected** và **private**. Phổ biến nhất là public, thường dùng để thể hiện quan hệ "là một" (IS-A). Điều thú vị là bạn có thể tạo lớp con từ một thư viện có sẵn mà không cần biết mã nguồn gốc bên trong (chỉ cần header file), và ngược lại, bạn cũng có thể chia sẻ lớp của mình cho người khác dùng mà vẫn giấu đi bí quyết (mã nguồn).

#### Kế thừa giải quyết vấn đề gì?

Câu trả lời ngắn gọn là: **Tái sử dụng mã nguồn**.

Thay vì viết lại những đoạn code giống hệt nhau cho các dự án, ta định nghĩa chúng một lần ở lớp cha và để các lớp con dùng chung. Điều này không chỉ giúp tiết kiệm thời gian mà còn giảm thiểu rủi ro phát sinh lỗi, vì mã cũ đã được kiểm thử rồi.

> **Ví dụ:** Bạn có lớp `User` với hàm `login()`. Lớp `Admin` và `Customer` chỉ cần kế thừa `User` là đều có thể đăng nhập được. Khi cần sửa lỗi đăng nhập, bạn chỉ cần sửa ở duy nhất một nơi là lớp `User`.

#### Ưu và nhược điểm

**Ưu điểm:**

- **Reuse (Tái sử dụng):** Viết ít, dùng nhiều, dễ sửa.
    
- **Modularity (Mô-đun):** Chia code thành các lớp chuyên biệt, giúp dễ đọc, dễ test và dễ fix bug.
    

**Nhược điểm (điều ít ai nói tới):**

- **Gắn kết chặt chẽ (Coupling):** Lớp con phụ thuộc quá nhiều vào lớp cha. Cha thay đổi, con có thể "gãy" theo.
    
- **Dễ bị lạm dụng:** Rất nhiều người dùng kế thừa sai mục đích, biến cây phân cấp thành một mớ bòng bong phức tạp.
    

#### Mối quan hệ IS-A: Chìa khóa của Kế thừa công khai

Kế thừa public chỉ thực sự đúng khi tồn tại mối quan hệ **"Là một" (IS-A)**.

- **Đúng:** Chuối `Banana` **là một** loại trái cây `Fruit`. Nó có cân nặng, calo và có thêm chỉ số vỏ chuối.
    
- **Sai:** Bữa trưa `Lunch` **có** một quả `Fruit`, nhưng bữa trưa **không phải là** trái cây. Đừng cho `Lunch` kế thừa `Fruit` chỉ để chứa quả táo bên trong!
    
- **Sai:** Luật sư `Lawyer` không phải là cá mập `Shark`, dù người ta hay ví von thế.
    

Tóm lại, đừng dùng kế thừa cho các quan hệ "có một" (HAS-A), "được triển khai bằng" (is-implemented-as) hay "sử dụng" (uses-a). Chỉ dùng khi quan hệ **IS-A** thực sự chính xác.

---

### 2. Thành phần (Composition)

#### Composition là gì?

Nếu Kế thừa là "sinh ra từ", thì **Composition** (quan hệ thành phần/hợp thành) là **"lắp ghép"**.

Composition là cách thiết kế mà trong đó một lớp **chứa một đối tượng của lớp khác** làm thành viên dữ liệu. Thay vì kế thừa, lớp mới "sở hữu" một đối tượng và sử dụng nó để hoàn thành công việc.

Trong code C++, nó đơn giản chỉ là việc khai báo một biến thành viên có kiểu dữ liệu là một lớp khác, chứ không phải dùng dấu `:` để kế thừa.

> **Ví dụ:** Một chiếc xe hơi `Car` **có một** động cơ `Engine`. Bạn lắp động cơ vào xe, chứ chiếc xe không phải là động cơ.

#### Composition khác Inheritance như thế nào?

Sự khác biệt lớn nhất nằm ở bản chất quan hệ:

- **Inheritance (IS-A):** Lớp con _là_ lớp cha. Kế thừa toàn bộ, không thể loại bỏ những thứ không cần thiết.
    
- **Composition (HAS-A):** Lớp chứa _có_ lớp thành phần. Nó chỉ dùng những gì cần dùng.
    

Composition linh hoạt hơn rất nhiều. Bạn có thể dễ dàng "tháo" thành phần cũ và "lắp" thành phần mới (miễn là chúng cùng giao diện) mà không làm ảnh hưởng đến bản chất của lớp chứa. Trong khi đó, kế thừa là một mối quan hệ "không thể thay đổi" (vì bạn không thể đổi cha mẹ mình).

#### Quan hệ HAS-A

**HAS-A** nghĩa là "có một". Lớp A **có** một đối tượng của lớp B bên trong nó.

- Lớp `Lunch` có thành viên `Fruit fruit;` -> Bữa trưa có một loại trái cây.
    
- Lớp `Stack` (ngăn xếp) có thành viên `Array arr;` -> Ngăn xếp dùng mảng để lưu trữ.
    

Điều quan trọng: Lớp chứa **không kế thừa** giao diện của lớp thành phần. Nó chỉ dùng những gì cần thiết, giúp che giấu đi chi tiết triển khai bên trong.

#### Composition hỗ trợ tái sử dụng mã như thế nào?

Composition là một "bậc thầy" về tái sử dụng. Bạn không cần viết lại code của `Array`, chỉ cần khai báo một biến `Array` bên trong `Stack`.

Điều tuyệt vời là bạn có thể thay đổi "ruột" của `Stack` bất cứ lúc nào. Hôm nay bạn dùng `Array` để code ngăn xếp, ngày mai bạn muốn tối ưu bằng `LinkedList` (danh sách liên kết) thì chỉ cần thay đổi đối tượng thành viên. Giao diện bên ngoài của `Stack` (các hàm push, pop) vẫn giữ nguyên. Nhờ đó, code vừa linh hoạt, vừa dễ bảo trì, lại vừa tái sử dụng được những lớp đã được kiểm thử kỹ càng.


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

## Phần 2 – Practical Examples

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

