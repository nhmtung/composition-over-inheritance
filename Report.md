# Báo cáo: Composition over Inheritance
--- 

> **Họ và tên:** Ngô Huy Mạnh Tùng 
> **Lớp:** 25CTT2 
> **MSSV:** 25120152

## Phần 1 – Khái niệm cơ bản

### 1. Kế thừa (Inheritance)

**Kế thừa là gì?**

Hãy hình dung bạn sinh ra trong một gia đình có sẵn gia sản: bạn không phải bắt đầu từ con số không. Kế thừa trong lập trình hướng đối tượng cũng vậy. Nó cho phép tạo một lớp mới (lớp dẫn xuất, _derived class_) dựa trên một lớp đã có (lớp cơ sở, _base class_). Lớp dẫn xuất dùng lại các thuộc tính và phương thức của lớp cơ sở, đồng thời thêm được phần riêng của mình [2]. Phần `private` của lớp cơ sở vẫn nằm trong đối tượng nhưng lớp dẫn xuất chỉ truy cập được qua giao diện `public` hoặc `protected`.

**Kế thừa giải quyết vấn đề gì?**

Mục đích chính là tái sử dụng mã nguồn, theo nguyên lý DRY (_Don't Repeat Yourself_) [3]. Thay vì copy-paste cùng một đoạn code vào nhiều lớp, ta đặt phần chung vào lớp cơ sở và để các lớp con kế thừa. Khi cần sửa, ta chỉ sửa một chỗ, nên việc bảo trì cũng nhẹ hơn.

**Ví dụ.** `Engineer` (Kỹ sư) và `Manager` (Quản lý) đều là nhân viên, đều cần `name`, `role`, `base_salary` và các hàm `getName()`, `getRole()`. Thay vì viết lại ở cả hai lớp, ta đặt chúng vào `Employee` rồi cho hai lớp kia kế thừa [2]. Sau này nếu công ty muốn thêm `department` cho mọi nhân viên, ta chỉ sửa ở `Employee`.

### Ưu và nhược điểm của kế thừa

**Ưu điểm**

- **Tái sử dụng mã nguồn.** Phần chung được gom về một chỗ nên code gọn hơn, và khi nhiều người cùng làm một dự án thì dễ phối hợp hơn.
- **Đa hình (polymorphism).** Ta có thể coi `Engineer` hay `Manager` như một `Employee` và viết một hàm xử lý chung mà không cần biết chức vụ cụ thể. Trong C++, đây là nền tảng để dùng hàm ảo (_virtual function_) [2].

**Nhược điểm**

- **Liên kết chặt và lớp cơ sở mong manh (_fragile base class_).** Lớp con gắn chặt với lớp cha: sửa lớp cha có thể làm lớp con sai theo [1]. Vì vậy lớp cha phải được thiết kế kỹ ngay từ đầu.
- **Kế thừa hình thoi (_diamond inheritance_).** B và C cùng kế thừa A, rồi D kế thừa cả B lẫn C. Khi đó D chứa hai bản sao của A, một qua B và một qua C. Nếu D gọi một hàm khai báo ở A, trình biên dịch không biết gọi qua bản nào nên báo lỗi mơ hồ (_ambiguous_). Nếu A có dữ liệu thành viên, D còn mang hai bản dữ liệu đó, vừa tốn bộ nhớ vừa dễ lệch nhau. Java tránh vấn đề này bằng cách không cho đa kế thừa lớp (nhưng cho implement nhiều interface). C++ cho phép nhưng phải dùng kế thừa ảo (_virtual inheritance_) để chỉ giữ một bản A [4], [5].
- **Thiếu linh hoạt.** Lớp con phải nhận toàn bộ cấu trúc của lớp cha, kể cả phần nó không dùng.
- **Dễ bị lạm dụng.** Thấy hai lớp hơi giống nhau là cho kế thừa, lâu dần cây lớp sâu và rối, khó đọc, khó bảo trì [4].

**Mối quan hệ IS-A**

Lớp A có quan hệ IS-A với lớp B khi A là một trường hợp cụ thể của B. Một cách kiểm tra chặt hơn là tính thay thế: ở bất cứ chỗ nào đang dùng B, ta đưa A vào thay mà chương trình vẫn đúng [1], [4]. Chỉ khi điều này đúng thì kế thừa mới hợp lý.

- **Đúng:** `Banana` là một loại `Fruit`. Nó có cân nặng, calo như mọi loại trái cây, và thêm thuộc tính riêng như chỉ số vỏ chuối.
- **Sai:** `Lunch` (bữa trưa) có chứa một `Fruit`, nhưng bữa trưa không phải là trái cây. Nếu cho `Lunch` kế thừa `Fruit`, nó sẽ mang theo những thuộc tính vô nghĩa với một bữa ăn.
- **Sai nhưng dễ nhầm:** `Circle` có một `Point` làm tâm và một bán kính `r`. Về kỹ thuật ta có thể cho `Circle` kế thừa `Point`, nhưng về ngữ nghĩa `Circle` không phải là một `Point`, nó chỉ _có_ một `Point`.

Tóm lại, nếu B chỉ chứa A như một thành phần bên trong (quan hệ HAS-A) thì không nên dùng kế thừa.

---

### 2. Thành phần (Composition)

**Composition là gì?**

Nếu kế thừa giống như được thừa hưởng sẵn một gia tài, thì composition giống như tự lắp một cỗ máy từ các linh kiện rời. Về kỹ thuật, composition là cách thiết kế trong đó một lớp chứa một đối tượng của lớp khác làm thành viên dữ liệu, để dùng lại chức năng của đối tượng đó [2]. Trong C++, nó chỉ là khai báo một biến thành viên có kiểu là lớp khác, không có dấu `:` như kế thừa.

**Ví dụ.** `Car` có một `Engine`. Xe dùng động cơ để chạy, nhưng xe không phải là động cơ.

**Composition khác kế thừa ở đâu?**

Khác biệt nằm ở bản chất của quan hệ:

- **Inheritance (IS-A):** lớp con là một trường hợp đặc biệt của lớp cha và nhận toàn bộ giao diện của lớp cha.
- **Composition (HAS-A):** lớp chứa _có_ một lớp thành phần và chỉ gọi những hàm nó cần.

Vì lớp chứa chỉ phụ thuộc vào giao diện của thành phần, ta có thể thay thành phần này bằng thành phần khác cùng giao diện, giống như đổi các khối LEGO, mà không phải sửa lớp chứa [3].

**Quan hệ HAS-A**

Lớp A có quan hệ HAS-A với lớp B khi A sở hữu B như một thành viên dữ liệu. Đây là cách hiện thực composition trong C++ [2].

- `Bank` có `Money money;`: ngân hàng chứa tiền.
- `Stack` có `Array arr;`: ngăn xếp dùng mảng để lưu trữ.

Lớp chứa không kế thừa giao diện của thành phần. `Bank` không cần biết `Money` được cài đặt thế nào, chỉ gọi những hàm cần dùng. Nhờ đó chi tiết bên trong được che giấu và các lớp tách biệt nhau hơn [2], [3].

**Composition hỗ trợ tái sử dụng mã như thế nào?**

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

|   |   |   |
|---|---|---|
|Tiêu chí|Kế thừa (Inheritance)|Thành phần (Composition)|
|Tái sử dụng mã|Nhận toàn bộ từ lớp cha, kể cả phần không cần, nên tiện nhưng kéo theo cả phần thừa [2].|Chỉ gọi những hàm cần dùng từ thành phần, nên lấy đúng thứ mình cần [2].|
|Độ gắn kết|Chặt: lớp con phụ thuộc vào cấu trúc bên trong của lớp cha, cha đổi thì con dễ hỏng [1].|Lỏng: lớp chứa chỉ cần biết giao diện của thành phần, không cần biết bên trong [3].|
|Tính linh hoạt|Thấp: quan hệ cha–con cố định lúc biên dịch, không đổi được khi chạy [1], [4].|Cao: nếu giữ thành phần qua con trỏ hoặc giao diện thì có thể thay lúc chạy [3].|
|Khả năng mở rộng|Mở rộng theo chiều dọc: thêm biến thể là thêm lớp con, dễ bùng nổ số lớp [4].|Mở rộng theo chiều ngang: thêm hoặc thay thành phần mà không sửa code cũ [3], [5].|
|Khả năng bảo trì|Cây càng sâu càng khó sửa, lỗi ở lớp cha có thể lan xuống nhiều lớp con [1].|Các lớp tách rời nên sửa một thành phần ít ảnh hưởng chỗ khác [3].|
|Kiểm thử|Khó cô lập: test lớp con thường phải kéo theo cả lớp cha [3].|Dễ cô lập: thay thành phần thật bằng đối tượng giả (_mock_) để test lớp chứa [3], [5].|

---

### 4. Nguyên lý “Composition over Inheritance”

**Nguyên lý này nghĩa là gì?**

Đây là nguyên lý thiết kế khuyên ưu tiên composition hơn kế thừa. Sutter và Alexandrescu đặt nó thành Item 34 trong _C++ Coding Standards_ với tên “Prefer composition to inheritance” [1]. Nó không phải luật bắt buộc mà là lời khuyên thiết kế: gặp bài toán thì nghĩ đến composition trước, chỉ dùng kế thừa khi thật sự cần.

**Tại sao nên ưu tiên?**

Khi viết `class Con : public Cha`, ta như đã ký một “khế ước” dài hạn: Con phải chấp nhận toàn bộ giao diện của Cha, và nếu Cha đổi thì Con có thể sai theo [1]. Composition ràng buộc ít hơn: lớp chứa chỉ phụ thuộc vào giao diện của thành phần nên có thể đổi “nội tạng” bên trong mà giao diện bên ngoài không đổi [3].

**Nó giúp tránh những vấn đề gì?**

1. Lạm dụng kế thừa cho quan hệ không phải IS-A (ví dụ `Lunch` kế thừa `Fruit`), tạo ra lớp có nhiều phương thức vô nghĩa [4].
2. Cây phân cấp quá sâu, khó đọc và khó gỡ lỗi [4].
3. Phụ thuộc chặt: chỉ sửa một dòng ở lớp tổ tiên cũng có thể làm hỏng cả nhóm lớp con bên dưới [1].

**Có phải không bao giờ nên dùng kế thừa?**

Không. Cũng trong _C++ Coding Standards_, Item 37 nhấn mạnh rằng nên kế thừa để được tái sử dụng (_to be reused_) chứ không phải chỉ để tái sử dụng code [1]. Kế thừa vẫn phù hợp khi:

- Quan hệ IS-A thật sự đúng, tức lớp con thay thế được lớp cha ở mọi nơi [1], [4].
- Cần đa hình. Ví dụ có danh sách `PhuongTienGiaoThong` và muốn gọi `diChuyen()` mà không cần biết đó là xe hơi, xe đạp hay máy bay; lúc này kế thừa kết hợp hàm ảo là cần thiết [2], [5].
- Lớp cha được thiết kế cẩn thận và có tài liệu rõ ràng để tránh _fragile base class_ [4].

Nếu chỉ cần tái sử dụng code, hãy chọn composition trước. Nếu cần phân cấp và đa hình, dùng kế thừa.

---

## Phần 2 – Ví dụ thực tế

---

## Phần 3 – Vấn đề thiết kế và refactoring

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
- **Cách sử dụng:** Em dùng NotebookLM để tra cứu nhanh các khái niệm trong tài liệu. Em dùng DeepSeek để chỉnh câu văn và định dạng. Em dùng Claude để rà soát lỗi kỹ thuật, kiểm tra việc gắn trích dẫn và đề xuất cách viết lại Phần 1; sau đó em tự đọc lại và chỉnh theo cách hiểu của mình.

Tên / MSSV / Ngày nộp: Ngô Huy Mạnh Tùng / 25120152 / [Ngày nộp]