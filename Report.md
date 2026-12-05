# Báo cáo: Composition over Inheritance

---

> **Họ và tên:** Ngô Huy Mạnh Tùng
> **Lớp:** 25CTT2
> **MSSV:** 25120152

--- 
## Phần 1 - Khái niệm cơ bản

### 1.1. Kế thừa (Inheritance)

#### 1.1.1. Định nghĩa

Kế thừa là cơ chế cho phép một lớp mới (**lớp dẫn xuất**, _derived class_) được định nghĩa dựa trên một lớp đã có (**lớp cơ sở**, _base class_). Lớp dẫn xuất nhận lại các thuộc tính và phương thức của lớp cơ sở, đồng thời có thể bổ sung phần riêng của mình [2].
Trong C++, kế thừa được khai báo bằng cú pháp:

``` cpp
class Con : public Cha { /* ... */ };
```

Dấu `:` là điểm khác biệt cú pháp quan trọng nhất so với composition. Composition không dùng dấu `:` mà khai báo một biến thành viên có kiểu là lớp khác (sẽ nói ở mục 1.2).

Cần phân biệt ba mức truy cập khi kế thừa:

- `public`: giao diện `public` của lớp cha vẫn là `public` ở lớp con. Đây là dạng dùng phổ biến nhất, và là dạng được bàn trong toàn bộ báo cáo này.
- `protected`: giao diện `public` và `protected` của lớp cha trở thành `protected` ở lớp con.
- `private`: toàn bộ giao diện của lớp cha trở thành `private` ở lớp con.

Ngoài ra, phần `private` của lớp cơ sở vẫn tồn tại trong đối tượng lớp dẫn xuất, nhưng lớp dẫn xuất không truy cập trực tiếp được - chỉ truy cập qua các hàm `public` hoặc `protected` do lớp cơ sở cung cấp [2].

#### 1.1.2. Vấn đề kế thừa giải quyết

