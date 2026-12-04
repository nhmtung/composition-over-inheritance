# Báo cáo: Composition over Inheritance

---

> **Họ và tên:** Ngô Huy Mạnh Tùng
> **Lớp:** 25CTT2
> **MSSV:** 25120152

## Phần 1 – Khái niệm cơ bản

### 1. Kế thừa (Inheritance)

#### Kế thừa là gì?

Hãy hình dung bạn sinh ra trong một gia đình có sẵn gia sản: bạn không phải bắt đầu từ con số không. Kế thừa trong lập trình hướng đối tượng cũng vậy. Nó cho phép tạo một lớp mới (lớp dẫn xuất, _derived class_) dựa trên một lớp đã có (lớp cơ sở, _base class_). Lớp dẫn xuất dùng lại các thuộc tính và phương thức của lớp cơ sở, đồng thời thêm được phần riêng của mình [2]. Phần `private` của lớp cơ sở vẫn nằm trong đối tượng nhưng lớp dẫn xuất chỉ truy cập được qua giao diện `public` hoặc `protected`.

#### Kế thừa giải quyết vấn đề gì?

Mục đích chính là tái sử dụng mã nguồn, theo nguyên lý DRY (_Don't Repeat Yourself_) [3]. Thay vì copy-paste cùng một đoạn code vào nhiều lớp, ta đặt phần chung vào lớp cơ sở và để các lớp con kế thừa. Khi cần sửa, ta chỉ sửa một chỗ, nên việc bảo trì cũng nhẹ hơn.

#### Ví dụ

`Engineer` (Kỹ sư) và `Manager` (Quản lý) đều là nhân viên, đều cần `name`, `role`, `base_salary` và các hàm `getName()`, `getRole()`. Thay vì viết lại ở cả hai lớp, ta đặt chúng vào `Employee` rồi cho hai lớp kia kế thừa [2]. Sau này nếu công ty muốn thêm `department` cho mọi nhân viên, ta chỉ sửa ở `Employee`.

#### Ưu và nhược điểm của kế thừa

**Ưu điểm**

- **Tái sử dụng mã nguồn.** Phần chung được gom về một chỗ nên code gọn hơn, và khi nhiều người cùng làm một dự án thì dễ phối hợp hơn.
- **Đa hình (polymorphism).** Ta có thể coi `Engineer` hay `Manager` như một `Employee` và viết một hàm xử lý chung mà không cần biết chức vụ cụ thể. Trong C++, đây là nền tảng để dùng hàm ảo (_virtual function_) [2].

**Nhược điểm**

- **Liên kết chặt và lớp cơ sở mong manh (_fragile base class_).** Lớp con gắn chặt với lớp cha: sửa lớp cha có thể làm lớp con sai theo [1]. Vì vậy lớp cha phải được thiết kế kỹ ngay từ đầu.
- **Kế thừa hình thoi (_diamond inheritance_).** B và C cùng kế thừa A, rồi D kế thừa cả B lẫn C. Khi đó D chứa hai bản sao của A, một qua B và một qua C. Nếu D gọi một hàm khai báo ở A, trình biên dịch không biết gọi qua bản nào nên báo lỗi mơ hồ (_ambiguous_). Nếu A có dữ liệu thành viên, D còn mang hai bản dữ liệu đó, vừa tốn bộ nhớ vừa dễ lệch nhau. Java tránh vấn đề này bằng cách không cho đa kế thừa lớp (nhưng cho implement nhiều interface). C++ cho phép nhưng phải dùng kế thừa ảo (_virtual inheritance_) để chỉ giữ một bản A [4], [5].
- **Thiếu linh hoạt.** Lớp con phải nhận toàn bộ cấu trúc của lớp cha, kể cả phần nó không dùng.
- **Dễ bị lạm dụng.** Thấy hai lớp hơi giống nhau là cho kế thừa, lâu dần cây lớp sâu và rối, khó đọc, khó bảo trì [4].

#### Mối quan hệ IS-A

Lớp A có quan hệ IS-A với lớp B khi A là một trường hợp cụ thể của B. Một cách kiểm tra chặt hơn là tính thay thế: ở bất cứ chỗ nào đang dùng B, ta đưa A vào thay mà chương trình vẫn đúng [1], [4]. Chỉ khi điều này đúng thì kế thừa mới hợp lý.

- **Đúng:** `Banana` là một loại `Fruit`. Nó có cân nặng, calo như mọi loại trái cây, và thêm thuộc tính riêng như chỉ số vỏ chuối.
- **Sai:** `Lunch` (bữa trưa) có chứa một `Fruit`, nhưng bữa trưa không phải là trái cây. Nếu cho `Lunch` kế thừa `Fruit`, nó sẽ mang theo những thuộc tính vô nghĩa với một bữa ăn.
- **Sai nhưng dễ nhầm:** `Circle` có một `Point` làm tâm và một bán kính `r`. Về kỹ thuật ta có thể cho `Circle` kế thừa `Point`, nhưng về ngữ nghĩa `Circle` không phải là một `Point`, nó chỉ _có_ một `Point`.

Tóm lại, nếu B chỉ chứa A như một thành phần bên trong (quan hệ HAS-A) thì không nên dùng kế thừa.

---

### 2. Thành phần (Composition)

#### Composition là gì?

Nếu kế thừa giống như được thừa hưởng sẵn một gia tài, thì composition giống như tự lắp một cỗ máy từ các linh kiện rời. Về kỹ thuật, composition là cách thiết kế trong đó một lớp chứa một đối tượng của lớp khác làm thành viên dữ liệu, để dùng lại chức năng của đối tượng đó [2]. Trong C++, nó chỉ là khai báo một biến thành viên có kiểu là lớp khác, không có dấu `:` như kế thừa.

#### Ví dụ

`Car` có một `Engine`. Xe dùng động cơ để chạy, nhưng xe không phải là động cơ.

#### Composition khác kế thừa ở đâu?

Khác biệt nằm ở bản chất của quan hệ:

- **Inheritance (IS-A):** lớp con là một trường hợp đặc biệt của lớp cha và nhận toàn bộ giao diện của lớp cha.
- **Composition (HAS-A):** lớp chứa _có_ một lớp thành phần và chỉ gọi những hàm nó cần.

Vì lớp chứa chỉ phụ thuộc vào giao diện của thành phần, ta có thể thay thành phần này bằng thành phần khác cùng giao diện, giống như đổi các khối LEGO, mà không phải sửa lớp chứa [3].

#### Quan hệ HAS-A

Lớp A có quan hệ HAS-A với lớp B khi A sở hữu B như một thành viên dữ liệu. Đây là cách hiện thực composition trong C++ [2].

- `Bank` có `Money money;`: ngân hàng chứa tiền.
- `Stack` có `Array arr;`: ngăn xếp dùng mảng để lưu trữ.

Lớp chứa không kế thừa giao diện của thành phần. `Bank` không cần biết `Money` được cài đặt thế nào, chỉ gọi những hàm cần dùng. Nhờ đó chi tiết bên trong được che giấu và các lớp tách biệt nhau hơn [2], [3].

#### Composition hỗ trợ tái sử dụng mã như thế nào?

Xét một game bóng đá như FC Online. Lớp `Player` chứa một thành phần `InputHandler` để đọc tín hiệu điều khiển. Hàm `shoot()` chỉ viết một lần trong `Player`. Người chơi dùng bàn phím hay tay cầm thì ta gắn `KeyboardInput` hoặc `ControllerInput` vào cầu thủ, còn logic sút bóng không phải viết lại cho từng thiết bị [3].

```cpp
class InputHandler {            // giao diện chung
public:
    virtual ~InputHandler() = default;
    virtual bool shootPressed() = 0;
};

class Player {
    std::unique_ptr<InputHandler> input;   // HAS-A
public:
    explicit Player(std::unique_ptr<InputHandler> in) : input(std::move(in)) {}
    void update() { if (input->shootPressed()) shoot(); }
    void shoot();                          // viết một lần
};
```

Cách này giúp code gọn, dễ mở rộng (thêm thiết bị mới chỉ cần thêm một lớp `InputHandler`), và logic `shoot()` đã kiểm thử vẫn dùng lại được. Lưu ý rằng muốn đổi thành phần lúc chạy thì lớp chứa phải giữ nó qua con trỏ tới một giao diện, như `unique_ptr<InputHandler>` ở trên. Nếu chỉ là một biến thành viên thông thường thì kiểu của nó đã cố định từ lúc biên dịch.

---

### 3. So sánh Composition và Inheritance

| Tiêu chí | Kế thừa (Inheritance) | Thành phần (Composition) |
|---|---|---|
| Tái sử dụng mã | Nhận toàn bộ từ lớp cha, kể cả phần không cần, nên tiện nhưng kéo theo cả phần thừa [2]. | Chỉ gọi những hàm cần dùng từ thành phần, nên lấy đúng thứ mình cần [2]. |
| Độ gắn kết | Chặt: lớp con phụ thuộc vào cấu trúc bên trong của lớp cha, cha đổi thì con dễ hỏng [1]. | Lỏng: lớp chứa chỉ cần biết giao diện của thành phần, không cần biết bên trong [3]. |
| Tính linh hoạt | Thấp: quan hệ cha–con cố định lúc biên dịch, không đổi được khi chạy [1], [4]. | Cao: nếu giữ thành phần qua con trỏ hoặc giao diện thì có thể thay lúc chạy [3]. |
| Khả năng mở rộng | Mở rộng theo chiều dọc: thêm biến thể là thêm lớp con, dễ bùng nổ số lớp [4]. | Mở rộng theo chiều ngang: thêm hoặc thay thành phần mà không sửa code cũ [3], [5]. |
| Khả năng bảo trì | Cây càng sâu càng khó sửa, lỗi ở lớp cha có thể lan xuống nhiều lớp con [1]. | Các lớp tách rời nên sửa một thành phần ít ảnh hưởng chỗ khác [3]. |
| Kiểm thử | Khó cô lập: test lớp con thường phải kéo theo cả lớp cha [3]. | Dễ cô lập: thay thành phần thật bằng đối tượng giả (_mock_) để test lớp chứa [3], [5]. |

---

### 4. Nguyên lý "Composition over Inheritance"

#### Nguyên lý này nghĩa là gì?

Đây là nguyên lý thiết kế khuyên ưu tiên composition hơn kế thừa. Sutter và Alexandrescu đặt nó thành Item 34 trong _C++ Coding Standards_ với tên "Prefer composition to inheritance" [1]. Nó không phải luật bắt buộc mà là lời khuyên thiết kế: gặp bài toán thì nghĩ đến composition trước, chỉ dùng kế thừa khi thật sự cần.

#### Tại sao nên ưu tiên?

Khi viết `class Con : public Cha`, ta như đã ký một "khế ước" dài hạn: Con phải chấp nhận toàn bộ giao diện của Cha, và nếu Cha đổi thì Con có thể sai theo [1]. Composition ràng buộc ít hơn: lớp chứa chỉ phụ thuộc vào giao diện của thành phần nên có thể đổi "nội tạng" bên trong mà giao diện bên ngoài không đổi [3].

#### Nó giúp tránh những vấn đề gì?

1. Lạm dụng kế thừa cho quan hệ không phải IS-A (ví dụ `Lunch` kế thừa `Fruit`), tạo ra lớp có nhiều phương thức vô nghĩa [4].
2. Cây phân cấp quá sâu, khó đọc và khó gỡ lỗi [4].
3. Phụ thuộc chặt: chỉ sửa một dòng ở lớp tổ tiên cũng có thể làm hỏng cả nhóm lớp con bên dưới [1].

#### Có phải không bao giờ nên dùng kế thừa?

Không. Cũng trong _C++ Coding Standards_, Item 37 nhấn mạnh rằng nên kế thừa để được tái sử dụng (_to be reused_) chứ không phải chỉ để tái sử dụng code [1]. Kế thừa vẫn phù hợp khi:

- Quan hệ IS-A thật sự đúng, tức lớp con thay thế được lớp cha ở mọi nơi [1], [4].
- Cần đa hình. Ví dụ có danh sách `PhuongTienGiaoThong` và muốn gọi `diChuyen()` mà không cần biết đó là xe hơi, xe đạp hay máy bay; lúc này kế thừa kết hợp hàm ảo là cần thiết [2], [5].
- Lớp cha được thiết kế cẩn thận và có tài liệu rõ ràng để tránh _fragile base class_ [4].

Nếu chỉ cần tái sử dụng code, hãy chọn composition trước. Nếu cần phân cấp và đa hình, dùng kế thừa.

---

## Phần 2 – Ví dụ thực tế

---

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

- **Vi phạm nguyên lý IS-A và LSP (Liskov Substitution Principle):** Một `Shortcut` trỏ tới `Folder` **không phải là** một `Folder` (`Shortcut` không chứa `listItem`, kích thước luôn cố định `1 KB` thay vì tổng kích thước thư mục đích). Nếu cho `Shortcut` kế thừa `Folder` hoặc `File`, các phương thức như `addItem()` hoặc `getType()` sẽ trở nên vô nghĩa hoặc gây sai lệch hành vi.
- **Bùng nổ lớp con (Subclass Explosion):** Khi cần thêm `ShortcutToFile`, `ShortcutToFolder`, `ShortcutToDisk`, hoặc kết hợp `ReadOnlyFolder`, `CompressedFolder`, số lượng lớp con tăng theo cấp số nhân.
- **Khớp nối chặt (Tight Coupling) với lớp cha:** Nếu `ContainerItem` thay đổi cách lưu trữ hoặc tính `getSize()`, cả `Folder` và `Disk` đều bị ảnh hưởng trực tiếp dù `Disk` còn có logic `capacity_` và `getFreeSpace()` riêng.

#### 4. Thiết kế dựa trên Composition

Thay vì dùng kế thừa đa tầng để tái sử dụng hành vi chứa phần tử, thiết kế thực tế trong `src/Example1_FileSystem` sử dụng **Composition (`HAS-A`)** kết hợp với một giao diện trừu tượng chung `FSItem`:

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

![[Example_1.png]]

#### 5. So sánh hai phương pháp và chi phí đánh đổi

| Tiêu chí | Dựa trên kế thừa | Dựa trên Composition (`Example1_FileSystem`) |
| :--- | :--- | :--- |
| **Quan hệ mô hình** | Ép buộc `IS-A` cho cả `Shortcut` và `Container` | `FSItem` làm giao diện chung; `Disk`, `Folder`, `Shortcut` dùng `HAS-A` |
| **Tính linh hoạt** | Khó mở rộng loại `Shortcut` mới | `Shortcut` trỏ tới bất kỳ `FSItem*` nào (kể cả `nullptr`) |
| **Quản lý bộ nhớ** | Dễ rò rỉ hoặc xóa nhầm nếu không phân rõ sở hữu | Rõ ràng: `Disk`/`Folder` sở hữu `listItem`, `Shortcut` chỉ tham chiếu `source_` |

**Chi phí đánh đổi của Composition:**

- **Trùng lặp logic ủy quyền (Boilerplate Delegation):** Cả `Disk` và `Folder` đều tự quản lý `std::vector<FSItem*> listItem` và hàm `addItem()`, `getSize()` lặp lại logic duyệt vector.
- **Quản lý vòng đời con trỏ (Ownership Complexity):** Vì `Shortcut` giữ `const FSItem* source_` (non-owning pointer) trong khi `Folder`/`Disk` giữ owning pointer, lập trình viên phải tự đảm bảo `source_` không bị `delete` trước `Shortcut` (tránh dangling pointer).

---

### Ví dụ 2: Quản lý nhân viên (Employee Management)

#### 1. Bài toán nghiệp vụ

Hệ thống quản lý nhân sự của một công ty (`Company`) cần lưu trữ danh sách nhân viên (`Employee`), mô tả công việc của từng người (`describeWork`) và tính tổng quỹ lương (`getTotalSalary`). Hiện tại công ty có 2 vai trò: `Engineer` (lương dựa trên `base_salary_`, `time_`, `bonus_rate_`) và `Manager` (lương dựa trên `base_salary_`, `size_`, `bonus_rate_`).

**Yêu cầu mở rộng trong tương lai:**

- Một nhân viên có thể **chuyển đổi vai trò lúc runtime** (ví dụ: một `Engineer` được thăng chức lên `Manager`, hoặc kiêm nhiệm `TechLead`).
- Bổ sung nhiều chính sách tính lương/thưởng độc lập (theo giờ làm thêm, theo quy mô team, theo dự án) mà không cần tạo thêm nhiều lớp nhân viên mới.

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

Ở cấp độ hệ thống, `Company` đã sử dụng Composition (`HAS-A`) khi sở hữu `std::vector<Employee*> empList` để tính `getTotalSalary()` và gọi `describeAllEmployee()`. Nếu mở rộng sâu hơn bằng Composition cho chính `Employee`, ta có thể tách phần vai trò/cách tính lương thành một interface `WorkRole` (hoặc `SalaryPolicy`) để `Employee` **HAS-A** `WorkRole` và thay đổi được lúc runtime.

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
        -role_: WorkRole*
        +setRole(role: WorkRole*) void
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
    Employee o-- "1" WorkRole : role_
    WorkRole <|.. EngineerRole
    WorkRole <|.. ManagerRole
```

**Code cốt lõi thực tế (`src/Example2_Employee/include/company.h` & `employee.h`):**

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

**Kết quả chạy thực tế (`Example2_Employee`):**

![[Example_2.png]]

#### 5. So sánh và chi phí đánh đổi

| Tiêu chí | Dựa trên kế thừa (`Engineer` / `Manager`) | Dựa trên Composition (`Employee` HAS-A `WorkRole`) |
| :--- | :--- | :--- |
| **Đổi vai trò runtime** | Không thể (gắn cứng với class) | Dễ dàng qua `setRole()` |
| **Độ phức tạp ban đầu** | Đơn giản, ít file | Nhiều file/interface hơn |

**Chi phí đánh đổi của Composition:**

- **Over-engineering với bài toán nhỏ:** Khi công ty chỉ có 2 vai trò cố định là `Engineer` và `Manager` (như trong `Example2_Employee`), việc tách thêm `WorkRole` interface làm tăng số lượng class và file header không cần thiết.
- **Boilerplate delegation:** `Employee` phải viết các hàm chuyển tiếp (`getRole()`, `getSalary()`, `describeWork()`) sang `role_`.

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
    class EncryptedReminderSharedNote

    Note <|-- EncryptedNote
    Note <|-- ReminderNote
    Note <|-- SharedNote
    EncryptedNote <|-- EncryptedReminderNote
    EncryptedNote <|-- EncryptedSharedNote
    EncryptedReminderNote <|-- EncryptedReminderSharedNote
```

#### 3. Hạn chế và vấn đề tiềm ẩn

- **Bùng nổ lớp con (Subclass Explosion):** Với $N$ tính năng độc lập, số lượng lớp con cần tạo lên tới $2^N - 1$ (chỉ 3 tính năng đã cần 7 lớp con; nếu thêm `Pinned`, `Archived`, `Tagged` sẽ thành hàng chục lớp).
- **Trùng lặp code (Code Duplication):** Logic mã hóa phải lặp lại ở `EncryptedNote`, `EncryptedReminderNote`, `EncryptedSharedNote`...
- **Không thể thay đổi hành vi lúc runtime:** Một `Note` bình thường không thể tự biến thành `EncryptedReminderNote` khi đang chạy chương trình.

#### 4. Thiết kế dựa trên Composition

Áp dụng Composition (`HAS-A`): lớp `Note` giữ các thành phần tính năng tùy chọn thông qua các interface độc lập (`IEncryption`, `IReminder`, `ISharing`) hoặc danh sách `INoteFeature`. Nhờ đó, mỗi tính năng được đóng gói riêng và có thể gắn/gỡ linh hoạt lúc runtime.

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
| **Số lượng lớp với $N$ tính năng** | $2^N$ lớp | $1 + N$ lớp (tuyến tính) |
| **Thay đổi lúc runtime** | Không thể | Bật/tắt dễ dàng qua setter (`nullptr` hoặc instance) |
| **Tái sử dụng** | Trùng lặp code giữa các tổ hợp | Mỗi tính năng viết 1 lần, dùng lại mọi nơi |

**Chi phí đánh đổi của Composition:**

- **Tăng số lượng interface và boilerplate:** Phải định nghĩa nhiều interface nhỏ (`IEncryption`, `IReminder`, `ISharing`) và kiểm tra `nullptr` trước khi gọi trong `Note`.
- **Chi phí khởi tạo & quản lý đối tượng:** Cần cơ chế quản lý vòng đời (smart pointers hoặc dependency injection) cho các thành phần được gắn vào `Note`, làm code ban đầu dài hơn so với việc kế thừa đơn giản.

---

## Phần 3 – Vấn đề thiết kế và tái cấu trúc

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

**Fragile Base Class Problem** xảy ra khi một thay đổi nhỏ ở lớp cơ sở làm hỏng các lớp con. Kế thừa tạo ra liên kết chặt giữa cha và con: lớp con không chỉ phụ thuộc vào giao diện `public` của cha, mà thường còn phụ thuộc vào dữ liệu `protected` và cả chi tiết cài đặt bên trong.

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

Kế thừa chỉ hợp lý khi lớp con thật sự **là một** lớp cha và có thể thay thế lớp cha ở mọi nơi. Một lỗi thường gặp là dùng kế thừa cho quan hệ thực chất là **có một** (HAS-A).

Trong ví dụ File System, mô hình hóa shortcut như lớp con của `Folder` vi phạm nguyên lý thay thế Liskov (Liskov Substitution Principle – LSP):

```cpp
class ShortcutToFolder : public Folder {
public:
    explicit ShortcutToFolder(const std::string& name, const Folder* target)
        : Folder(name), target_(target) {}

    int getSize() const override { return 1; } // shortcut 1 KB
private:
    const Folder* target_;
};
```

Một test như sau sẽ thất bại:

```cpp
TEST(FileSystemTest, ShortcutToFolderBehavesLikeFolder) {
    Folder target("target");
    target.addItem(new File("a.txt", 10));

    ShortcutToFolder shortcut("link", &target);
    shortcut.addItem(new File("b.txt", 20));

    EXPECT_EQ(shortcut.getSize(), 30); // thất bại: shortcut trả về 1
}
```

Shortcut thừa hưởng `addItem()` vì nó là `Folder`, nhưng thêm phần tử vào shortcut là vô nghĩa. Đây là vi phạm IS-A/LSP rõ ràng: `ShortcutToFolder` không thể thay thế `Folder` mà không làm sai lệch hành vi mong đợi.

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

Với \(N\) tính năng độc lập, số lớp con cần tạo là \(2^N - 1\):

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
    note.disableEncryption(); // lỗi biên dịch: không có thành viên này
    EXPECT_EQ(note.displayText(), "secret: hello");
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

Composition biến một cây kế thừa tăng theo cấp số nhân thành một tập hợp tuyến tính các đối tượng tính năng nhỏ, độc lập và dễ kiểm thử.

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

## Phần 4 – Tư duy phản biện và trade-offs

---

## Phần 5 – Kết luận cá nhân

---

## Tài liệu tham khảo

**[1]** Sutter, H., & Alexandrescu, A. (2004). _C++ Coding Standards: 101 Rules, Guidelines, and Best Practices_. Addison-Wesley Professional. ISBN: 0-321-11358-6.

**[2]** Prata, S. (2012). _C++ Primer Plus_ (6th ed.). Addison-Wesley Professional. ISBN: 978-0-321-77640-2.

**[3]** Iglberger, K. (2022). _C++ Software Design: Design Principles and Patterns for High-Quality Software_. O'Reilly Media. ISBN: 978-1098113162.

**[4]** Meyers, S. (2005). _Effective C++: 55 Specific Ways to Improve Your Programs and Designs_ (3rd ed.). Addison-Wesley Professional. ISBN: 0-321-33487-6.

**[5]** Grimm, R. (2022). _C++ Core Guidelines Explained: Best Practices for Modern C++_. Addison-Wesley Professional. ISBN: 978-0136875673.

---

## AI Use Statement

Em có dùng AI trong bài tập này.

- **Công cụ:** DeepSeek, NotebookLM và Claude.
- **Cách sử dụng:** Em dùng NotebookLM để tra cứu nhanh các khái niệm trong tài liệu. Em dùng DeepSeek để chỉnh câu văn và định dạng. 

Tên / MSSV / Ngày nộp: Ngô Huy Mạnh Tùng / 25120152 / [Ngày nộp]