# Tema 6 - ĐÚNG đề gốc (Tema_6.pdf, 22 trang)

**Trạng thái:** tài liệu hỗ trợ thực hành, CHƯA nộp, chưa có ảnh chụp thực nghiệm. Không dùng thư mục `Tema6_deployment_configured` (Python backup) để thay thế bài giảng viên.

## Chuẩn bị
- Dùng **bản sao** của `Tema4_b5_configured/b14/bin/Debug/b14.db` từ nhánh review/remaining-coursework-2026-11-23. Không sửa bản gốc đã nộp.
- File PDF giảng viên đôi chỗ gọi `b14.bd`; hãy chọn **file database thực tế `b14.db`**.
- Mở database bằng SQLiteStudio, kiểm tra bảng và cấu trúc bằng:
  `PRAGMA table_info("Отделы");`
  `PRAGMA table_info("Сотрудники");`
  `SELECT name,type FROM sqlite_master WHERE name IN ('Выплаты','Отделы','Сотрудники');`
- Nếu không có bảng `Выплаты`, không tự khẳng định hoàn thành b2: phải tìm đúng b14 theo tài liệu, hoặc hỏi giảng viên cách xử lý.

## Bài 1 - CSV, trang 8
1. Trong Excel tạo hai cột **Отдел** và **Руководитель**, ba dòng mẫu (hoặc thay đổi nội dung trước khi dùng). Chụp ảnh bảng Excel.
2. Save As -> CSV có dấu chấm phẩy. Đối chiếu file `b1_otdel_import.csv` (UTF-8, delimiter `;`). Mở bằng Notepad, chụp ảnh.
3. SQLiteStudio -> mở **bản sao b14.db** -> Create Table `otdel` với hai trường TEXT **Отдел** và **Руководитель**.
4. Tools -> Import -> chọn `otdel` và CSV -> delimiter `;`, encoding UTF-8, lưu ý 'First row contains column names' để không nhập tiêu đề thành dữ liệu. Chụp bảng đã nhập.
5. Thêm cột **Код отдела** kiểu INTEGER PRIMARY KEY (SQLiteStudio có thể phải xây dựng lại bảng). Chụp cấu trúc + dữ liệu sau khi thêm khóa.
6. Tuyệt đối không nhập đè lên bảng chính `Отделы` trong quá trình thực hành.

## Bài 2 - ODBC, trang 13
1. Theo trang 10-11 giảng viên dùng `C:\Prog\CodeBlocks2\SQLite\sqliteodbc.exe`. **Chỉ chạy trình cài đặt có nguồn gốc tin cậy từ bộ công cụ giảng viên cung cấp**.
2. Kiểm tra bản 32/64-bit của Access, mở ODBC Data Sources cùng kiến trúc, xem driver `SQLite3 ODBC Driver` có mặt không.
3. User DSN -> Add -> SQLite3 ODBC Driver -> tên **b14**; Database Name trỏ tới **bản sao b14.db**.
4. Trong Access tạo database trống -> External Data -> ODBC Database -> Link to data source -> chọn DSN `b14`; liên kết bảng **Отделы** và **Выплаты**. **Không chọn Import** vì yêu cầu của giảng viên là bảng liên kết.
5. Chụp hình cả hai bảng mở trong Access và ghi rõ tên bảng. Nếu không có Access hoặc không có `Выплаты`, ghi rõ chưa thực hiện, hỏi giảng viên phương án tương đương.

## Bài 3 - TRANSACTION, trang 21-22
1. Tạo lại một bản sao sạch `b14.db`; mở trong SQLiteStudio, xem danh sách bản ghi ban đầu; chụp.
2. Mở `b3_commit.sql`, chạy lần lượt đến COMMIT, kiểm tra **Петраков** và **IT-отдел** xuất hiện. Chụp lệnh, kết quả, bảng.
3. Mở `b3_rollback.sql`, chạy đến ROLLBACK, kiểm tra **Серпухов** và **Менеджмент** không phát sinh thêm. Chụp kết quả.
4. Nếu INSERT báo lỗi NOT NULL hoặc khóa ngoại, dừng và đọc `PRAGMA table_info`; điều chỉnh đúng cấu trúc của bản sao; không vô hiệu hóa ràng buộc. Không tuyên bố giao dịch thành công khi lỗi.
5. Không chạy lại `b3_commit.sql` nhiều lần nếu đã tạo dữ liệu trùng; dùng bản sao sạch để tái lập.

## Nội dung báo cáo PDF cuối
Lấy nguyên văn phần **Задание 1,2,3** từ Tema_6.pdf, kèm: bảng Excel, CSV trong Notepad, `otdel` trước/sau khóa, hai bảng Access liên kết ODBC, SQL COMMIT/ROLLBACK và ảnh kết quả thực. Viết kết luận trung thực, ghi hạn chế nếu không thể hoàn thành b2. Tránh ảnh mô phỏng.

**Lưu ý bảo mật/kỹ thuật:** dùng dữ liệu mẫu, không đưa tài liệu cá nhân vào CSV hoặc database công khai. Không thao tác trên b14 gốc.
