# BÁO CÁO: COMPOSITION OVER INHERITANCE

> **Họ và tên:** Ngô Huy Mạnh Tùng  
> **Lớp:** 25CTT2  
> **MSSV:** 25120152  
> **Môn học:** Lập trình hướng đối tượng (OOP)

---

## PHẦN 1 – KHÁI NIỆM CƠ BẢN (Đã hoàn thiện)

### 1. Kế thừa (Inheritance)

**Kế thừa là gì?**  
Hãy tưởng tượng bạn sinh ra trong một gia đình tỷ phú và được thừa hưởng một gia sản khổng lồ. Bạn có sẵn mọi thứ trong tay mà không cần phải bắt đầu từ con số không, không cần phải vất vả khởi nghiệp hay tích lũy tài sản.Trong lập trình hướng đối tượng, **kế thừa (inheritance)** hoạt động theo nguyên lý y hệt như vậy. Nó cho phép ta tạo ra một lớp mới (gọi là **lớp dẫn xuất** - derived class) dựa trên một lớp đã có (gọi là **lớp cơ sở** - base class). Lớp dẫn xuất sẽ thừa hưởng toàn bộ thuộc tính và phương thức của lớp đã có, đồng thời còn có thể bổ sung thêm những thuộc tính và phương thức riêng.