Mục đích phổ biến ban đầu của kế thừa là **tái sử dụng mã nguồn**, tránh lặp lại code theo nguyên lý DRY (_Don't Repeat Yourself_) [2], [3]. Tuy nhiên, về mặt thiết kế, kế thừa không chỉ để tránh viết lại code mà còn phải đảm bảo đúng quan hệ thay thế (xem mục 1.1.6 và 1.4.4) [1], [3].

Cụ thể, khi nhiều lớp có chung một tập thuộc tính và phương thức, ta có ba cách xử lý:

1. **Copy-paste** phần chung vào từng lớp. Cách này nhanh lúc viết nhưng tệ lúc bảo trì: sửa một chỗ phải nhớ sửa tất cả các bản copy, và rất dễ bỏ sót.
2. **Đặt phần chung vào một lớp cơ sở**, rồi cho các lớp kia kế thừa. Sửa một chỗ ở lớp cơ sở là đủ cho mọi lớp con.
3. **Đặt phần chung vào một lớp thành phần**, rồi cho các lớp kia chứa nó (composition). Cách này sẽ bàn ở mục 1.2.

Kế thừa chọn cách thứ hai. Nó giải quyết bài toán tái sử dụng code, nhưng đồng thời tạo ra một quan hệ chặt giữa lớp cha và lớp con. Chính quan hệ chặt này là nguồn gốc của hầu hết nhược điểm sẽ nói ở mục 1.1.5.

#### 1.1.3. Ví dụ

Xét hai lớp `Engineer` (Kỹ sư) và `Manager` (Quản lý) trong một công ty. Cả hai đều là nhân viên, đều cần:

- Thuộc tính: `name`, `role`, `base_salary`.
- Phương thức: `getName()`, `getRole()`, `getBaseSalary()`.

Nếu không có kế thừa, ta phải viết lại ba thuộc tính và ba phương thức này ở cả hai lớp. Khi công ty muốn thêm `department` (phòng ban) cho mọi nhân viên, ta phải sửa cả `Engineer` lẫn `Manager`, và bất kỳ lớp nhân viên nào khác thêm sau này.

Với kế thừa, ta đặt phần chung vào `Employee`:

``` cpp
class Employee {
public:
    Employee(std::string name, std::string role, double base_salary)
        : name_(std::move(name)), role_(std::move(role)),
          base_salary_(base_salary) {}
    virtual ~Employee() = default;
    std::string getName() const { return name_; }
    std::string getRole() const { return role_; }
    double getBaseSalary() const { return base_salary_; }
private:
    std::string name_;
    std::string role_;
    double base_salary_;
};
class Engineer : public Employee {
public:
    using Employee::Employee;  // kế thừa constructor
};
class Manager : public Employee {
public:
    using Employee::Employee;
};
```

Khi cần thêm `department`, ta chỉ sửa `Employee`. `Engineer` và `Manager` tự động có `department` mà không phải đụng vào.

Ví dụ này sẽ được dùng lại ở Phần 2, mục Ví dụ 2, khi phân tích kỹ hơn ưu và nhược điểm của thiết kế kế thừa trong bối cảnh có yêu cầu thay đổi vai trò lúc runtime.

#### 1.1.4. Ưu điểm

**Tái sử dụng mã nguồn.** Phần chung được gom về một chỗ. Code gọn hơn, và khi nhiều người cùng làm một dự án thì dễ phối hợp hơn vì mỗi người biết phần chung nằm ở đâu.

**Hỗ trợ đa hình (polymorphism).** Ta có thể coi `Engineer` hay `Manager` như một `Employee` và viết một hàm xử lý chung mà không cần biết chức vụ cụ thể:

``` cpp
void printName(const Employee& e) {
    std::cout << e.getName() << '\n';
}

std::vector<std::unique_ptr<Employee>> staff;
staff.push_back(std::make_unique<Engineer>("An", "Engineer", 1000));
staff.push_back(std::make_unique<Manager>("Binh", "Manager", 1200));

for (const auto& e : staff) {
    printName(*e);  // không cần biết là Engineer hay Manager
}
```

Trong mô hình hướng đối tượng dựa trên phân cấp lớp của C++, đa hình động qua con trỏ hoặc tham chiếu lớp cơ sở đòi hỏi cơ chế kế thừa kết hợp hàm ảo; composition đơn thuần (chỉ chứa một thành viên cụ thể) không tự tạo ra quan hệ thay thế đa hình này [2], [5]. Đây là lý do kế thừa vẫn cần thiết, dù composition có nhiều lợi thế khác.

#### 1.1.5. Nhược điểm

**Liên kết chặt và lớp cơ sở mong manh (_fragile base class_).** Lớp con phụ thuộc vào cấu trúc của lớp cha. Khi lớp cha thay đổi - thêm thuộc tính, đổi kiểu trả về, đổi thứ tự gọi hàm - lớp con có thể sai theo dù không ai sửa lớp con [1].

Ví dụ cụ thể: nếu `Employee` đổi `getRole()` từ trả về `std::string` sang `std::string_view`, mọi lớp con gọi `getRole()` theo cách cũ có thể không biên dịch được. Nếu `Employee` đổi thứ tự khởi tạo các thành viên, constructor của lớp con có thể chạy sai. Những lỗi này khó phát hiện vì chúng ở xa chỗ sửa.

**Kế thừa hình thoi (_diamond inheritance_).** Xét cây sau:

```mermaid
classDiagram
    class A
    class B
    class C
    class D
    A <|-- B
    A <|-- C
    B <|-- D
    C <|-- D
```

B và C cùng kế thừa A, D kế thừa cả B lẫn C. Trong C++, D chứa **hai bản sao riêng biệt của A**, một qua B và một qua C. Hai hệ quả:

- Nếu D gọi một hàm khai báo ở A, trình biên dịch không biết gọi qua bản nào nên báo lỗi mơ hồ (_ambiguous_).
- Nếu A có dữ liệu thành viên, D mang hai bản dữ liệu đó. Hai bản có thể bị cập nhật lệch nhau, gây lỗi khó tìm.

Java tránh vấn đề này bằng cách **không cho đa kế thừa lớp** (nhưng vẫn cho `implements` nhiều interface, vì interface không có dữ liệu thành viên). C++ cho phép đa kế thừa nhưng phải dùng **kế thừa ảo** (_virtual inheritance_) để chỉ giữ một bản A duy nhất [2], [4].

**Thiếu linh hoạt.** Lớp con phải nhận toàn bộ cấu trúc của lớp cha, kể cả phần nó không dùng. Quan hệ cha-con được cố định từ lúc biên dịch, không đổi được lúc chạy. Nếu cần thay đổi hành vi của một đối tượng khi chương trình đang chạy, kế thừa không làm được.

**Dễ bị lạm dụng.** Vì kế thừa là cơ chế đầu tiên được dạy trong OOP, nhiều người dùng nó cho mọi quan hệ "hơi giống nhau". Kết quả là cây lớp sâu, rối, khó đọc, khó bảo trì. Vi phạm LSP (nói ở mục 1.1.6) thường xảy ra theo cách này [1], [3], [4].

#### 1.1.6. Quan hệ IS-A và nguyên lý thay thế Liskov

Mục này đặt ra tiêu chí để quyết định **khi nào kế thừa là đúng**. Hai tiêu chí này sẽ được dùng lại ở Phần 2 và Phần 3.

#### IS-A: điều kiện cần

Lớp A có quan hệ **IS-A** với lớp B khi A là một trường hợp cụ thể của B. Ví dụ `Engineer` là một `Employee`, `Banana` là một `Fruit`. Nếu không có quan hệ này, không nên dùng kế thừa.

Nhưng IS-A mới là **điều kiện cần**, chưa đủ. Có những trường hợp bề ngoài giống IS-A nhưng kế thừa vẫn sai. Đó là lý do cần tiêu chí mạnh hơn.

#### LSP: điều kiện đủ

**Nguyên lý thay thế Liskov** (Liskov Substitution Principle - LSP), do Barbara Liskov đề xuất năm 1987 (công bố năm 1988), phát biểu gọn như sau:

> Nếu `S` là lớp con của `T`, thì ở bất kỳ chỗ nào chương trình đang dùng đối tượng `T`, ta có thể thay bằng đối tượng `S` mà không làm sai lệch hành vi mong đợi.

Nói cách khác, lớp con phải **thay thế được** lớp cha, không chỉ **giống** lớp cha [1], [3], [5].

LSP mạnh hơn IS-A ở chỗ nó không chỉ hỏi "S có phải là T không" mà còn hỏi "S có giữ đúng **hợp đồng** của T không". Hợp đồng gồm ba phần:

- **Kiểu trả về** không được đổi thành kiểu không tương thích.
- **Điều kiện tiên quyết** (_precondition_) không được làm chặt hơn: lớp con không được đòi hỏi đầu vào khắt khe hơn lớp cha.
- **Điều kiện hậu** (_postcondition_) không được làm lỏng hơn: lớp con không được trả về kết quả yếu hơn lớp cha cam kết.

Một lớp con có thể vượt qua câu hỏi IS-A nhưng vẫn vi phạm LSP nếu nó phá vỡ hợp đồng. Đây là lý do LSP quan trọng hơn IS-A.

#### Ba ví dụ, xếp theo mức độ dễ nhầm

**Đúng cả IS-A và LSP.** `Banana` là một loại `Fruit`. Nó có cân nặng, calo như mọi loại trái cây, và dùng được ở mọi chỗ cần `Fruit` mà không phá hợp đồng. `Banana` có thể có thêm thuộc tính riêng (chỉ số vỏ chuối), nhưng không làm thay đổi hành vi mà `Fruit` đã cam kết.

**Sai IS-A, sai LSP.** `Lunch` (bữa trưa) chứa một `Fruit`, nhưng bữa trưa không phải là trái cây. Cho `Lunch` kế thừa `Fruit` thì `Lunch` phải có `calories()`, `ripeness()` - những thứ vô nghĩa với một bữa ăn. `Lunch` không thay thế được `Fruit` ở bất kỳ chỗ nào, nên vi phạm cả IS-A lẫn LSP.

**Đúng IS-A nhưng sai LSP (dễ nhầm nhất).** `Circle` có một `Point` làm tâm và bán kính `r`. Về kỹ thuật có thể cho `Circle` kế thừa `Point`, vì hình tròn "có vẻ" là một điểm có thêm bán kính. Nhưng:

- Nếu `Point` có `setX()`, `setY()`, `Circle` thừa hưởng hai hàm này và có thể bị dịch tâm mà không cập nhật bán kính.
- Một hàm `void move(Point& p, double dx)` nhận `Point&` sẽ dịch tâm hình tròn thay vì dịch cả hình. Về mặt hình học, đây là sai ngữ nghĩa: hình tròn không "di chuyển" theo cách của một điểm.

`Circle` không thay thế được `Point` ở mọi nơi, nên vi phạm LSP. Đây là lý do `Circle` phải **có** một `Point` (composition), không phải **là** một `Point` (kế thừa).

#### Kết luận

Trước khi viết `class Con : public Cha`, cần kiểm tra hai điều:

1. **IS-A:** Con có phải là Cha không?
2. **LSP:** Con có thay thế được Cha ở mọi nơi không?

Chỉ khi cả hai đúng thì kế thừa mới hợp lý [1], [3], [4]. Nếu không, composition là lựa chọn ít rủi ro hơn. Tiêu chí này sẽ được dùng lại ở Phần 2 (khi đánh giá thiết kế kế thừa trong ba ví dụ) và Phần 3 (khi phân tích ví dụ `ShortcutToFolder : public Folder`).

---

### 1.2. Thành phần (Composition)

#### 1.2.1. Định nghĩa

Composition là cách thiết kế trong đó một lớp **sở hữu** một đối tượng của lớp khác như thành viên dữ liệu, để dùng lại chức năng của đối tượng đó [2].

Trong C++, composition được khai báo bằng cách thêm một biến thành viên có kiểu là lớp khác:

``` cpp
class Engine {
public:
    void start() { /* ... */ }
};

class Car {
public:
    void start() { engine_.start(); }

private:
    Engine engine_;   // Car HAS-A Engine
};
```

Không có dấu `:` như kế thừa. Đây là điểm khác biệt cú pháp cơ bản nhất: kế thừa khai báo quan hệ ở **dòng khai báo lớp** (`class Car : public Vehicle`), còn composition khai báo quan hệ ở **phần thân lớp** (một biến thành viên).

Về mặt ngữ nghĩa, `Car` **có một** `Engine`. `Car` không phải là `Engine`. Đây là điểm đối lập trực tiếp với IS-A của kế thừa đã bàn ở mục 1.1.6.

#### 1.2.2. Composition khác kế thừa ở đâu

Sau khi đã đọc 1.1, câu hỏi tự nhiên là: hai cách khác nhau ở đâu, và khi nào dùng cách nào. Có ba khác biệt cốt lõi.

**Bản chất quan hệ.**

- Kế thừa: **IS-A**. `Engineer` là một `Employee`. `Banana` là một `Fruit`.
- Composition: **HAS-A**. `Car` có một `Engine`. `Player` có một `InputHandler`.
 
**Mức độ ràng buộc.**

- Kế thừa: lớp con nhận **toàn bộ** giao diện `public` và `protected` của lớp cha. Không thể chọn nhận một phần. Nếu lớp cha có 20 hàm, lớp con mang cả 20, kể cả hàm không dùng.
- Composition: lớp chứa chỉ gọi **những hàm nó cần** từ đối tượng thành phần. Phần còn lại của thành phần bị che giấu hoàn toàn.

**Khả năng thay đổi lúc chạy.**

- Kế thừa: quan hệ cha-con cố định từ lúc biên dịch. `Engineer` mãi là `Employee`, không thể "trở thành" lớp khác lúc chạy.
- Composition: nếu thành phần được giữ qua con trỏ tới giao diện, có thể thay bằng thành phần khác cùng giao diện lúc chạy.

Điểm thứ ba là lợi thế lớn nhất của composition, và cũng là điểm kế thừa không làm được. Ví dụ:

``` cpp
#include <memory>

class InputHandler {
public:
    virtual ~InputHandler() = default;
    virtual bool shootPressed() const = 0;
};

class KeyboardInput : public InputHandler { /* ... */ };
class ControllerInput : public InputHandler { /* ... */ };

class Player {
public:
    void setInput(std::unique_ptr<InputHandler> input) {
        input_ = std::move(input);
    }

private:
    std::unique_ptr<InputHandler> input_;
};
```

`Player` có thể đổi từ bàn phím sang tay cầm lúc chạy bằng `setInput()`. Với kế thừa, `KeyboardPlayer` không thể "trở thành" `ControllerPlayer` mà không tạo đối tượng mới và mất toàn bộ trạng thái.

Lưu ý quan trọng: trong ví dụ này, `KeyboardInput` và `ControllerInput` **vẫn kế thừa** `InputHandler`. Composition và kế thừa **không loại trừ nhau**. Nguyên lý "Composition over Inheritance" không nói bỏ kế thừa, mà nói ưu tiên composition khi chỉ cần tái sử dụng code. Sẽ nói kỹ ở mục 1.4.
#### 1.2.3. Quan hệ HAS-A

HAS-A là quan hệ mà composition mô hình hóa. Lớp A có quan hệ HAS-A với lớp B khi A sở hữu B như một thành viên dữ liệu [2].

Trong C++, HAS-A có hai dạng, khác nhau ở **vòng đời** của thành phần:

**Composition (chặt).** Thành phần sống chết cùng lớp chứa. `Car` chứa `Engine` by value: `Engine engine_;`. `Engine` bị hủy khi `Car` bị hủy. Lớp chứa chịu trách nhiệm hoàn toàn về vòng đời của thành phần.

**Aggregation (lỏng).** Lớp chứa chỉ giữ tham chiếu hoặc con trỏ. Thành phần có thể tồn tại độc lập. Ví dụ `Team` chứa `Player*`: xóa `Team` không xóa `Player`. Lớp chứa **không** chịu trách nhiệm về vòng đời của thành phần.

Cả hai đều là HAS-A và đều tránh được các vấn đề của kế thừa. Sự khác biệt nằm ở ai quản lý bộ nhớ. Trong báo cáo này, "composition" được dùng theo nghĩa rộng (bao gồm cả hai dạng), trừ khi nói rõ "composition chặt". Khi cần phân biệt, tôi sẽ ghi rõ.

Sự khác biệt này sẽ xuất hiện lại ở Phần 2, ví dụ File System: `Disk` sở hữu `std::vector<FSItem*>` (composition chặt - `Disk` chịu trách nhiệm xóa các item), còn `Shortcut` giữ `const FSItem* source_` (aggregation - `Shortcut` không sở hữu source).

#### 1.2.4. Ví dụ

Xét một game bóng đá như FC Online. Lớp `Player` cần đọc tín hiệu điều khiển từ bàn phím hoặc tay cầm. Hàm `shoot()` (sút bóng) là logic chung, không phụ thuộc thiết bị.

**Thiết kế kế thừa (sai).** Tạo `KeyboardPlayer : public Player` và `ControllerPlayer : public Player`, mỗi lớp override `handleInput()`. Vấn đề:

- Không thể đổi thiết bị giữa trận mà không tạo lại đối tượng, mất trạng thái cầu thủ (vị trí, stamina, thẻ phạt).
- Thêm thiết bị mới (ví dụ `TouchInput`) phải tạo thêm một lớp con của `Player`.
- Logic `shoot()` nằm trong `Player`, nhưng logic xử lý input bị phân tán ở các lớp con.

**Thiết kế composition (đúng).** `Player` chứa một `InputHandler`, và `InputHandler` là giao diện có nhiều cài đặt:

```cpp
#include <iostream>
#include <memory>

class InputHandler {
public:
    virtual ~InputHandler() = default;
    virtual bool shootPressed() const = 0;
};

class KeyboardInput : public InputHandler {
public:
    bool shootPressed() const override {
        return /* phím Space đang nhấn */;
    }
};

class ControllerInput : public InputHandler {
public:
    bool shootPressed() const override {
        return /* nút X đang nhấn */;
    }
};

class Player {
public:
    explicit Player(std::unique_ptr<InputHandler> input)
        : input_(std::move(input)) {}

    void setInput(std::unique_ptr<InputHandler> input) {
        input_ = std::move(input);
    }

    void update() {
        if (input_->shootPressed()) shoot();
    }

private:
    void shoot() { std::cout << "Shoot!\n"; }
    std::unique_ptr<InputHandler> input_;
};
```

Sử dụng:

``` cpp
Player p(std::make_unique<KeyboardInput>());
p.update();  // đọc từ bàn phím

p.setInput(std::make_unique<ControllerInput>());
p.update();  // đọc từ tay cầm, trạng thái cầu thủ giữ nguyên
```

Lưu ý: `KeyboardInput` và `ControllerInput` **vẫn kế thừa** `InputHandler`. Điều này đúng và cần thiết, vì cần đa hình để `Player` có thể giữ con trỏ tới giao diện chung. Composition và kế thừa cùng tồn tại trong một thiết kế.

Ví dụ này sẽ được dùng lại ở Phần 2 (Ví dụ 3, khi so sánh với thiết kế Note) và Phần 4 (khi phân tích Strategy pattern).

#### 1.2.5. Composition hỗ trợ tái sử dụng mã như thế nào

Có hai cơ chế chính.

**Tái sử dụng qua ủy quyền (delegation).** Lớp chứa gọi phương thức của thành phần thay vì tự cài đặt. Ví dụ `Car::start()` gọi `engine_.start()`. Logic `start()` của động cơ được viết một lần trong `Engine`, dùng lại ở mọi lớp chứa động cơ (xe hơi, xe tải, máy phát điện). Không cần copy-paste, không cần kế thừa.

**Tái sử dụng qua hoán đổi thành phần.** Cùng một lớp chứa có thể dùng các thành phần khác nhau miễn là chúng cùng giao diện. Ví dụ `Player` dùng được cả `KeyboardInput` và `ControllerInput`. Logic `update()` và `shoot()` viết một lần trong `Player`, dùng cho mọi loại thiết bị.

Điểm thứ hai là thứ kế thừa **không** làm được. Với kế thừa, muốn đổi hành vi phải tạo lớp con mới, và lớp con đó gắn cố định với một hành vi từ lúc khởi tạo. Với composition, chỉ cần thay đối tượng thành phần lúc chạy.

Tuy nhiên, composition không miễn phí. Mỗi lần ủy quyền là một lời gọi hàm thêm, có thể qua con trỏ và bảng hàm ảo. Với hệ thống lớn, số lớp và số file tăng lên đáng kể. Phần 4 sẽ phân tích kỹ trade-off này.

#### 1.2.6. Ưu điểm

**Linh hoạt lúc chạy.** Có thể thay thành phần bằng đối tượng khác cùng giao diện mà không sửa lớp chứa. Đây là thứ kế thừa không làm được.

**Ít ràng buộc hơn kế thừa.** Lớp chứa chỉ phụ thuộc vào giao diện của thành phần, không phụ thuộc vào cấu trúc bên trong. Sửa thành phần ít ảnh hưởng lớp chứa. Đối lập với fragile base class của kế thừa (mục 1.1.5).

**Dễ kiểm thử.** Có thể thay thành phần thật bằng đối tượng giả (mock) để test lớp chứa độc lập. Ví dụ test `Player::update()` bằng cách tạo `FakeInput` luôn trả về `true` hoặc `false`, không cần môi trường đồ họa.

**Tránh bùng nổ lớp con.** Với N tính năng độc lập, kế thừa cần $2^N - 1$ lớp con, composition chỉ cần N lớp cài đặt + 1 lớp chứa. Phân tích chi tiết ở Phần 3.

#### 1.2.7. Nhược điểm

**Thêm lớp gián tiếp.** Mỗi lời gọi qua thành phần là một lời gọi hàm thêm, có thể qua con trỏ và bảng hàm ảo. Trong code thông thường không đáng kể, nhưng trong vòng lặp nóng hoặc hệ thống nhúng có thể là vấn đề.

**Quản lý vòng đời phức tạp hơn.** Khi thành phần giữ qua con trỏ, phải quản lý bộ nhớ (smart pointer, ownership, kiểm tra `nullptr`). Kế thừa không có vấn đề này vì đối tượng là một khối liền.

**Nhiều interface và boilerplate hơn.** Composition thường đi kèm với việc tách interface, tạo nhiều file và lớp hơn. Với bài toán nhỏ, đây là over-engineering. Ví dụ Employee ở Phần 2: nếu chỉ có 2 vai trò cố định, tách `WorkRole` thành interface riêng là không cần thiết.

**Logic phối hợp ngầm định.** Khi lớp chứa có nhiều thành phần, thứ tự gọi và tương tác giữa chúng nằm trong code lớp chứa, không được mã hóa trong cấu trúc lớp như kế thừa. Điều này làm code khó suy luận hơn khi có nhiều thành phần tương tác với nhau.

Chi tiết các trade-off này sẽ được phân tích ở Phần 4, khi so sánh trực tiếp với kế thừa.

---

### 1.3. So sánh Composition và Inheritance

| Tiêu chí             | Kế thừa (Inheritance)                                                                                                                                                                                                                      | Thành phần (Composition)                                                                                                                                                                                                                    |
| -------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Tái sử dụng mã**   | Lớp con nhận **toàn bộ** thuộc tính và phương thức của lớp cha, kể cả phần không dùng. Tiện ở chỗ không phải viết lại, nhưng kéo theo cả phần thừa và làm lớp con phụ thuộc vào những thứ nó không cần [2].                                | Lớp chứa chỉ gọi **những hàm cần dùng** từ đối tượng thành phần. Phần còn lại của thành phần bị che giấu hoàn toàn, nên lớp chứa không phụ thuộc vào những thứ nó không dùng [2].                                                           |
| **Độ gắn kết**       | **Chặt.** Lớp con phụ thuộc vào cấu trúc bên trong của lớp cha: thuộc tính `protected`, thứ tự khởi tạo, kiểu trả về của hàm. Sửa lớp cha có thể làm lớp con sai theo dù không ai sửa lớp con - đây là fragile base class (mục 1.1.5) [1]. | **Lỏng.** Lớp chứa chỉ phụ thuộc vào giao diện của thành phần, không cần biết bên trong thành phần được cài đặt thế nào. Sửa phần cài đặt của thành phần không ảnh hưởng lớp chứa, miễn giao diện giữ nguyên [3].                           |
| **Tính linh hoạt**   | **Thấp.** Quan hệ cha-con được cố định từ lúc biên dịch. `Engineer` mãi là `Employee`. Muốn đổi hành vi phải tạo đối tượng thuộc lớp con khác, và mất trạng thái của đối tượng cũ [1], [4].                                                | **Cao.** Nếu thành phần được giữ qua con trỏ tới giao diện, có thể thay bằng thành phần khác cùng giao diện lúc chạy mà không đổi lớp chứa. Ví dụ `Player` đổi từ `KeyboardInput` sang `ControllerInput` bằng `setInput()` (mục 1.2.4) [3]. |
| **Khả năng mở rộng** | **Theo chiều dọc.** Thêm biến thể là thêm lớp con. Với N tính năng độc lập, số lớp con cần tạo là $2^N - 1$, dẫn đến bùng nổ lớp con (mục 1.1.5, và phân tích chi tiết ở Phần 3, mục 3.2) [3]. | **Theo chiều ngang.** Thêm hoặc thay thành phần mà không sửa code cũ. Mỗi tính năng là một lớp độc lập, thêm tính năng mới không ảnh hưởng tính năng cũ [3], [5]. |
| **Khả năng bảo trì** | **Khó hơn khi cây sâu.** Cây kế thừa càng sâu càng khó sửa. Lỗi ở lớp cha có thể lan xuống nhiều lớp con, và phải test lại toàn bộ nhánh con dù chỉ sửa một dòng ở lớp cha (mục 1.1.5) [1].                                                | **Dễ hơn khi các lớp tách rời.** Sửa một thành phần ít ảnh hưởng đến lớp chứa, vì lớp chứa chỉ phụ thuộc vào giao diện. Tuy nhiên, nếu giao diện của thành phần thay đổi, mọi lớp chứa dùng giao diện đó đều phải sửa (mục 1.2.7) [3].      |
| **Kiểm thử**         | **Khó cô lập.** Muốn test lớp con, thường phải kéo theo cả lớp cha và môi trường của nó. Nếu lớp cha có phụ thuộc (file, network, database), test lớp con cũng phải dựng các phụ thuộc đó [3].                                             | **Dễ cô lập.** Có thể thay thành phần thật bằng đối tượng giả (mock) để test lớp chứa độc lập. Ví dụ test `Player::update()` bằng `FakeInput` luôn trả về `true` hoặc `false`, không cần môi trường đồ họa (mục 1.2.4) [3], [5].            |

---

### 1.4. Nguyên lý "Composition over Inheritance"

#### 1.4.1. Nguyên lý này nghĩa là gì

Nguyên lý "Composition over Inheritance" khuyên **ưu tiên composition hơn kế thừa** khi thiết kế chương trình hướng đối tượng.

Sutter và Alexandrescu đặt nguyên lý này thành **Item 34** trong cuốn _C++ Coding Standards_, với tựa đề _"Prefer composition to inheritance"_ [1]. Cách diễn đạt "prefer... to..." (ưu tiên cái này hơn cái kia) quan trọng: nguyên lý không nói "dùng composition thay cho kế thừa", mà nói "khi có lựa chọn, nghĩ đến composition trước".

Cụ thể, khi đứng trước một bài toán thiết kế, trình tự nên là:

1. **Hỏi trước tiên:** Có cần kế thừa không? Quan hệ có phải IS-A thật sự, và có giữ được LSP không (mục 1.1.6)?
2. **Nếu không chắc:** Dùng composition. Nó ít ràng buộc hơn, dễ sửa hơn, dễ test hơn (mục 1.3).
3. **Chỉ dùng kế thừa khi:** Cần đa hình động qua con trỏ lớp cơ sở, hoặc khi lớp cơ sở được thiết kế rõ ràng để làm lớp cơ sở (mục 1.1.4).

Nguyên lý này không phải luật bắt buộc. Nó là **lời khuyên chiến lược**: trong đa số trường hợp, composition là lựa chọn ít rủi ro hơn. Khi rơi vào trường hợp ngoại lệ, kế thừa vẫn là công cụ đúng.

#### 1.4.2. Tại sao nên ưu tiên composition

Có ba lý do, mỗi lý do đã được phân tích ở các mục trước.

**Thứ nhất, kế thừa tạo ra quan hệ chặt, khó sửa về sau.**

Khi viết `class Con : public Cha`, ta như đã ký một "khế ước" dài hạn: Con phải chấp nhận **toàn bộ** giao diện của Cha. Nếu Cha đổi cấu trúc, đổi kiểu trả về, đổi thứ tự khởi tạo, Con có thể sai theo - dù không ai sửa Con. Đây là fragile base class (mục 1.1.5) [1].

Composition ràng buộc ít hơn: lớp chứa chỉ phụ thuộc vào **giao diện** của thành phần, không phụ thuộc vào phần cài đặt bên trong. Sửa phần cài đặt không ảnh hưởng lớp chứa, miễn giao diện giữ nguyên [3].

**Thứ hai, composition cho phép thay đổi hành vi lúc chạy, kế thừa thì không.**

Với kế thừa, quan hệ cha-con cố định từ lúc biên dịch. `Engineer` mãi là `Employee`, không thể "trở thành" lớp khác mà không tạo đối tượng mới. Muốn đổi hành vi giữa trận (ví dụ trong game bóng đá, đổi từ bàn phím sang tay cầm), phải hủy đối tượng cũ và tạo đối tượng mới - mất toàn bộ trạng thái (vị trí cầu thủ, stamina, thẻ phạt).

Với composition, nếu thành phần được giữ qua con trỏ tới giao diện (như `unique_ptr<InputHandler>` ở mục 1.2.4), có thể thay bằng thành phần khác cùng giao diện lúc chạy. Trạng thái lớp chứa giữ nguyên.

**Thứ ba, composition tránh bùng nổ lớp con khi có nhiều tính năng độc lập.**

Với N tính năng độc lập, kế thừa cần $2^N - 1$ lớp con (mỗi tổ hợp là một lớp). Composition chỉ cần N lớp cài đặt + 1 lớp chứa. Ví dụ Note ở Phần 3: với 3 tính năng (mã hóa, nhắc nhở, chia sẻ), kế thừa cần 7 lớp con, composition chỉ cần 4 lớp (1 Note + 3 cài đặt). Thêm tính năng thứ tư, kế thừa cần thêm 8 lớp, composition chỉ cần thêm 1.

Ba lý do này giải thích vì sao composition được khuyên dùng **mặc định**. Nhưng "mặc định" không có nghĩa "luôn luôn". Mục 1.4.4 sẽ nói khi nào kế thừa vẫn là lựa chọn đúng.

#### 1.4.3. Nguyên lý này ngăn chặn những vấn đề gì

Nguyên lý "Composition over Inheritance" nhắm vào bốn vấn đề cụ thể, tất cả đều đã được phân tích ở các mục trước.

**Một, lạm dụng kế thừa cho quan hệ không phải IS-A.**

Đây là lỗi phổ biến nhất. Thấy hai lớp "hơi giống nhau" là cho kế thừa, dù quan hệ thật sự là HAS-A. Ví dụ `Lunch : public Fruit` (bữa trưa kế thừa trái cây) chỉ vì `Lunch` chứa `Fruit`. Kết quả là `Lunch` mang theo `calories()`, `ripeness()` - những thứ vô nghĩa với một bữa ăn, và vi phạm LSP (mục 1.1.6) [2], [3].

Composition giải quyết vấn đề này bằng cách cho `Lunch` **chứa** `Fruit`, không phải **là** `Fruit`. `Lunch` chỉ gọi những hàm nó cần từ `Fruit`, không thừa hưởng những hàm không dùng.

**Hai, cây phân cấp quá sâu.**

Cây kế thừa càng sâu, lớp con càng phải "gánh" nhiều giả định từ mọi lớp tổ tiên. Muốn hiểu `ShortcutToFolder` (Phần 3, mục 3.1.1), phải lần ngược qua `Folder`, `ContainerItem`, rồi `FSItem`. Sửa `FSItem::getSize()`, mọi lớp con đều bị ảnh hưởng dù thay đổi không liên quan đến một số lớp [3], [5].

Composition làm phẳng cấu trúc. Mỗi lớp chứa chỉ phụ thuộc vào giao diện của thành phần, không phụ thuộc vào cả cây tổ tiên. Muốn hiểu `Player` (mục 1.2.4), chỉ cần đọc `Player` và giao diện `InputHandler`, không cần lần ngược qua nhiều tầng.

**Ba, phụ thuộc chặt giữa lớp cha và lớp con.**

Đây là fragile base class (mục 1.1.5). Chỉ sửa một dòng ở lớp tổ tiên có thể làm hỏng cả nhóm lớp con bên dưới. Ví dụ nếu `ContainerItem::getSize()` (Phần 3, mục 3.1.2) được sửa để chỉ tính file và bỏ qua folder, thì `Disk::getFreeSpace()` cũng âm thầm đổi hành vi, dù `Disk` không được sửa [1].

Composition giới hạn ảnh hưởng trong phạm vi giao diện. Sửa phần cài đặt của `InputHandler` không ảnh hưởng `Player`, miễn giao diện `shootPressed()` không đổi.

**Bốn, không thể thay đổi hành vi lúc chạy.**

Đã nói ở 1.4.2. Đây là vấn đề mà chỉ composition giải quyết được, không phải kế thừa.

### 1.4.4. Có phải kế thừa không bao giờ nên dùng

**Không.** Nguyên lý "Composition over Inheritance" không nói kế thừa là sai. Nó nói composition là **mặc định**, và kế thừa là **ngoại lệ có lý do**.

Cũng trong _C++ Coding Standards_, **Item 37** nhấn mạnh: nên kế thừa để **được tái sử dụng** (_to be reused_), chứ không phải chỉ để **tái sử dụng code** [1]. Sự khác biệt quan trọng:

- Kế thừa để **tái sử dụng code**: mục đích là không phải viết lại phần chung. Đây là lý do **sai** để dùng kế thừa - composition làm việc này tốt hơn, ít ràng buộc hơn.
- Kế thừa để **được tái sử dụng**: mục đích là cho phép code khác dùng lớp con thay cho lớp cha (đa hình). Đây là lý do **đúng** - composition không làm được việc này.

Kế thừa vẫn là lựa chọn đúng trong bốn tình huống.

**Một, cần đa hình động qua con trỏ lớp cơ sở.**

Đây là việc duy nhất composition **không** làm được. Ví dụ có danh sách `std::vector<std::unique_ptr<Employee>>` và muốn gọi `getSalary()` mà không cần biết đó là `Engineer` hay `Manager`. Lúc này kế thừa kết hợp hàm ảo là bắt buộc [2], [5]. Composition không thay thế được `Employee` ở đây, vì `Engineer` và `Manager` cần cùng giao diện để nằm chung trong một danh sách.

**Hai, quan hệ IS-A thật sự đúng và LSP được giữ.**

`Engineer` là `Employee`, và mọi chỗ dùng `Employee` đều dùng được `Engineer` mà không phá hợp đồng. Không có lý do gì để chuyển sang composition trong trường hợp này - kế thừa ngắn hơn, ít lớp hơn, và không mất gì [1], [4].

**Ba, lớp cơ sở được thiết kế để làm lớp cơ sở.**

Sutter và Alexandrescu nhấn mạnh ở **Item 35** của _C++ Coding Standards_ [1] rằng không nên kế thừa từ các lớp không được thiết kế để làm lớp cơ sở (như `std::string` hay các lớp giá trị). Một lớp cơ sở tốt phải:

- Có destructor ảo `public` nếu cho phép hủy đa hình qua con trỏ lớp cơ sở (hoặc `protected` và không ảo nếu không cho phép), như Meyers nêu ở **Item 7** của _Effective C++_ [4] và **Item 50** của _C++ Coding Standards_ [1].
- Mô tả rõ hợp đồng và kỳ vọng (precondition, postcondition) để lớp con mở rộng đúng chuẩn LSP [3].
- Hạn chế dữ liệu `protected` nếu không cần, để tránh lớp con phụ thuộc vào cấu trúc bên trong (**Item 22** của _Effective C++_ [4], **C.133** và **NR.7** trong [5]).

Nếu lớp cơ sở thỏa các điều kiện này, kế thừa an toàn hơn nhiều so với trường hợp lớp cơ sở được viết cho mục đích khác rồi bị đem ra kế thừa.

**Bốn, dùng Template Method pattern.**

Đây là pattern trong đó lớp cơ sở định nghĩa khung thuật toán, lớp con điền phần cụ thể vào. Ví dụ lớp `Report` có hàm `generate()` gọi `fetchData()`, `format()`, `save()`, trong đó ba hàm sau là `virtual`. Lớp con `PDFReport` override `format()` và `save()`. Composition không thay thế được pattern này, vì composition không có cơ chế "lớp con điền vào chỗ trống". Template Method là trường hợp kế thừa được **thiết kế để mở rộng**, không phải để tái sử dụng code [3], [4].

Ngoài bốn tình huống trên, còn một trường hợp thực tế: **code cũ đang chạy đúng bằng kế thừa**. Refactor sang composition chỉ để "theo nguyên lý" thường không đáng. Nguyên lý là để hướng dẫn thiết kế mới, không phải để bắt người ta đập đi làm lại code cũ.

### 1.4.5. Chuyển sang Phần 2

Nguyên lý "Composition over Inheritance" không phải lệnh cấm. Nó là lời khuyên có điều kiện, và các điều kiện đã được nêu ở 1.4.2 và 1.4.4.

Phần 2 sẽ áp dụng nguyên lý này vào ba ví dụ cụ thể ở ba lĩnh vực khác nhau:

1. **Hệ thống tập tin (File System)** - ví dụ về `Shortcut` và `Folder`, nơi kế thừa vi phạm LSP và composition giải quyết được.
2. **Quản lý nhân viên (Employee Management)** - ví dụ về đổi vai trò lúc chạy, nơi kế thừa đơn giản nhưng không đủ linh hoạt.
3. **Ứng dụng ghi chú (Note-taking)** - ví dụ về bùng nổ lớp con khi có nhiều tính năng độc lập.

Mỗi ví dụ sẽ theo cùng một cấu trúc: mô tả bài toán, trình bày thiết kế kế thừa, chỉ ra hạn chế (dùng tiêu chí IS-A và LSP từ mục 1.1.6), trình bày thiết kế composition, rồi so sánh hai thiết kế.

Phần 3 sẽ phân tích sâu hơn các kiểu thất bại khi kế thừa bị lạm dụng, dùng lại Ví dụ 3 (Note) làm ví dụ refactor chi tiết. Phần 4 sẽ quay lại cân bằng: composition không phải lúc nào cũng tốt hơn, và có những trường hợp kế thừa vẫn là lựa chọn đúng.

---

## Phần 2 - Ví dụ thực tế

### Ví dụ 1: Hệ thống quản lý tập tin (File System)

#### 1. Vấn đề giải quyết

Trong hệ thống quản lý tập tin (File System), chúng ta cần mô hình hóa các thành phần cơ bản gồm: ổ đĩa (`Disk`), thư mục (`Folder`), tập tin (`File`) và lối tắt (`Shortcut`). Một ổ đĩa có thể chứa nhiều thư mục, tập tin hoặc lối tắt; một thư mục lại có thể chứa các thư mục con, tập tin và lối tắt khác tạo thành cấu trúc cây phân cấp. Toàn bộ hệ thống được quản lý bởi lớp `FS`.

**Yêu cầu mở rộng trong tương lai:**

- Bổ sung thêm các loại đối tượng mới như `CompressedFolder` (thư mục nén) hoặc `CloudSyncFolder` (thư mục đồng bộ đám mây) có thể chứa bất kỳ thành phần nào bên trong.
- Hỗ trợ tính năng **Shortcut** trỏ tới bất kỳ `FSItem` nào (`File`, `Folder`, `Disk`, hoặc thậm chí `nullptr` khi target bị xóa) mà không làm thay đổi cấu trúc cây của đối tượng gốc.

#### 2. Thiết kế dựa trên kế thừa

Nếu thiết kế thuần túy dựa trên kế thừa sâu (deep inheritance) để tái sử dụng khả năng chứa danh sách phần tử và quản lý thuộc tính chung, ta có thể tạo một cây kế thừa nhiều tầng: `FSItem` -> `ContainerItem` (chứa `listItem`) -> `Folder` và `Disk`; hoặc cố gắng cho `Shortcut` kế thừa từ `File` để tận dụng kích thước nhỏ, hay kế thừa từ `Folder` nếu trỏ tới thư mục.

```mermaid
classDiagram
    class FSItem {
        <<abstract>>
        -name_: string
        +getName() string
        +getSize()* int
        +print(os, indent)* void
    }
    class ContainerItem {
        <<abstract>>
        -listItem: vector~FSItem*~
        +addItem(item: FSItem*) void
        +getSize() int
    }
    class File {
        -size_: int
        -type_: string
        +getSize() int
        +getType() string
    }
    class Folder {
        +print(os, indent) void
    }
    class Disk {
        -capacity_: int
        +getCapacity() int
        +getFreeSpace() int
    }
    class ShortcutToFile
    class ShortcutToFolder

    FSItem <|-- ContainerItem
    FSItem <|-- File
    ContainerItem <|-- Folder
    ContainerItem <|-- Disk
    File <|-- ShortcutToFile
    Folder <|-- ShortcutToFolder
```

#### 3. Hạn chế và vấn đề tiềm ẩn

- **Vi phạm nguyên lý IS-A và LSP (Liskov Substitution Principle):** Một `Shortcut` trỏ tới `Folder` **không phải là** một `Folder` (`Shortcut` không chứa `listItem`, kích thước luôn cố định `1 KB` thay vì tổng kích thước thư mục đích) [1], [3]. Nếu cho `Shortcut` kế thừa `Folder` hoặc `File`, các phương thức như `addItem()` hoặc `getType()` sẽ trở nên vô nghĩa hoặc gây sai lệch hành vi.
- **Bùng nổ lớp con (Subclass Explosion):** Khi cần thêm `ShortcutToFile`, `ShortcutToFolder`, `ShortcutToDisk`, hoặc kết hợp `ReadOnlyFolder`, `CompressedFolder`, số lượng lớp con tăng theo cấp số nhân [3].
- **Khớp nối chặt (Tight Coupling) với lớp cha:** Nếu `ContainerItem` thay đổi cách lưu trữ hoặc tính `getSize()`, cả `Folder` và `Disk` đều bị ảnh hưởng trực tiếp dù `Disk` còn có logic `capacity_` và `getFreeSpace()` riêng [1].

#### 4. Thiết kế dựa trên Composition

Thay vì dùng kế thừa đa tầng để tái sử dụng hành vi chứa phần tử, thiết kế thực tế trong `src/Example1_FileSystem` kết hợp **giao diện trừu tượng chung `FSItem` (mẫu Composite)** [6] với **Composition (`HAS-A`)**:

- `FS` **sở hữu (`HAS-A`)** danh sách `std::vector<Disk*> listDisk`.
- `Disk` **sở hữu (`HAS-A`)** danh sách `std::vector<FSItem*> listItem` (chứa các `Folder`, `File`, `Shortcut`).
- `Folder` **sở hữu (`HAS-A`)** danh sách `std::vector<FSItem*> listItem` (tạo cấu trúc cây đệ quy).
- `Shortcut` **tham chiếu (`HAS-A`)** một con trỏ `const FSItem* source_` tới đối tượng đích thay vì kế thừa từ `File` hay `Folder`.

```mermaid
classDiagram
    class FS {
        -listDisk: vector~Disk*~
        +addDisk(disk: Disk*) void
        +printFolderTree(os: ostream&) void
    }
    class FSItem {
        <<abstract>>
        -name_: string
        +getName() string
        +getSize()* int
        +print(os: ostream&, indent: int)* void
    }
    class Disk {
        -capacity_: int
        -listItem: vector~FSItem*~
        +getCapacity() int
        +getFreeSpace() int
        +getSize() int
        +addItem(item: FSItem*) void
        +print(os: ostream&, indent: int) void
    }
    class Folder {
        -listItem: vector~FSItem*~
        +getSize() int
        +addItem(item: FSItem*) void
        +print(os: ostream&, indent: int) void
    }
    class File {
        -size_: int
        -type_: string
        +getSize() int
        +getType() string
        +print(os: ostream&, indent: int) void
    }
    class Shortcut {
        -source_: const FSItem*
        -kShortcutSizeKB: int
        +getSize() int
        +getSource() const FSItem*
        +print(os: ostream&, indent: int) void
    }

    FS o-- "*" Disk : listDisk
    FSItem <|-- Disk
    FSItem <|-- Folder
    FSItem <|-- File
    FSItem <|-- Shortcut
    Disk o-- "*" FSItem : listItem
    Folder o-- "*" FSItem : listItem
    Shortcut --> "0..1" FSItem : source_
```

**Code cốt lõi (`src/Example1_FileSystem/fs.h`):**

```cpp
class FSItem {
public:
    explicit FSItem(const std::string& name);
    virtual ~FSItem() = default;

    std::string getName() const;
    virtual int getSize() const = 0;
    virtual void print(std::ostream& os, int indent = 0) const = 0;

private:
    std::string name_;
};

class Folder : public FSItem {
public:
    explicit Folder(const std::string& name);
    ~Folder() override;

    int getSize() const override;
    void addItem(FSItem* item);
    void print(std::ostream& os, int indent = 0) const override;

private:
    std::vector<FSItem*> listItem;
};

class Shortcut : public FSItem {
public:
    Shortcut(const std::string& name, const FSItem* source);

    int getSize() const override;
    const FSItem* getSource() const;
    void print(std::ostream& os, int indent = 0) const override;

private:
    const FSItem* source_;
    static constexpr int kShortcutSizeKB = 1;
};
```

**Kết quả chạy thực tế (`Example1_FileSystem`):**

![Kết quả chạy Example1_FileSystem](docs/Example_1.png)

#### 5. So sánh hai phương pháp và chi phí đánh đổi

| Tiêu chí            | Dựa trên kế thừa                                | Dựa trên Composition (`Example1_FileSystem`)                                    |
| :------------------ | :---------------------------------------------- | :------------------------------------------------------------------------------ |
| **Quan hệ mô hình** | Ép buộc `IS-A` cho cả `Shortcut` và `Container` | `FSItem` làm giao diện chung; `Disk`, `Folder`, `Shortcut` dùng `HAS-A`         |
| **Tính linh hoạt**  | Khó mở rộng loại `Shortcut` mới                 | `Shortcut` trỏ tới bất kỳ `FSItem*` nào (kể cả `nullptr`)                       |
| **Quản lý bộ nhớ**  | Dễ rò rỉ hoặc xóa nhầm nếu không phân rõ sở hữu | Rõ ràng: `Disk`/`Folder` sở hữu `listItem`, `Shortcut` chỉ tham chiếu `source_` |

**Chi phí đánh đổi của Composition:**

- **Trùng lặp logic ủy quyền (Boilerplate Delegation):** Cả `Disk` và `Folder` đều tự quản lý `std::vector<FSItem*> listItem` và hàm `addItem()`, `getSize()` lặp lại logic duyệt vector.
- **Quản lý vòng đời con trỏ (Ownership Complexity):** Vì `Shortcut` giữ `const FSItem* source_` (non-owning pointer) trong khi `Folder`/`Disk` giữ owning pointer, lập trình viên phải tự đảm bảo `source_` không bị `delete` trước `Shortcut` (tránh dangling pointer).

**Kết luận lựa chọn thiết kế:** Với bài toán File System, thiết kế dựa trên **Composition (`HAS-A`) kết hợp giao diện `FSItem`** phù hợp hơn hẳn so với kế thừa đa tầng, vì nó giữ đúng quan hệ IS-A/LSP cho `Shortcut`, tránh bùng nổ các lớp `ShortcutTo*`, đồng thời vẫn bảo toàn tính đa hình khi duyệt cây thư mục [1], [3], [6].

---

### Ví dụ 2: Quản lý nhân viên (Employee Management)

#### 1. Bài toán nghiệp vụ

Hệ thống quản lý nhân sự của một công ty (`Company`) cần lưu trữ danh sách nhân viên (`Employee`), mô tả công việc của từng người (`describeWork`) và tính tổng quỹ lương (`getTotalSalary`). Hiện tại công ty có 2 vai trò: `Engineer` (lương dựa trên `base_salary_`, `time_`, `bonus_rate_`) và `Manager` (lương dựa trên `base_salary_`, `size_`, `bonus_rate_`).

**Phạm vi hiện tại và kịch bản mở rộng giả định:**

- **Phạm vi hiện tại (cài đặt trong `src/Example2_Employee`):** Công ty có 2 vai trò cố định (`Engineer` và `Manager`) và không đổi vai trò giữa chừng.
- **Kịch bản mở rộng giả định trong tương lai:** Một nhân viên có thể **chuyển đổi vai trò lúc runtime** (ví dụ: một `Engineer` được thăng chức lên `Manager`, hoặc kiêm nhiệm `TechLead`), hoặc cần bổ sung nhiều chính sách tính lương/thưởng độc lập (theo giờ làm thêm, theo quy mô team, theo dự án) mà không tạo thêm nhiều lớp nhân viên mới.

#### 2. Thiết kế dựa trên kế thừa

Thiết kế hiện tại trong `src/Example2_Employee` dùng kế thừa trực tiếp từ lớp cơ sở trừu tượng `Employee` sang `Engineer` và `Manager`, kết hợp với `Company` chứa danh sách `Employee*`.

```mermaid
classDiagram
    class Company {
        -empList: vector~Employee*~
        +addEmployee(emp: Employee*) void
        +describeAllEmployee(os: ostream&) void
        +getTotalSalary() float
    }
    class Employee {
        <<abstract>>
        -name_: string
        -base_salary_: float
        +describeWork(out: ostream&)* void
        +getRole()* string
        +getSalary()* float
        +getBaseSalary() float
        +getName() string
    }
    class Engineer {
        -time_: float
        -bonus_rate_: float
        +describeWork(out: ostream&) void
        +getRole() string
        +getSalary() float
    }
    class Manager {
        -size_: int
        -bonus_rate_: float
        +describeWork(out: ostream&) void
        +getRole() string
        +getSalary() float
    }

    Company o-- "*" Employee : empList
    Employee <|-- Engineer
    Employee <|-- Manager
```

#### 3. Hạn chế và vấn đề tiềm ẩn

- **Không thể đổi vai trò lúc runtime:** Vì vai trò (`Engineer` / `Manager`) gắn cứng vào kiểu đối tượng lúc khởi tạo (`new Engineer(...)`), nếu "Nguyen Van A" lên làm `Manager`, ta buộc phải tạo đối tượng mới và xóa đối tượng cũ.
- **Bùng nổ lớp con khi kết hợp vai trò:** Nếu công ty có thêm `SeniorEngineer`, `TechLeadManager`, `InternEngineer`, cây kế thừa sẽ phình to nhanh chóng và dễ trùng lặp công thức tính `bonus_rate_`.

#### 4. Thiết kế dựa trên Composition

Ở cấp độ hệ thống, `Company` trong `src/Example2_Employee` đã sử dụng Composition (`HAS-A`) khi sở hữu `std::vector<Employee*> empList` để tính `getTotalSalary()` và gọi `describeAllEmployee()`, còn bản thân `Engineer` và `Manager` dùng kế thừa từ `Employee` vì phạm vi hiện tại chỉ có 2 vai trò cố định [1], [4]. Nếu kịch bản mở rộng đòi hỏi thay đổi vai trò lúc chạy, ta áp dụng Composition cho chính `Employee` bằng cách tách phần vai trò/cách tính lương thành một interface `WorkRole` (hoặc `SalaryPolicy`) để `Employee` **HAS-A** `std::unique_ptr<WorkRole>` [3]:

```mermaid
classDiagram
    class Company {
        -empList: vector~Employee*~
        +addEmployee(emp: Employee*) void
        +describeAllEmployee(os: ostream&) void
        +getTotalSalary() float
    }
    class Employee {
        -name_: string
        -base_salary_: float
        -role_: unique_ptr~WorkRole~
        +setRole(role: unique_ptr~WorkRole~) void
        +describeWork(out: ostream&) void
        +getRole() string
        +getSalary() float
    }
    class WorkRole {
        <<interface>>
        +getRoleName()* string
        +calculateSalary(base: float)* float
        +describe(out: ostream&)* void
    }
    class EngineerRole {
        -time_: float
        -bonus_rate_: float
    }
    class ManagerRole {
        -size_: int
        -bonus_rate_: float
    }

    Company o-- "*" Employee : empList
    Employee *-- "1" WorkRole : role_
    WorkRole <|.. EngineerRole
    WorkRole <|.. ManagerRole
```

**Code cốt lõi thực tế của thiết kế hiện tại (`src/Example2_Employee/include/company.h` & `employee.h`):**

*(Lưu ý: mã nguồn chạy thực tế dưới đây minh họa phương án `Company` dùng Composition chứa `Employee*` kết hợp kế thừa `Engineer`/`Manager` cho phạm vi 2 vai trò cố định; mô hình `WorkRole` ở sơ đồ trên là phương án Composition mở rộng khi cần đổi vai trò lúc runtime.)*

```cpp
class Employee {
public:
    Employee(const std::string& name, float base_salary);
    virtual ~Employee() = default;

    virtual void describeWork(std::ostream& out) const = 0;
    virtual std::string getRole() const = 0;
    virtual float getSalary() const = 0;
    float getBaseSalary() const;
    std::string getName() const;

private:
    std::string name_;
    float base_salary_;
};

class Company {
public:
    Company() = default;
    ~Company();
    void addEmployee(Employee* emp);
    void describeAllEmployee(std::ostream& os) const;
    float getTotalSalary() const;

private:
    std::vector<Employee*> empList;
    void listClear();
};
```

**Kết quả chạy thực tế (`Example2_Employee` — thiết kế kế thừa `Employee` kết hợp `Company` dùng Composition):**

![Kết quả chạy Example2_Employee](docs/Example_2.png)

#### 5. So sánh và chi phí đánh đổi

| Tiêu chí | Dựa trên kế thừa (`Engineer` / `Manager`) | Dựa trên Composition (`Employee` HAS-A `WorkRole`) |
| :--- | :--- | :--- |
| **Đổi vai trò runtime** | Không thể (gắn cứng với class) | Dễ dàng qua `setRole()` |
| **Độ phức tạp ban đầu** | Đơn giản, ít file | Nhiều file/interface hơn |

**Chi phí đánh đổi của Composition:**

- **Over-engineering với bài toán nhỏ:** Khi công ty chỉ có 2 vai trò cố định là `Engineer` và `Manager` (như trong `Example2_Employee`), việc tách thêm `WorkRole` interface làm tăng số lượng class và file header không cần thiết.
- **Boilerplate delegation:** `Employee` phải viết các hàm chuyển tiếp (`getRole()`, `getSalary()`, `describeWork()`) sang `role_`.

**Kết luận lựa chọn thiết kế:** Trong phạm vi hiện tại (2 vai trò cố định, quan hệ IS-A/LSP chuẩn), thiết kế kế thừa `Engineer`/`Manager` từ `Employee` kết hợp `Company` chứa `Employee*` là phù hợp nhất vì đơn giản, ít file và tránh over-engineering [1], [4]. Ngược lại, khi bài toán phát sinh nhu cầu đổi vai trò hoặc kết hợp nhiều chính sách thưởng lúc chạy, thiết kế Composition `Employee HAS-A WorkRole` sẽ phù hợp hơn [3].

---

### Ví dụ 3: Ứng dụng ghi chú (Note-taking Application)

#### 1. Bài toán nghiệp vụ

Xây dựng một ứng dụng ghi chú (`Note`) cho phép người dùng tạo, xem và lưu trữ nội dung văn bản. Ban đầu chỉ có ghi chú thường, nhưng người dùng có nhu cầu gắn thêm các tính năng độc lập tùy chọn cho từng ghi chú:

- **Encryption:** Mã hóa nội dung ghi chú nhạy cảm.
- **Reminder:** Đặt lịch nhắc nhở theo thời gian.
- **Sharing:** Chia sẻ ghi chú với người dùng khác theo quyền (chỉ đọc / chỉnh sửa).

**Yêu cầu mở rộng trong tương lai:**

- Người dùng có thể **bật/tắt** các tính năng này **lúc runtime** (ví dụ: tạo ghi chú xong mới bật mã hóa, hoặc tắt nhắc nhở sau khi hoàn thành).
- Có thể kết hợp tự do nhiều tính năng trên cùng một ghi chú (ví dụ: vừa mã hóa, vừa nhắc nhở, vừa chia sẻ).

#### 2. Thiết kế dựa trên kế thừa

Nếu dùng kế thừa, ta phải tạo lớp con cho từng tính năng và mọi tổ hợp của chúng:

```mermaid
classDiagram
    class Note {
        -title: string
        -content: string
        +display() void
    }
    class EncryptedNote
    class ReminderNote
    class SharedNote
    class EncryptedReminderNote
    class EncryptedSharedNote
    class ReminderSharedNote
    class EncryptedReminderSharedNote

    Note <|-- EncryptedNote
    Note <|-- ReminderNote
    Note <|-- SharedNote
    EncryptedNote <|-- EncryptedReminderNote
    EncryptedNote <|-- EncryptedSharedNote
    ReminderNote <|-- ReminderSharedNote
    EncryptedReminderNote <|-- EncryptedReminderSharedNote
```

#### 3. Hạn chế và vấn đề tiềm ẩn

- **Bùng nổ lớp con (Subclass Explosion):** Với $N$ tính năng độc lập, số lượng lớp con cần tạo lên tới $2^N - 1$ (chỉ 3 tính năng đã cần 7 lớp con; nếu thêm `Pinned`, `Archived`, `Tagged` sẽ thành hàng chục lớp) [3].
- **Trùng lặp code (Code Duplication):** Logic mã hóa phải lặp lại ở `EncryptedNote`, `EncryptedReminderNote`, `EncryptedSharedNote`... [3]
- **Không thể thay đổi hành vi lúc runtime:** Một `Note` bình thường không thể tự biến thành `EncryptedReminderNote` khi đang chạy chương trình.

#### 4. Thiết kế dựa trên Composition

Áp dụng Composition (`HAS-A`): lớp `Note` giữ các thành phần tính năng tùy chọn thông qua các interface độc lập (`IEncryption`, `IReminder`, `ISharing`) hoặc danh sách `INoteFeature`. Nhờ đó, mỗi tính năng được đóng gói riêng và có thể gắn/gỡ linh hoạt lúc runtime [3].

```mermaid
classDiagram
    class Note {
        -title: string
        -content: string
        -encryption: IEncryption*
        -reminder: IReminder*
        -sharing: ISharing*
        +setEncryption(enc: IEncryption*) void
        +setReminder(rem: IReminder*) void
        +setSharing(sha: ISharing*) void
        +display() void
    }
    class IEncryption {
        <<interface>>
        +encrypt(text: string)* string
        +decrypt(text: string)* string
    }
    class IReminder {
        <<interface>>
        +schedule(time: string)* void
        +trigger()* void
    }
    class ISharing {
        <<interface>>
        +shareWith(user: string)* void
    }
    class AESEncryption
    class PushReminder
    class LinkSharing

    Note o-- "0..1" IEncryption
    Note o-- "0..1" IReminder
    Note o-- "0..1" ISharing
    IEncryption <|.. AESEncryption
    IReminder <|.. PushReminder
    ISharing <|.. LinkSharing
```

#### 5. So sánh và chi phí đánh đổi

| Tiêu chí | Dựa trên kế thừa | Dựa trên Composition |
| :--- | :--- | :--- |
| **Số lượng lớp với $N$ tính năng** | $2^N - 1$ lớp con (tổng $2^N$ lớp gồm `Note`) | $1 + N$ lớp chính (tuyến tính) |
| **Thay đổi lúc runtime** | Không thể | Bật/tắt dễ dàng qua setter (`nullptr` hoặc instance) |
| **Tái sử dụng** | Trùng lặp code giữa các tổ hợp | Mỗi tính năng viết 1 lần, dùng lại mọi nơi |

**Chi phí đánh đổi của Composition:**

- **Tăng số lượng interface và boilerplate:** Phải định nghĩa nhiều interface nhỏ (`IEncryption`, `IReminder`, `ISharing`) và kiểm tra `nullptr` trước khi gọi trong `Note`.
- **Chi phí khởi tạo & quản lý đối tượng:** Cần cơ chế quản lý vòng đời (smart pointers hoặc dependency injection) cho các thành phần được gắn vào `Note`, làm code ban đầu dài hơn so với việc kế thừa đơn giản.

**Kết luận lựa chọn thiết kế:** Với ứng dụng ghi chú có nhiều tính năng tùy chọn, kết hợp tự do và cần bật/tắt lúc runtime, **Composition** là lựa chọn phù hợp hơn hẳn vì triệt tiêu bùng nổ lớp con ($2^N - 1 \rightarrow N + 1$) và hỗ trợ hoán đổi hành vi động [3].

---

## Phần 3 - Vấn đề thiết kế và tái cấu trúc

Kế thừa không xấu, nhưng nó trở nên nguy hiểm khi bị dùng như cơ chế mặc định để tái sử dụng code. Phần này phân tích một số kiểu thất bại điển hình của thiết kế dựa trên kế thừa, sau đó tái cấu trúc một ví dụ cụ thể bằng composition.

---

### 3.1 Ba vấn đề thường gặp của thiết kế dựa trên kế thừa

#### 3.1.1 Cây kế thừa quá sâu

Cây kế thừa càng sâu thì lớp con càng phải “gánh” nhiều giả định từ mọi lớp tổ tiên. Ví dụ trong hệ thống File System ở Phần 2, nếu mô hình hóa shortcut bằng kế thừa, ta có thể tạo ra cây như sau:

```text
FSItem
  └── ContainerItem
        ├── Folder
        └── Disk
Folder
  └── ShortcutToFolder
File
  └── ShortcutToFile
```

Thoạt nhìn thì có vẻ tái sử dụng được, nhưng thực tế lại rất mong manh:

- `ShortcutToFolder` thừa hưởng `addItem()` và `listItem`, dù shortcut không nên sở hữu các phần tử con.
- `Disk` thừa hưởng hành vi của container, nhưng còn có logic `capacity_` và `getFreeSpace()` mà `Folder` không cần.
- Chỉ cần sửa `ContainerItem::getSize()` là `Folder`, `Disk` và mọi lớp shortcut đều bị ảnh hưởng, kể cả khi thay đổi đó không liên quan đến một số lớp.
- Muốn hiểu `ShortcutToFolder`, người đọc phải lần ngược qua `Folder`, `ContainerItem` rồi `FSItem`.

Cây càng sâu thì càng nhiều hành vi được thừa hưởng một cách ngầm định, và càng khó suy luận về từng lớp một cách độc lập.

#### 3.1.2 Lớp cơ sở mong manh và liên kết chặt

**Fragile Base Class Problem** xảy ra khi một thay đổi nhỏ ở lớp cơ sở làm hỏng các lớp con [1]. Kế thừa tạo ra liên kết chặt giữa cha và con: lớp con không chỉ phụ thuộc vào giao diện `public` của cha, mà thường còn phụ thuộc vào dữ liệu `protected` và cả chi tiết cài đặt bên trong [1], [4], [5].

Một ví dụ điển hình là lớp cơ sở thay đổi ý nghĩa của một phương thức:

```cpp
class ContainerItem {
public:
    virtual int getSize() const {
        int total = 0;
        for (const auto* item : listItem) total += item->getSize();
        return total;
    }
protected:
    std::vector<FSItem*> listItem;
};

class Disk : public ContainerItem {
public:
    int getFreeSpace() const {
        return capacity_ - getSize();   // phụ thuộc vào cài đặt của lớp cha
    }
private:
    int capacity_;
};
```

Nếu sau này `ContainerItem::getSize()` được sửa để chỉ tính file và bỏ qua folder, thì `Disk::getFreeSpace()` cũng âm thầm đổi hành vi dù `Disk` không hề được sửa. Đây chính là lớp cơ sở mong manh: chỉ cần sửa lớp cha là có thể làm hỏng lớp con ở những nơi rất xa trong chương trình.

#### 3.1.3 Quan hệ IS-A không phù hợp và vi phạm LSP

Kế thừa chỉ hợp lý khi lớp con thật sự **là một** lớp cha và có thể thay thế lớp cha ở mọi nơi. Mục 1.1.6 đã định nghĩa **Nguyên lý thay thế Liskov** (LSP): nếu `S` là lớp con của `T`, thì ở bất kỳ chỗ nào chương trình dùng `T`, ta có thể thay bằng `S` mà không làm sai lệch hành vi [1], [3].

Trong hệ thống File System ở Phần 2, thiết kế thực tế trong `fs.h` đã tránh được lỗi này bằng cách cho `Shortcut` kế thừa `FSItem` và **chứa** (composition) một `const FSItem* source_`. Tuy nhiên, nếu ta ngây thơ thiết kế `ShortcutToFolder` kế thừa trực tiếp từ `Folder`, hệ thống sẽ vi phạm LSP nghiêm trọng.

Xét lớp `Folder` trong `fs.h`:

```cpp
class Folder : public FSItem {
public:
    // ...
    int getSize() const override;    // Trả về tổng kích thước các item con
    void addItem(FSItem* item);      // Thêm item vào listItem
    // ...
};
```

Hợp đồng (contract) của `Folder` ngầm định rằng: `addItem()` sẽ thêm phần tử vào nội dung, và `getSize()` sẽ trả về tổng kích thước của các phần tử đó.

Bây giờ xét thiết kế sai:

```cpp
class ShortcutToFolder : public Folder {
public:
    explicit ShortcutToFolder(const std::string& name, const Folder* target)
        : Folder(name), target_(target) {}
    int getSize() const override { return 1; } // Luôn là 1 KB
private:
    const Folder* target_;
};
```

`ShortcutToFolder` thừa hưởng `addItem()` từ `Folder`, nhưng nếu ai đó gọi `shortcut.addItem(new File("a.txt", 10))`, shortcut sẽ chứa file đó (do thừa hưởng `listItem` và `addItem`), nhưng `getSize()` của shortcut vẫn chỉ trả về 1. Nội dung bị thêm vào nhưng không bao giờ được tính.

Hậu quả là code viết cho `Folder` sẽ chạy sai khi thay bằng `ShortcutToFolder`:

``` cpp
void printFolderSize(Folder& f) {
    // Hàm này giả định: thêm 10 KB thì size phải tăng 10 KB
    int oldSize = f.getSize();
    f.addItem(new File("dummy.txt", 10));
    int newSize = f.getSize();
    assert(newSize == oldSize + 10); // Thất bại nếu f là ShortcutToFolder
}
```

Đây là vi phạm LSP điển hình: `ShortcutToFolder` không thể thay thế `Folder` mà không phá vỡ logic của hàm `printFolderSize` [3]. Lỗi này không hiện ra lúc biên dịch vì `ShortcutToFolder` hợp lệ là một `Folder`. Nó chỉ hiện ra khi chạy, và thường ở những nơi rất xa chỗ khai báo lớp.

---

### 3.2 Tái cấu trúc chi tiết: bùng nổ lớp con và thay đổi hành vi lúc runtime

Phần này dùng lại ví dụ ứng dụng ghi chú ở Phần 2, nhưng phân tích vấn đề sâu hơn.

#### 3.2.1 Thiết kế ban đầu dùng kế thừa

Giả sử một ghi chú có thể có ba tính năng độc lập:

- mã hóa (encryption),
- nhắc nhở (reminder),
- chia sẻ (sharing).

Thiết kế kế thừa ngây thơ sẽ tạo một lớp con cho từng tính năng và từng tổ hợp:

```mermaid
classDiagram
    class Note {
        -title: string
        -content: string
        +display(os) void
    }
    class EncryptedNote
    class ReminderNote
    class SharedNote
    class EncryptedReminderNote
    class EncryptedSharedNote
    class ReminderSharedNote
    class EncryptedReminderSharedNote

    Note <|-- EncryptedNote
    Note <|-- ReminderNote
    Note <|-- SharedNote
    EncryptedNote <|-- EncryptedReminderNote
    EncryptedNote <|-- EncryptedSharedNote
    ReminderNote <|-- ReminderSharedNote
    EncryptedReminderNote <|-- EncryptedReminderSharedNote
```

Một cài đặt tiêu biểu trông như sau:

```cpp
class Note {
public:
    Note(std::string title, std::string content)
        : title_(std::move(title)), content_(std::move(content)) {}

    virtual ~Note() = default;

    virtual void display(std::ostream& os) const {
        os << title_ << ": " << content_;
    }

protected:
    std::string title_;
    std::string content_;
};

class EncryptedNote : public Note {
public:
    using Note::Note;

    void display(std::ostream& os) const override {
        os << "[encrypted] ";
        Note::display(os);
    }
};

class ReminderNote : public Note {
public:
    ReminderNote(std::string title, std::string content, std::string time)
        : Note(std::move(title), std::move(content)),
          time_(std::move(time)) {}

    void display(std::ostream& os) const override {
        Note::display(os);
        os << " [remind " << time_ << "]";
    }

private:
    std::string time_;
};

class EncryptedReminderNote : public EncryptedNote {
public:
    EncryptedReminderNote(std::string title,
                          std::string content,
                          std::string time)
        : EncryptedNote(std::move(title), std::move(content)),
          time_(std::move(time)) {}

    void display(std::ostream& os) const override {
        EncryptedNote::display(os);
        os << " [remind " << time_ << "]";
    }

private:
    std::string time_;
};

// Còn EncryptedSharedNote, ReminderSharedNote,
// EncryptedReminderSharedNote, ...
```

#### 3.2.2 Vì sao thiết kế này có vấn đề

**Bằng chứng 1 – Bùng nổ lớp con.**

Với \(N\) tính năng độc lập, số lớp con cần tạo là $(2^N - 1)$ [3]:

| Số tính năng \(N\) | Số lớp con cần tạo |
|---:|---:|
| 3 | 7 |
| 4 | 15 |
| 5 | 31 |

Nếu thêm tính năng thứ tư như `PinnedNote`, ta phải thêm tám lớp con mới chỉ để phủ hết các tổ hợp.

**Bằng chứng 2 – Trùng lặp code.**

Logic định dạng reminder xuất hiện ở `ReminderNote`, `EncryptedReminderNote`, `ReminderSharedNote` và `EncryptedReminderSharedNote`. Nếu định dạng reminder thay đổi, phải sửa ít nhất bốn lớp.

**Bằng chứng 3 – Không thể thay đổi hành vi lúc runtime.**

Một test cố tắt mã hóa lúc runtime sẽ không biên dịch được vì `EncryptedNote` không có thao tác đó:

```cpp
TEST(NoteTest, CanDisableEncryptionAtRuntime) {
    EncryptedNote note("secret", "hello");
    note.disableEncryption(); // lỗi biên dịch: EncryptedNote không có hàm này
    std::ostringstream oss;
    note.display(oss);
    EXPECT_EQ(oss.str(), "secret: hello");
}
```

Cách duy nhất để “đổi” ghi chú là xóa đối tượng cũ và tạo một đối tượng thuộc lớp con khác. Điều này làm việc bật/tắt lúc runtime, undo/redo và cấu hình theo thiết lập trở nên khó khăn không cần thiết.

**Bằng chứng 4 – Áp lực lên LSP.**

Lớp con như `EncryptedReminderSharedNote` thừa hưởng toàn bộ giao diện `Note`, nhưng nhiều tổ hợp có hành vi trùng lặp. Rất dễ xảy ra trường hợp một lớp tổ hợp gọi nhầm `Note::display()` thay vì `EncryptedNote::display()`, làm lộ nội dung chưa mã hóa. Cây kế thừa không đảm bảo mọi tổ hợp mã hóa đều hành xử nhất quán.

#### 3.2.3 Tái cấu trúc bằng Composition

Thiết kế mới cho `Note` **có** các đối tượng tính năng tùy chọn thay vì **là** một lớp con đặc biệt:

```mermaid
classDiagram
    class Note {
        -title: string
        -content: string
        -encryption: unique_ptr~IEncryption~
        -reminder: unique_ptr~IReminder~
        -sharing: unique_ptr~ISharing~
        +setEncryption(enc) void
        +clearEncryption() void
        +setReminder(rem) void
        +clearReminder() void
        +setSharing(sha) void
        +display(os) void
    }
    class IEncryption {
        <<interface>>
        +encrypt(text) string
        +decrypt(text) string
    }
    class IReminder {
        <<interface>>
        +schedule(time) void
        +trigger() void
    }
    class ISharing {
        <<interface>>
        +shareWith(user) void
    }
    class AesEncryption
    class PushReminder
    class LinkSharing

    Note o-- "0..1" IEncryption : encryption_
    Note o-- "0..1" IReminder : reminder_
    Note o-- "0..1" ISharing : sharing_
    IEncryption <|.. AesEncryption
    IReminder <|.. PushReminder
    ISharing <|.. LinkSharing
```

Code cốt lõi:

```cpp
class IEncryption {
public:
    virtual ~IEncryption() = default;
    virtual std::string encrypt(std::string_view plain) const = 0;
    virtual std::string decrypt(std::string_view cipher) const = 0;
};

class IReminder {
public:
    virtual ~IReminder() = default;
    virtual void schedule(std::string time) = 0;
    virtual void trigger() = 0;
};

class ISharing {
public:
    virtual ~ISharing() = default;
    virtual void shareWith(std::string user) = 0;
};

class Note {
public:
    Note(std::string title, std::string content)
        : title_(std::move(title)), content_(std::move(content)) {}

    void setEncryption(std::unique_ptr<IEncryption> enc) {
        encryption_ = std::move(enc);
    }

    void clearEncryption() {
        encryption_.reset();
    }

    void setReminder(std::unique_ptr<IReminder> rem) {
        reminder_ = std::move(rem);
    }

    void clearReminder() {
        reminder_.reset();
    }

    void setSharing(std::unique_ptr<ISharing> sha) {
        sharing_ = std::move(sha);
    }

    void display(std::ostream& os) const {
        std::string text = content_;

        if (encryption_) {
            text = encryption_->encrypt(text);
        }

        os << title_ << ": " << text;

        if (reminder_) {
            os << " [reminder enabled]";
        }

        if (sharing_) {
            os << " [sharing enabled]";
        }
    }

private:
    std::string title_;
    std::string content_;
    std::unique_ptr<IEncryption> encryption_;
    std::unique_ptr<IReminder> reminder_;
    std::unique_ptr<ISharing> sharing_;
};
```

Ví dụ sử dụng với bật/tắt lúc runtime:

```cpp
Note note("Plan", "buy milk");

note.setEncryption(std::make_unique<AesEncryption>("key"));
note.display(std::cout); // đã mã hóa

note.clearEncryption();
note.display(std::cout); // lại là văn bản thường

note.setReminder(std::make_unique<PushReminder>("2026-12-05 09:00"));
note.display(std::cout); // văn bản thường + reminder enabled
```

#### 3.2.4 Cải thiện so với thiết kế cũ

| Tiêu chí                   | Thiết kế kế thừa                                   | Thiết kế composition                                |
| -------------------------- | -------------------------------------------------- | --------------------------------------------------- |
| Số lớp với $(N)$ tính năng | $(2^N - 1)$ lớp con                                | \(1\) lớp `Note` + $(N)$ cài đặt tính năng          |
| Bật/tắt lúc runtime        | Không thể; phải tạo lại đối tượng                  | Dễ dàng qua `setEncryption()` / `clearEncryption()` |
| Trùng lặp                  | Logic reminder/encryption lặp lại trong các tổ hợp | Mỗi tính năng viết một lần                          |
| Kiểm thử                   | Phải test từng lớp tổ hợp                          | Test `Note` với các tính năng giả (_mock_) độc lập  |
| Áp lực LSP                 | Các lớp tổ hợp dễ hành xử không nhất quán          | `Note` có một luồng `display()` thống nhất          |

Composition biến một cây kế thừa tăng theo cấp số nhân thành một tập hợp tuyến tính các đối tượng tính năng nhỏ, độc lập và dễ kiểm thử [3], [5].

#### 3.2.5 Những thứ trở nên khó hơn hoặc dài dòng hơn

Composition không miễn phí. Trong lần tái cấu trúc này, ba điểm trở nên khó hơn:

1. **Quản lý vòng đời và kiểm tra `null`.** `Note` giờ sở hữu các tính năng tùy chọn qua `std::unique_ptr`. Code phải kiểm tra `if (encryption_)` trước khi dùng, và việc chuyển quyền sở hữu phải dùng `std::move` cho đúng.
2. **Logic thứ tự tính năng.** Với kế thừa, thứ tự đã được mã hóa trong cây lớp con. Với composition, `Note::display()` phải tự quyết định thứ tự: mã hóa trước, in ra, rồi thêm dấu hiệu reminder/sharing. Nếu các tính năng tương tác với nhau, phần phối hợp này sẽ phức tạp hơn.
3. **Nhiều interface và boilerplate hơn.** Thiết kế thêm `IEncryption`, `IReminder`, `ISharing`, cùng các lớp cài đặt và các hàm ủy quyền. Với một ứng dụng nhỏ chỉ có một bộ tính năng cố định, đây là over-engineering. Composition chỉ đáng giá khi tính năng là tùy chọn, có thể kết hợp, hoặc thay đổi lúc runtime.

---

### 3.3 Tóm tắt

Kế thừa phù hợp khi có quan hệ IS-A thật sự, khi cần đa hình, và khi lớp cơ sở được thiết kế cẩn thận. Nó trở thành lựa chọn tồi khi tạo ra cây kế thừa sâu, lớp cơ sở mong manh, liên kết chặt, vi phạm LSP, bùng nổ lớp con hoặc cản trở thay đổi hành vi lúc runtime.

Ví dụ Note-taking cho thấy kiểu thất bại điển hình: $(N)$ tính năng độc lập tùy chọn sinh ra $(2^N - 1)$ lớp con. Tái cấu trúc bằng composition thay thế sự bùng nổ đó bằng một lớp `Note` sở hữu các đối tượng tính năng tùy chọn. Kết quả là thiết kế dễ mở rộng, dễ kiểm thử và dễ cấu hình lại lúc runtime hơn, đổi lại phải quản lý quyền sở hữu, kiểm tra `null` và viết thêm code phối hợp tính năng.

---

## Phần 4 - Tư duy phản biện và trade-offs

Phần 1 đến Phần 3 đã chỉ ra những điểm mạnh của composition và các lỗi thường gặp của kế thừa. Phần này cân bằng lại: composition không phải "viên đạn bạc", và kế thừa vẫn là công cụ không thể thiếu trong nhiều trường hợp. Mỗi câu dưới đây được trả lời dựa trên chính code và các ví dụ đã trình bày ở Phần 2-3.

### 4.1. Composition có phải lúc nào cũng tốt hơn kế thừa?

Không. Câu trả lời ngắn gọn là vậy, và code của bài tập này chứng minh điều đó.

Trong `Example1_FileSystem`, dù ta đã dùng composition rất nhiều (Disk chứa Folder, Folder chứa File), toàn bộ hệ thống **vẫn phải dựa vào kế thừa** ở cấp cao nhất. `FSItem` là lớp cơ sở trừu tượng, và `Disk`, `Folder`, `File`, `Shortcut` đều kế thừa từ nó. Nếu bỏ kế thừa, ta không thể khai báo `std::vector<FSItem*> listItem` trong `Disk` để chứa lẫn lộn File, Folder, Shortcut. Composition hoàn toàn bất lực trong việc tạo ra tính đa hình động này.

Tương tự, trong `Example2_Employee`, `Company` chứa `std::vector<Employee*> empList`. Nếu không có lớp cơ sở `Employee` và các lớp con `Engineer`, `Manager`, ta không thể viết vòng lặp `for (auto emp : empList) totalSalary += emp->getSalary();` để tính tổng lương cho mọi loại nhân viên.

Vì vậy, composition và kế thừa không đối đầu. Composition giải quyết bài toán **tái sử dụng code và linh hoạt lúc chạy**; kế thừa giải quyết bài toán **thay thế được (substitutability)** và đa hình [1], [2], [3].

### 4.2. Nhược điểm của composition là gì?

Composition có bốn nhược điểm, và cả bốn đều xuất hiện trong code của bài tập này:

**Thứ nhất, boilerplate delegation (ủy quyền lặp đi lặp lại).** Trong `fs.cpp`, cả `Disk` và `Folder` đều phải tự cài đặt hàm `getSize()` giống hệt nhau: duyệt qua `listItem`, cộng `item->getSize()`. Logic này bị lặp lại ít nhất hai lần. Nếu dùng kế thừa (tạo `ContainerItem`), logic này chỉ viết một lần ở lớp cha. Composition đòi hỏi ta phải tự viết các hàm ủy quyền, làm code dài hơn.

**Thứ hai, quản lý vòng đời phức tạp hơn.** Trong `fs.h`, `Disk` và `Folder` sở hữu các `FSItem*` (chịu trách nhiệm `delete` chúng trong hàm hủy). Nhưng `Shortcut` lại chỉ tham chiếu `const FSItem* source_` (không sở hữu). Lập trình viên phải tự đảm bảo `source_` không bị xóa trước `Shortcut` (tránh dangling pointer). Kế thừa không gặp vấn đề này vì đối tượng con là một khối liền.

**Thứ ba, logic phối hợp ngầm định.** Trong ví dụ Note (Phần 3), `Note::display()` phải tự quyết định thứ tự: gọi `encryption_->encrypt()` trước, in ra, rồi mới thêm hậu tố reminder/sharing. Thứ tự này do người viết code tự sắp xếp. Nếu dùng kế thừa (`EncryptedReminderSharedNote`), thứ tự đã được mã hóa trong cây phân cấp lớp con.

**Thứ tư, thêm lớp gián tiếp.** Mỗi lần gọi hàm qua thành phần (như `input_->shootPressed()`) là một lần đi qua con trỏ và bảng hàm ảo. Trong game hoặc hệ thống nhúng, điều này có thể ảnh hưởng đến hiệu năng.

### 4.3. Composition quá mức có làm thiết kế phức tạp không cần thiết không?

Có. Và đây là cái bẫy mà người mới học OOP rất dễ mắc phải sau khi đọc xong nguyên lý "Composition over Inheritance".

Xét `Example2_Employee`. Nếu ta cực đoan áp dụng composition, ta sẽ tách vai trò của nhân viên thành interface `WorkRole`, rồi tạo `EngineerRole`, `ManagerRole`, và cho `Employee` chứa `std::unique_ptr<WorkRole>`.

Nhưng nhìn vào phạm vi hiện tại của mã nguồn `src/Example2_Employee`: công ty chỉ có 2 vai trò cố định (Engineer và Manager), và chưa phát sinh yêu cầu thay đổi vai trò lúc runtime. Nếu tách `WorkRole`, ta phải tạo thêm 3 file header, viết các hàm ủy quyền, và code trở nên phức tạp gấp đôi mà không mang lại lợi ích ngay trong phạm vi đó. Thiết kế hiện tại trong `engineer.h` và `manager.h` (dùng kế thừa trực tiếp từ `Employee`) là hoàn toàn hợp lý cho bài toán cố định 2 vai trò [1], [3].

Composition chỉ đáng giá khi tính năng là **tùy chọn**, **có thể kết hợp**, hoặc **thay đổi lúc runtime**. Nếu không, kế thừa đơn giản hơn và ít file hơn.

### 4.4. Khi nào kế thừa là lựa chọn tốt?

Kế thừa là lựa chọn tốt (và bắt buộc) trong bốn tình huống, được rút ra trực tiếp từ code bài tập này:

**Một, khi cần đa hình động.** Đây là lý do chính. `Company` trong `company.h` cần một danh sách `std::vector<Employee*>` để duyệt qua và tính tổng lương. Chỉ có kế thừa mới cho phép `Engineer` và `Manager` nằm chung trong danh sách này và gọi `getSalary()` thông qua con trỏ lớp cơ sở.

**Hai, khi quan hệ IS-A thật sự đúng.** `Engineer` là `Employee`. `Folder` là `FSItem`. Các quan hệ này vượt qua cả bài kiểm tra IS-A lẫn LSP. Không có lý do gì phải dùng composition khi quan hệ đã đúng bản chất.

**Ba, khi lớp cơ sở được thiết kế cẩn thận.** `Employee` có `virtual ~Employee() = default;` và các hàm thuần ảo `describeWork()`, `getRole()`, `getSalary()`. Đây là thiết kế lớp cơ sở chuẩn: có destructor ảo để tránh rò rỉ bộ nhớ khi xóa qua con trỏ cơ sở, và có giao diện rõ ràng cho lớp con override [1], [4], [6].

**Bốn, khi dùng Template Method pattern.** Nếu lớp cơ sở định nghĩa khung thuật toán và lớp con điền phần cụ thể, kế thừa là cách tự nhiên nhất [3], [4]. (Trong bài này không có ví dụ trực tiếp, nhưng đây là trường hợp lý thuyết quan trọng).

### 4.5. Composition liên quan gì đến Strategy và Decorator?

Cả hai pattern này đều được xây dựng dựa trên composition, nhưng phục vụ hai mục đích khác nhau [3].

**Strategy** là composition các thuật toán hoặc hành vi có thể hoán đổi qua một giao diện trừu tượng [3], [4]. Ví dụ trong `Example2_Employee` (nếu mở rộng cho phép đổi vai trò lúc chạy), `Employee` chứa `std::unique_ptr<WorkRole>`: khi muốn đổi cách tính lương từ kỹ sư sang quản lý, ta chỉ cần thay `WorkRole` mới mà không sửa `Employee`. Tương tự, thiết kế `Note` ở Phần 3 cũng áp dụng composition để gắn/thay các thành phần tính năng độc lập (`IEncryption`, `IReminder`, `ISharing`) qua từng giao diện riêng. Strategy giải quyết bài toán *"cùng một thao tác hoặc vai trò, nhiều cách thực hiện, chọn và hoán đổi lúc chạy"*.

**Decorator** cũng dùng composition, nhưng lớp bọc và đối tượng bị bọc **cùng cài đặt một giao diện chung** để có thể bọc chồng nhiều lớp hành vi lên nhau một cách trong suốt [3]. Nếu thiết kế `Note` theo đúng Decorator, ta cần giao diện chung `INote` (có hàm `display()`), lớp gốc `PlainNote : public INote`, và các lớp bọc `EncryptedNoteDecorator`, `ReminderNoteDecorator` đều **vừa kế thừa `INote`, vừa giữ `std::unique_ptr<INote>`** để bổ sung hành vi trước/sau khi ủy quyền cho `wrapped_->display()`. Decorator giải quyết bài toán *"bổ sung và xếp chồng hành vi tùy chọn trên cùng một giao diện mà không sửa lớp gốc"*.

Khác biệt cốt lõi: Strategy **thay thế** hành vi qua giao diện thành phần riêng, còn Decorator **bọc chồng và bổ sung** hành vi trên cùng một giao diện [3].

### 4.6. Composition giúp tuân theo Open/Closed Principle và Dependency Inversion Principle thế nào?

**Open/Closed Principle (OCP)** nói rằng module nên mở để mở rộng nhưng đóng để sửa đổi [3].

Trong Phần 3, khi `Note` dùng kế thừa, thêm tính năng `PinnedNote` đòi hỏi sửa lại toàn bộ cây lớp con (tạo thêm 8 lớp tổ hợp). Khi `Note` dùng composition, các tính năng `IEncryption`, `IReminder`, `ISharing` đã tách thành các module độc lập nên code của các tính năng cũ không bị đụng vào. Tuy nhiên, nếu `Note` giữ cố định 3 biến thành viên rời rạc thì khi thêm `IPinned` ta vẫn phải thêm trường mới vào `Note` và sửa `Note::display()`; để `Note` đóng hoàn toàn với sửa đổi (tuân thủ triệt để OCP), cần cho `Note` giữ danh sách `std::vector<std::unique_ptr<INoteFeature>>` hoặc áp dụng mẫu **Decorator** cùng giao diện `INote` [3].

**Dependency Inversion Principle (DIP)** nói rằng module cấp cao không nên phụ thuộc vào module cấp thấp, mà cả hai nên phụ thuộc vào abstraction [1], [3].

Trong `fs.h`, nếu `Folder` lưu trực tiếp các `File*` và `Shortcut*` thay vì `FSItem*`, nó sẽ phụ thuộc vào các lớp cụ thể. Nhưng nó đang lưu `std::vector<FSItem*>`, phụ thuộc vào abstraction. Tương tự, `Company` phụ thuộc vào `Employee*` (abstraction), không phụ thuộc vào `Engineer*` hay `Manager*` (concrete). Việc dùng composition (giữ con trỏ tới interface trừu tượng) là cơ chế để hiện thực hóa DIP trong C++ [1], [3].

### 4.7. Tóm tắt trade-off

Bảng dưới tóm tắt các quyết định thiết kế trong bài tập này:

| Tình huống                               | Nên chọn    | Lý do (dựa trên code bài tập)                                       |
| ---------------------------------------- | ----------- | ------------------------------------------------------------------- |
| Cần duyệt danh sách chung                | Kế thừa     | `Company` cần `vector<Employee*>`, `Disk` cần `vector<FSItem*>`.    |
| Cần thêm tính năng tùy chọn              | Composition | Note cần bật/tắt Encryption, Reminder lúc runtime.                  |
| Cần thay đổi hành vi lúc chạy            | Composition | `Shortcut` trỏ tới bất kỳ `FSItem*` nào, không cố định lúc compile. |
| Quan hệ IS-A rõ ràng, ít biến thể        | Kế thừa     | `Engineer` và `Manager` kế thừa `Employee` (đơn giản, ít file).     |
| Lớp cơ sở có destructor ảo, hàm thuần ảo | Kế thừa     | `Employee`, `FSItem` được thiết kế chuẩn để làm lớp cơ sở.          |

Kết luận của Phần 4: Không có câu trả lời đúng cho mọi bài toán. Composition và kế thừa cùng tồn tại, và trong bài tập này, cả hai đều được sử dụng đúng chỗ. Điều quan trọng là người thiết kế hiểu rõ mình đang đánh đổi điều gì.

---

## Phần 5 – Kết luận cá nhân

Bài học lớn nhất mà em rút ra được sau khi hoàn thành bài báo cáo này không chỉ là kiến thức về OOP, mà còn là cách sử dụng AI sao cho đúng trong quá trình nghiên cứu.

Khoảnh khắc em nhớ nhất trong bài tập này là lúc em phải đối chiếu câu trả lời của DeepSeek và Gemini Notebook (NotebookLM) với 5 cuốn sách PDF gốc. Ban đầu, em nạp tài liệu vào NotebookLM để tìm ý cho phần nhược điểm của kế thừa. NotebookLM trích dẫn khá sát ý sách, nhưng em phát hiện nó gộp chung Composition và Aggregation thành một, đồng thời bỏ sót những nhược điểm thực tế như việc phải viết code ủy quyền (delegation) lặp đi lặp lại hay nguy cơ over-engineering. Thấy chưa đủ, em chuyển sang DeepSeek. DeepSeek viết mạch lạc hơn hẳn, nhưng nó trộn lẫn khái niệm "biến thành viên theo giá trị" của C++ Primer Plus với "hoán đổi qua interface lúc chạy" (vốn là Strategy Pattern). Tương tự, có lúc em suýt nhầm lẫn ghi chú (Note) của tác giả thành một mẫu thiết kế Decorator thực thụ. Từ đó, em rút ra bài học xương máu: ngay cả khi AI có nạp sẵn PDF, mình vẫn phải tự mở sách gốc ra kiểm tra lại số Item, phân định rõ ranh giới ngữ nghĩa, và quan trọng nhất là tự tay chạy code để thấy được những trade-off thực tế mà sách không thể nói hết.

Một bài học quan trọng khác mà em học được chính là mục đích cốt lõi của bài báo cáo này: sự khác biệt giữa kế thừa và composition. Trong lúc nghiên cứu, em cũng đã biết thêm những khái niệm thiết kế rất giá trị như Nguyên lý thay thế Liskov (LSP), các mẫu thiết kế Strategy, Decorator, cùng với nguyên lý Open/Closed (OCP) và Dependency Inversion (DIP).

Từ những kiến thức đó, em nhận thấy mình cần xem xét lại một thiết kế dựa trên kế thừa nếu rơi vào các trường hợp sau: cây kế thừa quá sâu, vi phạm quan hệ IS-A hoặc nguyên lý LSP, hoặc khi code trở nên quá phức tạp vì phải tạo quá nhiều lớp con.

Ngược lại, em sẽ ưu tiên sử dụng kế thừa khi: thực sự cần đa hình động, quan hệ IS-A và LSP đúng đắn, lớp cơ sở được thiết kế cẩn thận (có destructor ảo, **hợp đồng rõ ràng**), hoặc khi áp dụng Template Method pattern. Ngoài các trường hợp đó, em sẽ ưu tiên Composition hơn, nhưng không sử dụng một cách mù quáng, vì em đã hiểu rõ Composition cũng có những cái giá đánh đổi của riêng nó.

---

## Tài liệu tham khảo

**[1]** Sutter, H., & Alexandrescu, A. (2004). _C++ Coding Standards: 101 Rules, Guidelines, and Best Practices_. Addison-Wesley Professional. ISBN: 0-321-11358-6.

**[2]** Prata, S. (2012). _C++ Primer Plus_ (6th ed.). Addison-Wesley Professional. ISBN: 978-0-321-77640-2.

**[3]** Iglberger, K. (2022). _C++ Software Design: Design Principles and Patterns for High-Quality Software_. O'Reilly Media. ISBN: 978-1098113162.

**[4]** Meyers, S. (2005). _Effective C++: 55 Specific Ways to Improve Your Programs and Designs_ (3rd ed.). Addison-Wesley Professional. ISBN: 0-321-33487-6.

**[5]** Grimm, R. (2022). _C++ Core Guidelines Explained: Best Practices for Modern C++_. Addison-Wesley Professional. ISBN: 978-0136875673.

**[6]** Nguyễn Minh Huy. (2024). _Slide môn học Phương pháp Lập trình hướng đối tượng (OOP-01 đến OOP-10)_. Tài liệu bài giảng lưu hành nội bộ (thư mục `docs/slide/`).

---

## AI Use Statement

Em có dùng AI trong bài tập này.

- **Công cụ:** DeepSeek, NotebookLM, Antigravity (Gemini).
- **Cách sử dụng:** Em dùng NotebookLM để tra cứu nhanh các khái niệm trong tài liệu, dùng DeepSeek để chỉnh câu văn và định dạng, và dùng Antigravity (Gemini) để kiểm tra lại trích dẫn đối chiếu với sách gốc, rà lỗi kỹ thuật và kiểm tra tính nhất quán của báo cáo.

Em đã kiểm tra tất cả tài liệu tham khảo và chạy toàn bộ mã nguồn đã nộp. Phần 5 là bài viết của chính em.

Tên / MSSV / Ngày nộp: Ngô Huy Mạnh Tùng / 25120152 / 5/12/2026