**Kế thừa giải quyết vấn đề gì?**  
Mục đích chính của kế thừa là **tái sử dụng mã nguồn** (code reuse), tuân theo nguyên lý **DRY (Don't Repeat Yourself)**. Thay vì copy-paste những đoạn code giống hệt nhau ở nhiều nơi, ta gom các thuộc tính và phương thức dùng chung đó vào một **lớp cơ sở (base class)**. Các lớp con chỉ cần kế thừa lớp cơ sở này là có thể sử dụng lại chúng mà không phải viết lại. Cách làm này giúp tiết kiệm thời gian lập trình và việc bảo trì, sửa đổi sau này sẽ trở nên dễ dàng hơn.

**Ví dụ:** Ta có lớp `Engineer` (Kỹ sư) và `Manager` (Quản lý) là hai trường hợp đặc biệt của lớp `Employee` (Nhân viên). Cả hai lớp này đều cần có các thuộc tính như `name`, `role`, `base_salary` và các phương thức như `getName()`, `getRole()`. Thay vì phải định nghĩa lại toàn bộ những thành phần này ở cả hai lớp, ta chỉ cần đặt chúng vào lớp `Employee` và để `Engineer`, `Manager` kế thừa lại. Nhờ vậy, nếu sau này công ty muốn thêm thuộc tính `department` (phòng ban) cho toàn bộ nhân viên, ta cũng chỉ cần sửa ở duy nhất lớp `Employee`. 

**Ưu và nhược điểm:**
- **Ưu điểm:** Tái sử dụng mã nguồn cực nhanh. Hỗ trợ tính đa hình (polymorphism) mạnh mẽ, cho phép ta thao tác trên một mảng các đối tượng lớp cha nhưng thực thi hành vi cụ thể của lớp con (thông qua hàm ảo - virtual functions). Hỗ trợ tính mô-đun (modularity).
- **Nhược điểm:** Sự gắn kết chặt chẽ (Tight coupling). Cuốn _C++ Coding Standards_ đã cảnh báo rằng kế thừa là mối quan hệ ràng buộc chặt thứ hai trong C++ (chỉ sau friend). Khi lớp cha thay đổi, lớp con có thể bị "gãy" theo (Fragile Base Class Problem). Ngoài ra, nó dễ bị lạm dụng, tạo ra những cây phân cấp sâu và phức tạp.
    

**Mối quan hệ IS-A (Là một):**  
Theo cuốn _C++ Primer Plus_, kế thừa công khai (public inheritance) chỉ thực sự đúng khi tồn tại mối quan hệ **"Là một" (IS-A)**.

- **Đúng:** Chuối (`Banana`) **là một** loại trái cây (`Fruit`). Nó có cân nặng, calo và có thêm chỉ số vỏ chuối.
    
- **Sai:** Bữa trưa (`Lunch`) **có** một quả `Fruit`, nhưng bữa trưa **không phải là** trái cây. Đừng cho `Lunch` kế thừa `Fruit` chỉ để chứa quả táo bên trong!
    
- **Sai:** Luật sư (`Lawyer`) không phải là cá mập (`Shark`), dù người ta hay ví von thế.
    

Tóm lại, đừng dùng kế thừa cho các quan hệ "có một" (HAS-A), "được triển khai bằng" (is-implemented-as) hay "sử dụng" (uses-a).

---

### 2. Thành phần (Composition)

**Composition là gì?**  
Nếu Kế thừa là "sinh ra từ", thì Composition (quan hệ thành phần/hợp thành) là **"lắp ghép"**. Đây là cách thiết kế mà trong đó một lớp chứa một đối tượng của lớp khác làm thành viên dữ liệu. Thay vì kế thừa, lớp mới "sở hữu" một đối tượng và sử dụng nó để hoàn thành công việc.

Trong code C++, nó đơn giản chỉ là việc khai báo một biến thành viên có kiểu dữ liệu là một lớp khác, chứ không phải dùng dấu `:` để kế thừa. Ví dụ: Một chiếc xe hơi (`Car`) **có một** động cơ (`Engine`). Bạn lắp động cơ vào xe, chứ chiếc xe không phải là động cơ.

**Composition khác Inheritance như thế nào?**  
Sự khác biệt lớn nhất nằm ở bản chất quan hệ và cách tái sử dụng:

- **Inheritance (IS-A):** Lớp con _là_ lớp cha. Kế thừa toàn bộ (White-box reuse). Không thể loại bỏ những thứ không cần thiết.
    
- **Composition (HAS-A):** Lớp chứa _có_ lớp thành phần. Nó chỉ dùng những gì cần dùng (Black-box reuse).
    

Composition linh hoạt hơn rất nhiều vì bạn có thể dễ dàng "tháo" thành phần cũ và "lắp" thành phần mới (miễn là chúng cùng giao diện) mà không làm ảnh hưởng đến bản chất của lớp chứa.

**Quan hệ HAS-A (Có một):**  
Theo _C++ Primer Plus_, HAS-A nghĩa là "có một". Lớp A có một đối tượng của lớp B bên trong nó.

- Lớp `Lunch` có thành viên `Fruit fruit;` -> Bữa trưa có một loại trái cây.
    
- Lớp `Stack` (ngăn xếp) có thành viên `Array arr;` -> Ngăn xếp dùng mảng để lưu trữ.  
    Điều quan trọng: Lớp chứa **không kế thừa** giao diện của lớp thành phần. Nó chỉ dùng những gì cần thiết, giúp che giấu đi chi tiết triển khai bên trong.
    

**Composition hỗ trợ tái sử dụng mã như thế nào?**  
Composition là một "bậc thầy" về tái sử dụng. Bạn không cần viết lại code của `Array`, chỉ cần khai báo một biến `Array` bên trong `Stack`. Điều tuyệt vời là bạn có thể thay đổi "ruột" của `Stack` bất cứ lúc nào (ví dụ chuyển từ `Array` sang `LinkedList`) mà giao diện bên ngoài (các hàm push, pop) vẫn giữ nguyên. Code vừa linh hoạt, vừa dễ bảo trì, lại vừa tái sử dụng được những lớp đã được kiểm thử kỹ càng.

---

### 3. So sánh Composition và Inheritance

|Tiêu chí|Kế thừa (Inheritance)|Thành phần (Composition)|
|---|---|---|
|**Tái sử dụng mã (Code Reuse)**|Tái sử dụng trực tiếp (White-box). Lớp con thừa hưởng ngay mọi thứ, kể cả những thứ không cần thiết.|Tái sử dụng gián tiếp (Black-box). Lớp chứa chỉ gọi những phương thức cần thiết của thành phần.|
|**Độ gắn kết (Coupling)**|Gắn kết rất chặt. Lớp con phụ thuộc sâu sắc vào cấu trúc bên trong của lớp cha. Cha đổi, con dễ "gãy".|Gắn kết lỏng lẻo. Lớp chứa chỉ quan tâm đến giao diện (interface) của thành phần, không cần biết "ruột" của nó.|
|**Tính linh hoạt (Flexibility)**|Kém. Quan hệ cha-con được quyết định lúc biên dịch (compile-time) và không thể thay đổi lúc chạy.|Rất linh hoạt. Có thể thay thế, nâng cấp đối tượng thành viên ngay lúc chương trình đang chạy (runtime).|
|**Khả năng mở rộng (Extensibility)**|Mở rộng theo chiều dọc: Tạo ra các lớp con ngày càng sâu, dễ dẫn đến bùng nổ lớp.|Mở rộng theo chiều ngang: Thêm hoặc thay thế các thành phần mà không cần đụng vào code cũ.|
|**Khả năng bảo trì (Maintainability)**|Khó bảo trì nếu cây phân cấp quá sâu. Sửa lỗi ở lớp cha có thể kéo theo hàng loạt lỗi ở lớp con.|Dễ bảo trì hơn. Vì các lớp được tách biệt (decoupled), sửa lỗi ở lớp thành phần ít ảnh hưởng đến lớp chứa.|
|**Kiểm thử (Testing)**|Khó cô lập. Muốn test lớp con, đôi khi phải "giả lập" (mock) cả lớp cha và môi trường của nó.|Dễ cô lập. Dễ dàng tạo ra các đối tượng giả (mock objects) để test lớp chứa mà không cần quan tâm đến logic thật của lớp thành phần.|

---

### 4. Nguyên lý "Composition over Inheritance"

**Nguyên lý này nghĩa là gì?**  
Đây là một trong những nguyên lý thiết kế phần mềm kinh điển nhất, được Sutter và Alexandrescu đúc kết thành **Item 34** trong cuốn _C++ Coding Standards_: **"Prefer composition to inheritance"** (Ưu tiên thành phần hơn kế thừa). Nó không phải là một luật cấm đoán, mà là một lời khuyên chiến lược: Khi thiết kế, hãy mặc định nghĩ đến việc lắp ghép các đối tượng (Composition) trước, và chỉ dùng Kế thừa khi thực sự cần thiết.

**Tại sao nó lại được khuyên dùng?**  
Bởi vì Kế thừa là một mối quan hệ cứng nhắc và ràng buộc. Ngay khi bạn viết `class Con : public Cha`, bạn đã ký một "khế ước" vĩnh viễn: Lớp Con phải chấp nhận toàn bộ giao diện của lớp Cha. Nếu sau này lớp Cha thay đổi, lớp Con có thể sụp đổ theo. Composition thì "dễ thở" hơn nhiều. Nó cho phép bạn thay đổi "nội tạng" của đối tượng một cách linh hoạt mà không ảnh hưởng đến giao diện bên ngoài.

**Nó ngăn chặn những vấn đề gì?**

1. **Lạm dụng kế thừa sai mục đích:** Dùng Kế thừa cho các quan hệ không phải IS-A (ví dụ: cho `Lunch` kế thừa `Fruit`). Điều này tạo ra những lớp chứa đầy các phương thức vô nghĩa.
    
2. **Cây phân cấp quá sâu (Deep hierarchies):** Hệ thống lớp trở nên đồ sộ, rối rắm, cực kỳ khó đọc và khó gỡ lỗi.
    
3. **Sự phụ thuộc chặt chẽ (Tight coupling):** Tạo ra hiệu ứng domino. Chỉ cần sửa một dòng code ở lớp tổ tiên cũng đủ làm sập toàn bộ hệ thống con bên dưới.
    

**Có phải Kế thừa không bao giờ nên được dùng?**  
**Hoàn toàn không!** Kế thừa vẫn là một công cụ tuyệt vời. Cuốn _C++ Coding Standards_ (Item 37) nhấn mạnh: _"Public inheritance is substitutability. Inherit, not to reuse, but to be reused."_ (Kế thừa công khai là sự thay thế. Hãy kế thừa không phải để tái sử dụng, mà để được tái sử dụng).

Bạn **nên** dùng Kế thừa khi:

- Quan hệ **IS-A** thực sự đúng đắn (ví dụ: `XeHoi` là một `PhuongTienGiaoThong`).
    
- Bạn cần sử dụng **Tính đa hình (Polymorphism)**. Ví dụ, bạn có một danh sách các `PhuongTienGiaoThong`, và bạn muốn gọi hàm `diChuyen()` mà không cần quan tâm đó là xe hơi, xe đạp hay máy bay. Lúc này, kế thừa + hàm ảo là vũ khí bắt buộc.
    
- Lớp cha được thiết kế cẩn thận, có hợp đồng rõ ràng (documented) để tránh Fragile Base Class.
    

Tuy nhiên, nếu mục đích chỉ là "tái sử dụng code" đơn thuần, hãy mạnh dạn chọn Composition.

---

## PHẦN 2 – VÍ DỤ THỰC TẾ (Khung để bạn điền)

---

## PHẦN 3 – VẤN ĐỀ THIẾT KẾ VÀ REFACTORING 

---

## PHẦN 4 – TƯ DUY PHẢN BIỆN VÀ TRADE-OFFS 

---

## PHẦN 5 – KẾT LUẬN CÁ NHÂN 

---

## TÀI LIỆU THAM KHẢO

**[1]** Sutter, H., & Alexandrescu, A. (2004). _C++ Coding Standards: 101 Rules, Guidelines, and Best Practices_. Addison-Wesley Professional. ISBN: 0-321-11358-6.  

**[2]** Prata, S. (2012). _C++ Primer Plus_ (6th ed.). Addison-Wesley Professional. ISBN: 978-0-321-77640-2.  

**[3]** Iglberger, K. (2022). _C++ Software Design: Design Principles and Patterns for High-Quality Software_. O'Reilly Media. ISBN: 978-1098113162.  

**[4]** Meyers, S. (2005). _Effective C++: 55 Specific Ways to Improve Your Programs and Designs_ (3rd ed.). Addison-Wesley Professional. ISBN: 0-321-33487-6.  

**[5]** Grimm, R. (2022). _C++ Core Guidelines Explained: Best Practices for Modern C++_. Addison-Wesley Professional. ISBN: 978-0136875673.  

---

## AI USE STATEMENT

Em có dùng AI trong bài tập này
Công cụ sử dụng: Deepseek và NotebookLM
Cách sử dụng: Em dùng NotebookLM để tra cứu nhanh các khái niệm trong các tài liệu, deepseek để giúp chỉnh sửa lại câu văn và định dạng.
Tên / MSSV / Ngày nộp: Ngô Huy Mạnh Tùng / 25120152 / [Ngày nộp]