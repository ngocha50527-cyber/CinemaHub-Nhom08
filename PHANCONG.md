# CINEMAHUB – NHÓM 08

**TÀI LIỆU PHÂN CÔNG NHIỆM VỤ VÀ QUY ƯỚC LẬP TRÌNH**

- Môn học: Cấu trúc dữ liệu và giải thuật (DASA230179)
- Đề tài: Hệ thống đặt mua vé xem phim trực tuyến (CinemaHub)
- Phiên bản triển khai: C++ Console
- Căn cứ: Báo cáo `CinemaHub_Nhom08_D2_MoRong_ChiTiet.docx`, đặc biệt mục 6, 7, 8 và 10; các thống nhất phân công và đặt tên của nhóm.

> Tài liệu này là kế hoạch thực hiện, không phải báo cáo xác nhận các chức năng đã hoàn thành. Các cấu trúc dữ liệu, tên hàm và tỷ lệ đóng góp là đề xuất để nhóm thống nhất. Ưu tiên yêu cầu chính thức của giảng viên nếu có khác biệt.

## 1. Phạm vi và mục tiêu

| Nội dung | Thống nhất |
|---|---|
| Ngôn ngữ | C++ (đề xuất C++17 nếu môi trường học cho phép) |
| Giao diện | Menu Console, nhập từ bàn phím, xuất kết quả dạng bảng |
| Dữ liệu | Sử dụng đúng dữ liệu mẫu đã xây dựng trong D2, không lấy lịch thực tế từ Internet |
| Lưu trữ | Khởi tạo một bộ dữ liệu chung; bổ sung đọc/ghi TXT hoặc CSV để lưu giao dịch |
| Thanh toán | Giả lập thành công/thất bại, không dùng thanh toán thật |
| Trọng tâm | MC1, MC2, R1, R2, R3; giải thuật, phân tích độ phức tạp, kiểm thử |
| Website | Chưa làm ở giai đoạn này; chỉ là phần mở rộng lấy điểm cộng sau khi Console ổn định |
| Ngoài phạm vi hiện tại | API, SQL, MySQL, framework web, giao dịch đồng thời |

### 1.1. Phân công tổng thể

| Thành viên | Họ tên | Yêu cầu trọng tâm |                                               Phạm vi chức năng |
|---|---|---|----------------------------------------------------------------:|
| TV1 | Nguyễn Ngọc Hà | MC1, MC2 | M01–M03; phim/lịch thuộc M07; menu chính, benchmark và tích hợp |
| TV2 | Hà Minh Tú | R2 |                   M04; phòng/ghế thuộc M07; đặt vé và giao dịch |
| TV3 | Nguyễn Khánh Toàn | R1, R3 |                     M05–M06, M08; khách hàng, lịch sử, thống kê |

Tỷ lệ trên là mục tiêu phân bổ, chưa phải đánh giá đóng góp cuối cùng; cần tính cả công sức xây dựng D2 đã thực hiện. Mỗi người tự lập trình, kiểm thử, phân tích DSA và viết báo cáo phần mình. Không giao toàn bộ code hoặc toàn bộ báo cáo cho một người.

### 1.2. Năm yêu cầu trọng tâm

| Mã | Nội dung | Đầu vào | Đầu ra | Phụ trách |
|---|---|---|---|---|
| MC1 | Tra cứu chính xác suất chiếu | Mã suất | Đúng một suất hoặc báo không tồn tại; trạng thái và số ghế trống | Hà |
| MC2 | Tìm lịch theo ngày và khoảng giờ | Ngày, giờ từ/đến, mã phim tùy chọn | Danh sách suất theo giờ tăng, cùng giờ theo mã tăng | Hà |
| R1 | Lịch sử mua vé | Khách đang đăng nhập, mã đơn tùy chọn | Các đơn của đúng khách, mới nhất trước; chi tiết vé | Toàn |
| R2 | Kiểm soát ghế và đặt vé | Mã khách, mã suất, danh sách ghế, kết quả thanh toán | Một đơn và các vé hoặc lỗi; cập nhật nhất quán | Tú |
| R3 | Top K phim bán chạy | Số nguyên K; dữ liệu vé thành công | Top K phim theo số vé giảm, cùng số vé theo mã tăng | Toàn |

## 2. Dữ liệu mẫu thống nhất

| Dữ liệu | Quy mô ban đầu | Mã / quy tắc | Người phụ trách |
|---|---:|---|---|
| Phim | 22 | P001–P022; 20 đang chiếu, 2 sắp chiếu | Hà |
| Suất chiếu | 189 | SC001–SC189, 27 suất/ngày, 18 phim khác nhau/ngày | Hà |
| Phòng chiếu | 6 | R01–R06 | Tú |
| Vị trí ghế | 248 | 242 vị trí bán được, 50 ghế VIP | Tú |
| Khách hàng | 6 | KH001–KH006 | Toàn |
| Đơn hàng | 8 | DH000001–DH000008 | Tú |
| Vé | 14 | V000001–V000014 | Tú |
| Thống kê | Tính từ đơn/vé | Ban đầu 14 vé, 8 đơn, 1.047.250 VND | Toàn |
| Benchmark | 10.000 và 100.000 suất | Tập dữ liệu sinh riêng, không trộn vào dữ liệu demo | Hà |

### 2.1. Lịch chiếu

| Ngày | Phim | Suất | Mã suất |
|---|---:|---:|---|
| 05/12/2026 | 18 | 27 | SC001–SC027 |
| 06/12/2026 | 18 | 27 | SC028–SC054 |
| 07/12/2026 | 18 | 27 | SC055–SC081 |
| 08/12/2026 | 18 | 27 | SC082–SC108 |
| 09/12/2026 | 18 | 27 | SC109–SC135 |
| 10/12/2026 | 18 | 27 | SC136–SC162 |
| 11/12/2026 | 18 | 27 | SC163–SC189 |

Mốc thời gian giả lập mặc định: 08:00 ngày 05/12/2026 (UTC+7). Không sử dụng ngày hiện tại của máy để loại bỏ toàn bộ lịch mẫu đã qua. Các ca kiểm thử khác có thể đặt lại mốc thời gian.

### 2.2. Phòng chiếu và ghế

| Phòng | Hàng × cột | Vị trí | Ghế VIP | Không bán | Bán được |
|---|---|---:|---|---|---:|
| R01 | 6 × 8 | 48 | F1–F8 | A8 | 47 |
| R02 | 3 × 6 | 18 | C1–C6 | A6 | 17 |
| R03 | 6 × 10 | 60 | F1–F10 | A10 | 59 |
| R04 | 5 × 8 | 40 | E1–E8 | A8 | 39 |
| R05 | 5 × 10 | 50 | E1–E10 | A10 | 49 |
| R06 | 4 × 8 | 32 | D1–D8 | A8 | 31 |

### 2.3. Khách hàng và điểm thành viên mẫu

| Mã khách | Email giả lập | Điểm đầu kỳ | Điểm hiện tại | Hạng hiện tại |
|---|---|---:|---:|---|
| KH001 | kh001@example.test | 0 | 25 | STANDARD |
| KH002 | kh002@example.test | 98 | 119 | SILVER |
| KH003 | kh003@example.test | 480 | 512 | GOLD |
| KH004 | kh004@example.test | 995 | 1003 | VIP |
| KH005 | kh005@example.test | 1000 | 1016 | VIP |
| KH006 | kh006@example.test | 0 | 0 | STANDARD |

Khởi tạo từ điểm đầu kỳ rồi cộng điểm theo vé mẫu đúng một lần, hoặc nạp thẳng điểm hiện tại; không làm cả hai. Các ví dụ lịch sử/top K rời ở mục 4 D2 không được trộn với bộ dữ liệu liên kết tại mục 7.

### 2.4. Quy tắc nghiệp vụ dùng chung

- Rạp hoạt động 09:00–00:30 hôm sau. Hai suất cùng phòng không chồng lấn, phải cách nhau ít nhất 15 phút dọn phòng. Suất cuối phải kết thúc và dọn xong trước hoặc đúng 00:30 hôm sau.
- Giá cơ bản lấy theo suất (65.000–90.000 VND); ghế VIP phụ thu 20.000 VND; ghế thường không phụ thu.
- Không cho sửa/hủy lịch, phòng hoặc giá của suất đã bán vé; không xóa vật lý bản ghi đã được tham chiếu. Chỉ sửa/hủy suất tương lai chưa bán vé nếu hợp lệ.
- Ghế được xác định theo cặp `(maSuat, maGhe)`; mã ghế của hai suất khác nhau độc lập. Trạng thái đã bán được tái tạo từ vé mẫu; không nhập một bộ số ghế đã bán khác.
- Chỉ mua suất đã công bố, còn mở bán, chưa bắt đầu, chưa hủy và còn ghế hợp lệ. Chọn ghế không đồng nghĩa với bán ghế.
- Một đơn thuộc đúng một khách và một suất, có ít nhất một vé. Mỗi vé ứng với một ghế. Không hủy/đổi/hoàn tiền trong phạm vi D2.
- Mua nhiều ghế phải thành công toàn bộ hoặc không ghi nhận gì; thanh toán thất bại không đổi ghế, đơn, vé, điểm và thống kê.
- Giá thực trả từng vé = làm tròn xuống `(giaCoBan + phuThu) × (1 - tyLeGiam)`. Có thể tính bằng số nguyên: `(giaCoBan + phuThu) * (100 - phanTramGiam) / 100`.
- Điểm của từng vé = `giaThucTra / 10000` (chia nguyên); cộng điểm sau khi mua thành công. Dùng hạng trước giao dịch cho toàn bộ vé của đơn.
- Doanh thu = tổng tiền thực trả của vé thành công theo thời điểm mua; tỷ lệ lấp đầy = số ghế đã bán / số ghế bán được (không có ghế bán được thì N/A).

| Hạng | Điểm | Giảm giá |
|---|---|---:|
| STANDARD | 0–99 | 0% |
| SILVER | 100–499 | 5% |
| GOLD | 500–999 | 10% |
| VIP | Từ 1.000 | 15% |

## 3. Quy tắc đặt tên chung

**Tên hàm, biến, struct, file: tiếng Việt không dấu. Chú thích và báo cáo: tiếng Việt có dấu.** Các từ khóa/thư viện C++ (`int`, `void`, `struct`, `return`, `std::vector`, `std::string`, `std::cout`, `std::cin`, `std::unordered_map`...) giữ nguyên.

| Thành phần | Quy tắc | Ví dụ |
|---|---|---|
| Hàm | camelCase, động từ + đối tượng | `timSuatChieuTheoMa()` |
| Biến | camelCase, mô tả ý nghĩa | `maSuat`, `danhSachPhim` |
| Struct/class/enum | PascalCase | `SuatChieu`, `TrangThaiGhe` |
| Hằng số / giá trị enum | Viết hoa, ngăn bằng `_` | `PHU_THU_VIP`, `DA_BAN` |
| File | PascalCase, không dấu, không khoảng trắng | `QuanLyDatVe.cpp` |
| File chương trình chính | Theo quy ước phổ biến | `main.cpp` |
| Chú thích | Tiếng Việt có dấu, giải thích lý do xử lý | `// Kiểm tra lại ghế trước khi ghi nhận giao dịch` |

### 3.1. Từ vựng thống nhất

| Không dùng lẫn lộn | Tên thống nhất |
|---|---|
| Movie, film | `Phim` |
| Showtime, schedule | `SuatChieu` |
| Room, cinemaRoom | `PhongChieu` |
| Seat | `Ghe` |
| SeatStatus | `TrangThaiGhe` |
| Customer, user | `KhachHang` |
| Booking, order | `DonHang` |
| Ticket | `Ve` |
| Statistics | `ThongKe` |
| Membership | `ThanhVien`, `HangThanhVien` |

Tiền dùng `int` cho đơn giá và `long long` cho tổng tiền/doanh thu. Mã dùng `std::string` để giữ số 0 đầu. Ngày lưu dạng `YYYY-MM-DD`, giờ `HH:MM` hoặc mốc phút chuẩn hóa; khi hiển thị có thể đổi sang `DD/MM/YYYY`. Không so sánh chuỗi ngày dạng `DD/MM/YYYY` trực tiếp để sắp xếp. Thời điểm kết thúc qua nửa đêm phải mang ngày kế tiếp.

### 3.2. Tên biến và trường dữ liệu

| Tên | Kiểu đề xuất | Ý nghĩa |
|---|---|---|
| `maPhim`, `maSuat`, `maPhong`, `maGhe` | string | Mã phim, suất, phòng, ghế |
| `maKhachHang`, `maDonHang`, `maVe` | string | Mã khách, đơn, vé |
| `tenPhim`, `theLoai`, `noiDung`, `doTuoi` | string | Thông tin phim |
| `ngayChieu`, `gioBatDau`, `gioKetThuc` | string hoặc kiểu thời gian thống nhất | Lịch chiếu |
| `thoiLuong`, `soHang`, `soCot` | int | Phút, kích thước phòng |
| `giaVe`, `phuThu`, `giaThucTra` | int | Số tiền VND từng vé |
| `tongTien`, `doanhThu` | long long | Tổng tiền |
| `diemTichLuy`, `soGheTrong`, `soVeDaBan` | int | Điểm và số lượng |
| `danhSachPhim`, `danhSachSuatChieu` | vector hoặc kiểu đã chốt | Dữ liệu phim, suất |
| `danhSachGhe`, `danhSachGheDaChon` | vector | Dữ liệu ghế |
| `danhSachKhachHang`, `danhSachDonHang`, `danhSachVe` | vector hoặc kiểu đã chốt | Dữ liệu khách và giao dịch |
| `maKhachDangNhap` | string | Phiên đăng nhập giả lập; rỗng nếu chưa đăng nhập |

### 3.3. Quy ước struct dùng chung (`src/dsa_core/models/KieuDuLieu.h`)

Mỗi kiểu đặt tại header model tương ứng theo mục 7.1; `KieuDuLieu.h` là header tổng hợp, không định nghĩa lại struct/enum. Tên thư mục dùng tiếng Anh thống nhất theo cây mục 7, tên CSV snake_case.

| Kiểu | Trường tối thiểu đề xuất | Chủ trì |
|---|---|---|
| `Phim` | maPhim, tenPhim, theLoai, noiDung, thoiLuong, doTuoi, ngayKhoiChieu, trangThai | Hà |
| `SuatChieu` | maSuat, maPhim, maPhong, ngayChieu, gioBatDau, ngayKetThuc, gioKetThuc, giaVe, daCongBo, trangThai | Hà |
| `PhongChieu` | maPhong, soHang, soCot | Tú |
| `Ghe` | maPhong, maGhe, loaiGhe, phuThu, banDuoc | Tú |
| `TrangThaiGhe` | TRONG, DA_BAN, KHONG_BAN (DANG_CHON chỉ là trạng thái tạm của menu) | Tú |
| `DonHang` | maDonHang, maKhachHang, maSuat, thoiDiemMua, danhSachMaVe, tongTien | Tú |
| `Ve` | maVe, maDonHang, maSuat, maGhe, giaThucTra, diemCong, trangThai | Tú |
| `KhachHang` | maKhachHang, hoTen, email, soDienThoai, diemTichLuy | Toàn |
| `HangThanhVien` | STANDARD, SILVER, GOLD, VIP | Toàn |
| `ThongKe` | maPhim, soVeDaBan; doanh thu tổng hợp nếu cần | Toàn |


## 4. TV1 – Nguyễn Ngọc Hà: Phim, lịch chiếu, MC1 và MC2

### 4.1. Công việc chi tiết và tên hàm

| STT | Tên hàm | Công việc / kết quả |
|---:|---|---|
| 1 | `khoiTaoDanhSachPhim()` | Khởi tạo đủ 22 phim trong D2 |
| 2 | `khoiTaoLichChieu()` | Khởi tạo 189 suất, đúng ngày, phòng và giá |
| 3 | `hienThiThongTinRap()` | Giờ hoạt động, bảng giá, nội quy |
| 4 | `hienThiDanhSachPhim()` | In toàn bộ phim theo bảng |
| 5 | `hienThiPhimDangChieu()` | Lọc trạng thái đang chiếu |
| 6 | `hienThiPhimSapChieu()` | Lọc trạng thái sắp chiếu |
| 7 | `timPhimTheoMa()` | Tra cứu mã phim duy nhất |
| 8 | `timPhimTheoTen()` | Tìm phim theo tên |
| 9 | `timPhimTheoTheLoai()` | Lọc phim theo thể loại |
| 10 | `xemChiTietPhim()` | In nội dung, thời lượng, độ tuổi và trạng thái |
| 11 | `hienThiLichChieu()` | In lịch theo ngày hoặc phim |
| 12 | **`timSuatChieuTheoMa()`** | **MC1: tìm đúng một suất; không thay đổi dữ liệu** |
| 13 | **`timSuatChieuTheoKhoangGio()`** | **MC2: tìm danh sách theo ngày, khoảng giờ, mã phim tùy chọn** |
| 14 | `sapXepLichChieu()` | Sắp theo giờ, rồi mã suất tăng |
| 15 | `kiemTraTrungLich()` | Kiểm tra trùng phòng và 15 phút dọn phòng |
| 16 | `kiemTraMoBan()` | Kiểm tra công bố, giờ, trạng thái và ghế trống (gọi hàm của Tú) |
| 17 | `themPhim()` | Kiểm tra mã duy nhất, thời lượng dương |
| 18 | `suaThongTinPhim()` | Sửa hợp lệ, giữ liên kết dữ liệu |
| 19 | `themSuatChieu()` | Kiểm tra phim, phòng, mã, giá và thời gian |
| 20 | `suaSuatChieu()` | Chỉ sửa suất tương lai chưa bán vé |
| 21 | `huySuatChieu()` | Hủy suất hợp lệ, không xóa liên kết |
| 22 | `sinhDuLieuMau()` | Sinh tập benchmark 10.000/100.000 suất riêng |
| 23 | `doThoiGianTimKiem()` | Đo và so sánh hiệu năng MC1, MC2 |
| 24 | `menuQuanLyPhim()` | Menu module phim và lịch |

### 4.2. DSA cần nghiên cứu và kiểm chứng

| Phương án | Ứng dụng | Độ phức tạp tham khảo |
|---|---|---|
| Vector + tìm tuần tự | Đối chứng MC1 | O(n) |
| Hash Table | MC1 theo mã | Trung bình O(1), xấu nhất O(n) |
| Duyệt, lọc, sắp xếp | Đối chứng MC2 | O(n + k log k) |
| Vector sắp xếp + Binary Search | MC2 theo khoảng | O(log n + k) khi không lọc bổ sung; cập nhật có thể O(n) |
| BST/AVL | MC2 theo khóa (thời điểm, mã suất) | AVL O(log n + k) cho truy vấn khoảng không lọc bổ sung |
| Hai chỉ mục | Hash theo mã + chỉ mục thời gian | Đánh đổi thời gian cập nhật, bộ nhớ, đồng bộ |

n là số suất; k là số bản ghi trong khoảng trước khi lọc điều kiện bổ sung. Nếu lọc phim/trạng thái sau khi truy xuất khoảng thì phải tính chi phí duyệt các ứng viên, không chỉ số kết quả cuối. Không bắt buộc dùng tất cả phương án. MC1 và MC2 dùng cùng nguồn bản ghi; khi thêm/sửa/hủy phải đồng bộ chỉ mục.

### 4.3. Menu và sản phẩm bàn giao

```text
========== QUAN LY PHIM VA LICH CHIEU ==========
1. Hien thi tat ca phim
2. Phim dang chieu
3. Phim sap chieu
4. Tim phim theo ten
5. Tim phim theo the loai
6. Xem chi tiet phim
7. Xem lich chieu theo ngay
8. Tim suat theo ma (MC1)
9. Tim lich theo khung gio (MC2)
0. Quay lai
```

Các chức năng thêm/sửa/hủy đặt trong menu quản trị. Khi chọn suất, MC1 in thông tin trước, hỏi xác nhận rồi mới chuyển sang R2.

- [ ] Khởi tạo danh mục 22 phim và 189 suất theo đúng D2.
- [ ] Hoàn thành menu phim, tìm kiếm, lọc và quản trị phim/lịch.
- [ ] Hoàn thành MC1 và MC2, xử lý trường hợp biên.
- [ ] Kiểm tra trùng lịch, điều kiện mở bán và cập nhật chỉ mục.
- [ ] Sinh dữ liệu benchmark, đối chiếu kết quả, đo thời gian thực.
- [ ] Xây dựng menu chính và tích hợp với Tú, Toàn.
- [ ] Bàn giao `src/dsa_core/services/QuanLyPhim.h/.cpp`, `benchmarks/KiemChung.h/.cpp`, `src/main.cpp`, model/kho/giải thuật phim–suất, `src/presentation/MenuChinh.*`, `MenuPhim.*`, `src/persistence/DuLieuPhim.*` và `tests/KiemThuMC.cpp` (chi tiết mục 7).
- [ ] Viết báo cáo, lưu minh chứng kiểm thử, chuẩn bị giải thích MC1/MC2.

## 5. TV2 – Hà Minh Tú: Phòng chiếu, ghế, đặt vé R2

### 5.1. Công việc chi tiết và tên hàm

| STT | Tên hàm | Công việc / kết quả |
|---:|---|---|
| 1 | `khoiTaoPhongChieu()` | Khởi tạo 6 phòng mẫu |
| 2 | `khoiTaoSoDoGhe()` | Tạo cấu hình ghế và trạng thái theo suất |
| 3 | `khoiTaoDonHang()` | Nạp 8 đơn mẫu |
| 4 | `khoiTaoVe()` | Nạp 14 vé mẫu, tái tạo ghế đã bán |
| 5 | `hienThiDanhSachPhong()` | Hiển thị danh sách phòng |
| 6 | `hienThiSoDoGhe()` | In đúng sơ đồ của suất đang chọn |
| 7 | `timPhongTheoMa()` | Tra cứu phòng |
| 8 | `kiemTraGheTonTai()` | Kiểm tra mã ghế thuộc phòng |
| 9 | `kiemTraGheTrong()` | Kiểm tra ghế bán được và chưa bán |
| 10 | `kiemTraTrungGhe()` | Phát hiện ghế lặp trong đơn |
| 11 | `demGheTrong()` | Đếm ghế còn trống theo suất |
| 12 | `demGheDaBan()` | Đếm ghế đã bán theo suất |
| 13 | `chonGhe()` | Thêm ghế hợp lệ vào lựa chọn tạm |
| 14 | `boChonGhe()` | Bỏ ghế khỏi lựa chọn tạm |
| 15 | `tinhGiaVe()` | Giá cơ bản + phụ thu, giảm theo hạng trước mua |
| 16 | `tinhTongTien()` | Cộng giá thực trả của từng vé |
| 17 | `thanhToanGiaLap()` | Nhận kết quả thành công/thất bại |
| 18 | `taoMaDonHang()` | Sinh mã duy nhất, không trùng dữ liệu đã lưu |
| 19 | `taoMaVe()` | Sinh mã vé duy nhất |
| 20 | `taoDonHang()` | Tạo bản ghi đơn khi giao dịch thành công |
| 21 | `taoVeDienTu()` | Tạo một vé cho mỗi ghế |
| 22 | `capNhatTrangThaiGhe()` | Chuyển ghế sang đã bán khi giao dịch thành công |
| 23 | **`datMuaVe()`** | **R2: điều phối kiểm tra, tính giá, thanh toán và ghi nhận nhất quán** |
| 24 | `hienThiHoaDon()` | In mã đơn, phim, ghế, giá, tổng tiền và điểm |
| 25 | `menuDatVe()` | Menu module đặt vé |

Chức năng hỗ trợ quản trị phòng/ghế: xem và cập nhật cấu hình hợp lệ, không thay đổi ghế đã bán hoặc phá vỡ dữ liệu vé. Có thể bổ sung `menuQuanLyPhong()` nếu cần.

### 5.2. DSA cần nghiên cứu

| Cấu trúc / giải thuật | Ứng dụng |
|---|---|
| Mảng 2 chiều | Sơ đồ phòng và trạng thái ghế |
| Vector | Danh sách ghế được chọn, đơn và vé |
| Hash Set | Kiểm tra trùng ghế, trung bình O(s) cho s ghế được chọn |
| Hash Table | Tra cứu trạng thái theo mã suất |
| Kiểm tra trước khi ghi | Xác thực mọi ghế rồi mới cập nhật toàn bộ giao dịch |

Nếu nhóm chưa học Hash Set, có thể đối chứng bằng duyệt từng cặp O(s²) hoặc dùng mảng đánh dấu theo chỉ số ghế. Khi có ánh xạ phòng/ghế trực tiếp, kiểm tra một ghế có thể O(1); hiển thị sơ đồ mất O(h × c).

### 5.3. Menu và mẫu sơ đồ

```text
=========== DAT MUA VE ===========
Ma suat: SC001 | Doraemon | R02 | 18:00
              MAN HINH
       1   2   3   4   5   6
A     [T] [B] [T] [T] [T] [X]
B     [T] [T] [B] [B] [T] [T]
C     [T] [T] [T] [T] [B] [T]
T: Trong | B: Da ban | X: Khong ban | C: Dang chon
Hang C: VIP (+20000 VND)
Ghe trong: 13 | Da ban: 4
1. Chon ghe
2. Bo chon ghe
3. Xem tam tinh
4. Xac nhan thanh toan
0. Quay lai
```

### 5.4. Sản phẩm bàn giao

- [ ] Khởi tạo đủ 6 phòng, sơ đồ và trạng thái ghế của 189 suất.
- [ ] Nạp 8 đơn, 14 vé; tái tạo đúng các ghế đã bán.
- [ ] Hiển thị sơ đồ, chọn/bỏ chọn ghế, kiểm tra trùng/không tồn tại/đã bán.
- [ ] Tính tiền, áp dụng hạng thành viên do Toàn cung cấp.
- [ ] Thanh toán giả lập; tạo mã đơn, mã vé; in hóa đơn.
- [ ] Không ghi nhận bất kỳ thay đổi nào nếu giao dịch thất bại.
- [ ] Kết nối hàm tra cứu suất của Hà và hàm tài khoản/điểm của Toàn.
- [ ] Bàn giao `src/dsa_core/services/QuanLyDatVe.h/.cpp`, model/kho/cấu trúc phòng–ghế–đơn–vé, `src/presentation/MenuDatVe.*`, `src/persistence/DuLieuDatVe.*`, chủ trì `src/persistence/LuuTru.*` và `tests/KiemThuR2.cpp` (chi tiết mục 7).
- [ ] Kiểm thử R2, kiểm tra lưu/nạp và viết báo cáo phần mình.

## 6. TV3 – Nguyễn Khánh Toàn: Khách hàng, R1, R3

### 6.1. Công việc chi tiết và tên hàm

| STT | Tên hàm | Công việc / kết quả |
|---:|---|---|
| 1 | `khoiTaoKhachHang()` | Khởi tạo 6 khách mẫu |
| 2 | `hienThiDanhSachKhachHang()` | In danh sách cho quản trị |
| 3 | `timKhachHangTheoMa()` | Tìm khách bằng mã |
| 4 | `timKhachHangTheoEmail()` | Tìm email duy nhất |
| 5 | `kiemTraTrungEmail()` | Kiểm tra email không trùng |
| 6 | `dangKy()` | Thêm khách giả lập hợp lệ |
| 7 | `dangNhap()` | Xác định tài khoản mẫu hiện hành |
| 8 | `dangXuat()` | Xóa trạng thái đăng nhập |
| 9 | `hienThiThongTinTaiKhoan()` | In thông tin tài khoản |
| 10 | `capNhatThongTinTaiKhoan()` | Sửa tên/email/điện thoại hợp lệ |
| 11 | `xacDinhHangThanhVien()` | Xác định hạng theo điểm |
| 12 | `layMucGiamGia()` | Trả phần trăm giảm theo hạng |
| 13 | `tinhDiemTichLuy()` | Tính điểm từ từng vé thực trả |
| 14 | `capNhatDiemTichLuy()` | Cộng điểm đúng một lần khi mua thành công |
| 15 | **`xemLichSuMuaVe()`** | **R1: truy xuất mọi đơn thành công của khách hiện hành** |
| 16 | `sapXepLichSuMuaVe()` | Mới nhất trước, cùng thời điểm theo mã đơn tăng (quy ước đề xuất) |
| 17 | `xemChiTietDonHang()` | Trả chi tiết đơn và vé để menu hiển thị |
| 18 | `kiemTraQuyenXemDonHang()` | Từ chối xem đơn của khách khác |
| 19 | `thongKeSoVeDaBan()` | Tổng số vé thành công |
| 20 | `thongKeVeTheoPhim()` | Tổng vé theo mã phim |
| 21 | `tinhTongDoanhThu()` | Tổng thực trả |
| 22 | `thongKeDoanhThuTheoNgay()` | Doanh thu theo ngày mua |
| 23 | `thongKeDoanhThuTheoTuan()` | Doanh thu theo tuần mua |
| 24 | `thongKeDoanhThuTheoThang()` | Doanh thu theo tháng mua |
| 25 | `tinhTyLeLapDay()` | Ghế bán / ghế bán được |
| 26 | **`timTopKPhimBanChay()`** | **R3: K phim bán chạy, đồng hạng theo mã tăng** |
| 27 | `menuKhachHang()` | Menu tài khoản và lịch sử |
| 28 | `menuThongKe()` | Menu thống kê quản trị |

Đăng nhập chỉ là mô phỏng bằng tài khoản mẫu; không nhập hoặc lưu mật khẩu thật. Hạng thành viên và ưu đãi do Toàn quản lý; Tú sử dụng kết quả để tính tiền. Dữ liệu đơn/vé do Tú sở hữu, Toàn chỉ truy xuất hoặc xây dựng chỉ mục dẫn xuất.

### 6.2. DSA cần nghiên cứu

| Cấu trúc / giải thuật | Ứng dụng | Độ phức tạp tham khảo |
|---|---|---|
| Hash Table | Tra cứu khách theo mã/email | Trung bình O(1) |
| Vector / Linked List | Lưu nhóm đơn theo khách | O(h) để xuất h đơn |
| Hash Map | Mã khách → danh sách đơn | Trung bình O(1) để tra nhóm, cộng chi phí xuất |
| Hash Map | Mã phim → tổng vé | Trung bình O(1) cập nhật mỗi vé |
| Sorting | Đối chứng Top K | O(m log m) |
| Min Heap / Priority Queue | Top K từ m phim có vé | O(m log K) với 2 ≤ K ≤ m, cộng bước sắp xếp đầu ra nếu cần |

K=1 có thể duyệt O(m); K vượt m thì trả toàn bộ phim có vé. R1 cần tính thêm chi phí sắp xếp nếu danh sách chưa có thứ tự. R3 phải duy trì đúng tổng vé khi giao dịch thành công hoặc tái tính từ vé; không cộng lại khi chỉ xem thống kê.

### 6.3. Menu Console

```text
========== TAI KHOAN ==========
1. Dang nhap
2. Dang ky
3. Xem thong tin tai khoan
4. Cap nhat thong tin
5. Xem diem va hang thanh vien
6. Xem lich su mua ve (R1)
7. Xem chi tiet don hang
8. Dang xuat
0. Quay lai

========== THONG KE ==========
1. Tong so ve da ban
2. Tong doanh thu
3. Doanh thu theo ngay/tuan/thang
4. Top K phim ban chay (R3)
5. Ty le lap day phong chieu
0. Quay lai
```

### 6.4. Sản phẩm bàn giao

- [ ] Khởi tạo 6 khách; đăng nhập/đăng ký và kiểm tra email.
- [ ] Xem, sửa thông tin tài khoản; tính điểm và phân hạng.
- [ ] Cung cấp hàm lấy ưu đãi cho Tú.
- [ ] Hoàn thành R1, chỉ xem đơn của đúng khách.
- [ ] Hoàn thành R3, xử lý K không hợp lệ và đồng hạng.
- [ ] Thống kê doanh thu, số vé, tỷ lệ lấp đầy từ dữ liệu chung.
- [ ] Đối soát điểm, đơn, vé trước/sau giao dịch.
- [ ] Bàn giao `src/dsa_core/services/QuanLyKhachHang.h/.cpp`, `src/dsa_core/services/ThongKe.h/.cpp`, model/kho khách hàng, giải thuật lịch sử/Top K, `src/presentation/MenuKhachHang.*`, `MenuThongKe.*`, `src/persistence/DuLieuKhachHang.*` và `tests/KiemThuR1R3.cpp` (chi tiết mục 7).
- [ ] Kiểm thử R1/R3, viết báo cáo, chuẩn bị thuyết trình.

## 7. Cấu trúc thư mục và quyền phụ trách file

### 7.1. Cây thư mục thống nhất

Tổ chức mã nguồn theo tầng như D2 mục 10.4–10.7. Toàn bộ chức năng chính chạy bằng C++ Console; không bổ sung công nghệ web vào giai đoạn hiện tại.

```text
CinemaHub/
├── src/                              # Toàn bộ mã nguồn C++ Console
│   ├── main.cpp                      # Hà: khởi tạo, kết nối, chạy menu
│   ├── dsa_core/
│   │   ├── models/                   # Struct, enum; không chứa menu
│   │   │   ├── KieuDuLieu.h           # Header tổng hợp - Hà điều phối
│   │   │   ├── Phim.h                 # Hà
│   │   │   ├── SuatChieu.h            # Hà
│   │   │   ├── PhongChieu.h           # Tú
│   │   │   ├── Ghe.h                  # Tú: cả TrangThaiGhe
│   │   │   ├── DonHang.h              # Tú
│   │   │   ├── Ve.h                   # Tú
│   │   │   ├── KhachHang.h            # Toàn: cả HangThanhVien
│   │   │   └── ThongKePhim.h          # Toàn: struct ThongKe
│   │   ├── structures/               # Cấu trúc dữ liệu dùng cho DSA
│   │   │   ├── BangBam.h              # Hà chủ trì (nếu tự hiện thực)
│   │   │   ├── CayAVL.h               # Hà (nếu chọn AVL)
│   │   │   ├── MaTranGhe.h            # Tú
│   │   │   ├── TapMaGhe.h             # Tú (nếu cần cấu trúc kiểm tra trùng)
│   │   │   ├── DanhSachLienKet.h      # Toàn (nếu lựa chọn)
│   │   │   └── Heap.h                 # Toàn (nếu tự hiện thực Heap)
│   │   ├── algorithms/
│   │   │   ├── Search/
│   │   │   │   ├── TimKiemTuanTu.h    # Hà: đối chứng MC1/MC2
│   │   │   │   └── TimKiemNhiPhan.h   # Hà (nếu chọn chỉ mục vector)
│   │   │   ├── Sort/
│   │   │   │   ├── SapXepLichChieu.h  # Hà
│   │   │   │   └── SapXepLichSu.h     # Toàn
│   │   │   └── TopK/
│   │   │       └── TopK.h             # Toàn: đối chứng và phương án R3
│   │   ├── repositories/             # Nguồn bản ghi và chỉ mục dùng chung
│   │   │   ├── KhoPhim.h/.cpp         # Hà
│   │   │   ├── KhoSuatChieu.h/.cpp    # Hà
│   │   │   ├── KhoPhongChieu.h/.cpp   # Tú: cả cấu hình ghế
│   │   │   ├── KhoGheTheoSuat.h/.cpp  # Tú: trạng thái ghế theo suất
│   │   │   ├── KhoDonHang.h/.cpp      # Tú
│   │   │   ├── KhoVe.h/.cpp           # Tú
│   │   │   └── KhoKhachHang.h/.cpp    # Toàn
│   │   └── services/                 # Nghiệp vụ, không nhập/xuất Console
│   │       ├── QuanLyPhim.h/.cpp      # Hà: MC1, MC2, phim/lịch
│   │       ├── QuanLyDatVe.h/.cpp     # Tú: R2, phòng/ghế, giao dịch
│   │       ├── QuanLyKhachHang.h/.cpp # Toàn: tài khoản, điểm, R1
│   │       └── ThongKe.h/.cpp         # Toàn: R3, doanh thu
│   ├── persistence/                  # Khởi tạo và lưu/nạp dữ liệu
│   │   ├── DuLieuMau.h/.cpp           # Hà điều phối khởi tạo chung
│   │   ├── DuLieuPhim.h/.cpp          # Hà: 22 phim, 189 suất
│   │   ├── DuLieuDatVe.h/.cpp         # Tú: phòng, ghế, đơn, vé
│   │   ├── DuLieuKhachHang.h/.cpp     # Toàn: 6 khách
│   │   └── LuuTru.h/.cpp              # Tú chủ trì; cả nhóm thống nhất định dạng
│   └── presentation/                 # Giao diện C++ Console
│       ├── MenuChinh.h/.cpp           # Hà
│       ├── MenuPhim.h/.cpp            # Hà: cả thông tin rạp, quản trị phim/lịch
│       ├── MenuDatVe.h/.cpp           # Tú: cả quản trị phòng/ghế, hóa đơn
│       ├── MenuKhachHang.h/.cpp       # Toàn: tài khoản, lịch sử
│       └── MenuThongKe.h/.cpp         # Toàn
├── data/                             # Nếu chọn lưu/nạp CSV; không là nguồn thứ hai
│   ├── phim.csv
│   ├── suat_chieu.csv
│   ├── phong_chieu.csv
│   ├── ghe.csv
│   ├── khach_hang.csv
│   ├── don_hang.csv
│   └── ve.csv
├── tests/
│   ├── KiemThuMC.cpp                 # Hà
│   ├── KiemThuR2.cpp                 # Tú
│   └── KiemThuR1R3.cpp               # Toàn
├── benchmarks/
│   ├── KiemChung.h                   # Hà
│   └── KiemChung.cpp                 # Hà: sinh dữ liệu, đo MC1/MC2
├── docs/
│   ├── CinemaHub_Nhom08_D2.md
│   └── PHAN_CONG_NHIEM_VU.md
├── .gitignore                        # Bỏ qua file build và dữ liệu chạy tạm
└── README.md                         # Hướng dẫn build, chạy, phân công
```

**Cách đọc cây:** `TenFile.h/.cpp` biểu thị hai file riêng `TenFile.h` và `TenFile.cpp`, không phải tên một file. Các file thuật toán/cấu trúc dữ liệu dạng header có thể bổ sung `.cpp` cùng tên nếu không dùng template/header-only. Đây là cấu trúc dự kiến triển khai, không phải danh sách file đã tồn tại. Chỉ tạo các file DSA thực sự sử dụng theo lựa chọn ở D3; không bắt buộc tự viết tất cả cấu trúc hoặc triển khai đồng thời AVL và vector sắp xếp. `data/` và `LuuTru.*` triển khai sau khi bản trong bộ nhớ chạy đúng. `api/`, `index.php`, `third_party/` chưa thuộc phạm vi Console.

### 7.2. Chức năng từng thư mục

| Thư mục | Vai trò | Giới hạn trách nhiệm |
|---|---|---|
| `src/` | Mã nguồn chương trình chính | Một `main.cpp` điều phối khởi tạo và menu, không chứa toàn bộ nghiệp vụ. |
| `src/dsa_core/models/` | Kiểu bản ghi và enum | Mỗi kiểu khai báo đúng một lần; `KieuDuLieu.h` chỉ include các header model cần dùng, không khai báo trùng. |
| `src/dsa_core/structures/` | Cấu trúc tổ chức dữ liệu | Bảng băm, AVL, ma trận ghế, heap... theo phương án được chọn; không chứa menu hay thao tác ghi CSV. |
| `src/dsa_core/algorithms/` | Tìm kiếm, sắp xếp, Top K | Hàm giải thuật nhận dữ liệu/khóa, trả kết quả; không tự sửa nghiệp vụ hay in Console. |
| `src/dsa_core/repositories/` | Quản lý bản ghi và chỉ mục trong bộ nhớ | Một kho cho mỗi loại dữ liệu; chịu trách nhiệm truy xuất và cập nhật chỉ mục. Không phải cơ sở dữ liệu SQL. |
| `src/dsa_core/services/` | Kiểm tra và xử lý MC1, MC2, R1–R3 | Phối hợp các kho và giải thuật; nhận tham số, trả kết quả/lỗi; không trực tiếp `cin`/`cout`. |
| `src/persistence/` | Khởi tạo, đọc/ghi dữ liệu | Nạp đúng một nguồn; kiểm tra toàn vẹn trước khi công bố dữ liệu; không thực hiện nghiệp vụ đặt vé. |
| `src/presentation/` | Menu, nhập, hiển thị kết quả | Gọi service; không tự sửa bản ghi, ghế, điểm hoặc doanh thu. |
| `data/` | Dữ liệu mẫu/lưu trữ CSV nếu sử dụng | Dữ liệu chạy thử tách khỏi dữ liệu chuẩn; không nạp chồng dữ liệu mẫu lên dữ liệu đã lưu. |
| `tests/` | Kiểm thử chức năng và tích hợp | Dùng dữ liệu kiểm thử riêng; không sửa dữ liệu demo. |
| `benchmarks/` | Sinh tập lớn và đo hiệu năng | 10.000/100.000 suất riêng; không tính thời gian nhập/xuất Console vào truy vấn. |
| `docs/`, `README.md` | Tài liệu và hướng dẫn | Cập nhật cùng mã nguồn; ghi rõ cách build và các phương án DSA thực tế. |

### 7.3. Phân công quyền phụ trách file

| Khu vực | Nguyễn Ngọc Hà (TV1) | Hà Minh Tú (TV2) | Nguyễn Khánh Toàn (TV3) |
|---|---|---|---|
| `models/` | `Phim.h`, `SuatChieu.h`; tổng hợp `KieuDuLieu.h` | `PhongChieu.h`, `Ghe.h`, `DonHang.h`, `Ve.h` | `KhachHang.h`, `ThongKePhim.h` |
| `structures/` | `BangBam.h`, `CayAVL.h` nếu chọn; chia sẻ cấu trúc chung | `MaTranGhe.h`, `TapMaGhe.h` nếu cần | `DanhSachLienKet.h`, `Heap.h` nếu chọn |
| `algorithms/` | `Search/`, `Sort/SapXepLichChieu.h` | Dùng lại giải thuật chung; kiểm tra ghế ở R2 | `Sort/SapXepLichSu.h`, `TopK/` |
| `repositories/` | `KhoPhim.*`, `KhoSuatChieu.*` | `KhoPhongChieu.*`, `KhoGheTheoSuat.*`, `KhoDonHang.*`, `KhoVe.*` | `KhoKhachHang.*`; chỉ mục lịch sử/thống kê dẫn xuất từ đơn/vé |
| `services/` | `QuanLyPhim.*` (MC1/MC2) | `QuanLyDatVe.*` (R2) | `QuanLyKhachHang.*` (R1), `ThongKe.*` (R3) |
| `persistence/` | `DuLieuPhim.*`, điều phối `DuLieuMau.*` | `DuLieuDatVe.*`, chủ trì `LuuTru.*` | `DuLieuKhachHang.*`, phối hợp lưu điểm |
| `presentation/` | `MenuChinh.*`, `MenuPhim.*` | `MenuDatVe.*` | `MenuKhachHang.*`, `MenuThongKe.*` |
| `main.cpp`, `benchmarks/` | Chủ trì tích hợp và benchmark | Phối hợp kết nối | Phối hợp kết nối |
| `tests/` | `KiemThuMC.cpp` | `KiemThuR2.cpp` | `KiemThuR1R3.cpp` |
| `data/` (nếu dùng) | `phim.csv`, `suat_chieu.csv` | `phong_chieu.csv`, `ghe.csv`, `don_hang.csv`, `ve.csv` | `khach_hang.csv` |
| `docs/`, `README.md`, `.gitignore` | Hà điều phối | Bổ sung phần R2 | Bổ sung phần R1/R3 |

`.*` là cặp header/source nếu có. Phân công trên xác định người chủ trì file, không cấm thành viên khác sử dụng hàm công khai. Thay đổi header dùng chung, cấu trúc chỉ mục hoặc định dạng lưu trữ cần cả nhóm thống nhất trước; không sao chép các kho dữ liệu để mỗi người có một bản riêng.

### 7.4. Vị trí các nhóm hàm đã phân công (mục 4–6)

Các đường dẫn dưới đây tính từ `src/`, trừ benchmark. Các tên hàm nghiệp vụ đã thống nhất giữ nguyên; những hàm có chức năng in được chuyển sang menu, hàm khởi tạo chuyển sang persistence. Service cung cấp dữ liệu/kết quả để menu hiển thị.

| Người | Đường dẫn | Các hàm / trách nhiệm |
|---|---|---|
| Hà | `persistence/DuLieuPhim.*` | `khoiTaoDanhSachPhim`, `khoiTaoLichChieu` |
| Hà | `dsa_core/services/QuanLyPhim.*` | `timPhimTheoMa`, `timPhimTheoTen`, `timPhimTheoTheLoai`, `timSuatChieuTheoMa`, `timSuatChieuTheoKhoangGio`, `kiemTraTrungLich`, `kiemTraMoBan`, `themPhim`, `suaThongTinPhim`, `themSuatChieu`, `suaSuatChieu`, `huySuatChieu` |
| Hà | `dsa_core/algorithms/Sort/SapXepLichChieu.h` | `sapXepLichChieu` và quy tắc thứ tự MC2 |
| Hà | `presentation/MenuPhim.*` | `hienThiThongTinRap`, `hienThiDanhSachPhim`, `hienThiPhimDangChieu`, `hienThiPhimSapChieu`, `xemChiTietPhim`, `hienThiLichChieu`, `menuQuanLyPhim` |
| Hà | `benchmarks/KiemChung.*` (từ gốc) | `sinhDuLieuMau`, `doThoiGianTimKiem` |
| Tú | `persistence/DuLieuDatVe.*` | `khoiTaoPhongChieu`, `khoiTaoSoDoGhe`, `khoiTaoDonHang`, `khoiTaoVe` |
| Tú | `dsa_core/services/QuanLyDatVe.*` | `timPhongTheoMa`, `kiemTraGheTonTai`, `kiemTraGheTrong`, `kiemTraTrungGhe`, `demGheTrong`, `demGheDaBan`, `chonGhe`, `boChonGhe`, `tinhGiaVe`, `tinhTongTien`, `thanhToanGiaLap`, `taoMaDonHang`, `taoMaVe`, `taoDonHang`, `taoVeDienTu`, `capNhatTrangThaiGhe`, `datMuaVe` |
| Tú | `presentation/MenuDatVe.*` | `hienThiDanhSachPhong`, `hienThiSoDoGhe`, `hienThiHoaDon`, `menuDatVe`, `menuQuanLyPhong` nếu cần |
| Toàn | `persistence/DuLieuKhachHang.*` | `khoiTaoKhachHang` |
| Toàn | `dsa_core/services/QuanLyKhachHang.*` | `timKhachHangTheoMa`, `timKhachHangTheoEmail`, `kiemTraTrungEmail`, `dangKy`, `dangNhap`, `dangXuat`, `capNhatThongTinTaiKhoan`, `xacDinhHangThanhVien`, `layMucGiamGia`, `tinhDiemTichLuy`, `capNhatDiemTichLuy`, `xemLichSuMuaVe`, `xemChiTietDonHang`, `kiemTraQuyenXemDonHang` (trả dữ liệu/kết quả, không in) |
| Toàn | `dsa_core/algorithms/Sort/SapXepLichSu.h` | `sapXepLichSuMuaVe` |
| Toàn | `dsa_core/services/ThongKe.*` | `thongKeSoVeDaBan`, `thongKeVeTheoPhim`, `tinhTongDoanhThu`, `thongKeDoanhThuTheoNgay`, `thongKeDoanhThuTheoTuan`, `thongKeDoanhThuTheoThang`, `tinhTyLeLapDay`, `timTopKPhimBanChay` (gọi giải thuật `TopK.h`) |
| Toàn | `presentation/MenuKhachHang.*`, `presentation/MenuThongKe.*` | `hienThiDanhSachKhachHang`, `hienThiThongTinTaiKhoan`, `menuKhachHang`, `menuThongKe`; in chi tiết đơn và thống kê từ service |

Các kho cung cấp hàm truy xuất/cập nhật nội bộ theo hợp đồng thống nhất, service giữ giao diện nghiệp vụ công khai; không định nghĩa lại cùng hàm ở hai tầng. Ví dụ `timSuatChieuTheoMa()` thuộc service, gọi thao tác tìm của kho. `thanhToanGiaLap()` nhận kết quả giả lập từ menu thay vì đọc bàn phím. `chonGhe()`/`boChonGhe()` chỉ sửa danh sách lựa chọn tạm. `dangNhap()` nhận tham số từ menu và xác thực mô phỏng.

### 7.5. Quy tắc tổ chức và biên dịch

- Tạo đúng đường dẫn, phân biệt chữ hoa/thường; tên thư mục theo cây, tên file PascalCase không dấu (trừ `main.cpp`, `README.md`, tên tài liệu và CSV). Header dùng include guard hoặc `#pragma once`.
- Header khai báo, source định nghĩa; template có thể định nghĩa trong header. Không include `.cpp`. Dùng đường dẫn include thống nhất tính từ `src/` khi đã cấu hình include path.
- Build tất cả source cần thiết trong `src/` thành một chương trình Console. Không build chung các test/benchmark có `main()` riêng. Nếu benchmark được gọi từ menu quản trị, build `KiemChung.cpp` cùng ứng dụng nhưng không định nghĩa `main()` thứ hai. Ghi danh sách source và lệnh build thực tế trong README; chưa có mã nguồn nên chưa thể xác nhận lệnh biên dịch.
- Không tạo file rỗng chỉ để đủ cây: ưu tiên model, kho, service, menu và dữ liệu mẫu, rồi bổ sung giải thuật/chỉ mục đã chọn, kiểm thử, lưu/nạp.
- Không thêm API/PHP/SQL khi chưa hoàn thành Console. Các thư mục rỗng chưa được Git theo dõi; chỉ commit khi có nội dung cần thiết.

## 8. Hợp đồng kết nối giữa các module

### 8.1. Các hàm giao tiếp quan trọng

Tên và kiểu dưới đây minh họa một hợp đồng tối thiểu có thể thống nhất. Nhóm được điều chỉnh kiểu tham số theo cách tổ chức dữ liệu đã chọn; khai báo trong `.h` phải khớp định nghĩa `.cpp`. Có thể truyền đối tượng quản lý hoặc dữ liệu bằng tham chiếu thay vì dùng biến toàn cục.

| Hàm | Bên cung cấp | Bên sử dụng | Đầu vào / đầu ra cần thống nhất |
|---|---|---|---|
| `timPhimTheoMa()` | Hà | Tú, Toàn | mã phim → bản ghi hoặc không tìm thấy |
| `timSuatChieuTheoMa()` | Hà | Tú, Toàn | mã suất → bản ghi hoặc không tìm thấy |
| `timSuatChieuTheoKhoangGio()` | Hà | Menu | ngày, giờ từ/đến, phim tùy chọn → danh sách suất |
| `kiemTraMoBan()` | Hà | Tú | suất, mốc giả lập → đủ điều kiện hay không |
| `timPhongTheoMa()` | Tú | Hà | mã phòng → phòng hoặc không tìm thấy |
| `demGheTrong()` | Tú | Hà, Toàn | mã suất → số ghế trống |
| `demGheDaBan()` | Tú | Hà, Toàn | mã suất → số ghế bán thành công |
| `datMuaVe()` | Tú | Menu chính | khách, suất, danh sách ghế, thanh toán → kết quả giao dịch |
| `timKhachHangTheoMa()` | Toàn | Tú | mã khách → tài khoản hoặc không tìm thấy |
| `layMucGiamGia()` | Toàn | Tú | hạng/điểm trước mua → phần trăm giảm |
| `tinhDiemTichLuy()` | Toàn | Tú | giá thực trả từng vé → số điểm |
| `capNhatDiemTichLuy()` | Toàn | Luồng giao dịch R2 | mã khách và tổng điểm cần cộng |
| `xemLichSuMuaVe()` | Toàn | Menu tài khoản | khách hiện hành → danh sách đơn |
| `timTopKPhimBanChay()` | Toàn | Menu thống kê | K → danh sách phim và số vé |
| `tinhTongDoanhThu()` | Toàn | Menu thống kê | dữ liệu vé thành công → tổng tiền |

### 8.2. Nguyên tắc tích hợp

1. Dùng cùng một bộ dữ liệu trong bộ nhớ. Không khởi tạo lại dữ liệu khi chuyển menu; chỉ reset khi chủ động chạy ca kiểm thử.
2. Không khai báo struct trùng tên tại nhiều file. Chỉ `#include` header; không `#include` file `.cpp`.
3. Tách hàm xử lý nghiệp vụ khỏi hàm nhập/xuất Console; tuân thủ trách nhiệm từng tầng ở mục 7 để dễ kiểm thử và tái sử dụng.
4. Khi trả con trỏ/tham chiếu đến phần tử vector, không giữ chúng qua các thao tác có thể làm vector cấp phát lại. Có thể truyền mã định danh rồi tra cứu lại.
5. Dữ liệu ghế đã bán, lịch sử, doanh thu và Top K phải phản ánh cùng danh sách đơn/vé. Các chỉ mục hoặc bộ đếm dẫn xuất phải cập nhật đồng bộ hoặc tái tạo từ nguồn chuẩn.
6. Chỉ một nơi điều phối việc ghi giao dịch (`datMuaVe()`). Trước khi thay đổi dữ liệu, kiểm tra tất cả điều kiện, chuẩn bị đơn/vé và xác nhận thanh toán. Nếu có lỗi lúc ghi, cần khôi phục trạng thái trước đó; không coi nhiều thao tác ghi file rời rạc là một giao dịch nguyên tử.
7. Khi chương trình mới chạy: nạp dữ liệu phim, phòng, suất, khách, đơn/vé; kiểm tra liên kết; tái tạo trạng thái ghế/chỉ mục/thống kê; mở menu. Nếu nạp dữ liệu đã lưu thì không nạp chồng dữ liệu mẫu.
8. Chỉ menu quản trị được thực hiện chức năng thêm/sửa/hủy theo phạm vi mô phỏng; không cho khách xem đơn của người khác.

### 8.3. Luồng mua vé chung

```text
Menu chinh (Ha)
    -> Tim phim / tim lich (MC2 - Ha)
    -> Tra cuu ma suat (MC1 - Ha)
    -> Xac nhan tiep tuc
    -> Hien thi / chon ghe (R2 - Tu)
    -> Dang nhap neu can, lay hang thanh vien (Toan)
    -> Tinh gia va xac nhan thanh toan (Tu)
    -> Kiem tra lai toan bo dieu kien
        -> Loi: khong thay doi du lieu
        -> Thanh cong: tao don, ve, cap nhat ghe
                       + cap nhat diem / chi muc lien quan
    -> In hoa don (Tu)
    -> Xem lich su (R1 - Toan), thong ke (R3 - Toan)
```

### 8.4. Luồng kết nối giữa các tầng mã nguồn

```text
src/main.cpp
  ├── persistence/ (khởi tạo/nạp một lần, lưu qua cơ chế chung)
  └── presentation/ (menu Console)
          ↓ gọi hàm công khai
      dsa_core/services/ (MC1, MC2, R1, R2, R3)
          ├── repositories/ (bản ghi nguồn và chỉ mục)
          ├── algorithms/ (giải thuật)
          └── models/ (kiểu dữ liệu)
      repositories/ → structures/ + models/
      algorithms/   → structures/ + models/ khi cần
      persistence/  → repositories/ + models/; đọc/ghi data/ nếu có
```

- `main.cpp` tạo mỗi kho một lần, truyền tham chiếu cho service, rồi truyền service cho menu. Không tạo kho mới khi đổi menu; đồng hồ mô phỏng cũng dùng chung.
- Header chỉ khai báo giao diện cần thiết, có include guard hoặc `#pragma once`. Tầng thấp không include menu. Dùng khai báo trước hoặc hàm giao tiếp qua header để tránh vòng phụ thuộc giữa các service; không include `.cpp`.
- `QuanLyPhim` xử lý MC1/MC2, lấy thông tin ghế thông qua giao diện tra cứu của Tú. Khi chuyển sang mua vé, `QuanLyDatVe` kiểm tra lại điều kiện mở bán và ghế; lấy hạng trước giao dịch từ `QuanLyKhachHang`. Các hàm tra cứu không tạo giao dịch.
- R2 là nơi duy nhất điều phối ghi giao dịch: kiểm tra toàn bộ, chuẩn bị đơn/vé/điểm, xác nhận thanh toán giả lập rồi cập nhật các kho và chỉ mục liên quan; lỗi thì giữ/khôi phục toàn bộ trạng thái trước mua. Không ghi dữ liệu từ menu.
- R1 đọc đơn/vé do Tú quản lý, kiểm tra quyền tài khoản; R3 tính từ vé thành công hoặc chỉ mục dẫn xuất đồng bộ. Không sao chép thành một nguồn đơn/vé độc lập. Khi dùng lưu/nạp, lưu nhất quán toàn bộ giao dịch theo cơ chế chung; không ghi từng file rời rồi mặc định là nguyên tử.
- Ví dụ MC1: `MenuPhim.cpp` nhận SC001 → `QuanLyPhim.cpp` → `KhoSuatChieu.cpp` (dùng chỉ mục/giải thuật đã chọn) → trả thông tin `SuatChieu` và số ghế trống → menu hiển thị, chỉ chuyển R2 sau xác nhận.

## 9. Thiết kế menu chính Console

```text
==========================================
           CINEMAHUB - NHOM 08
       HE THONG DAT MUA VE XEM PHIM
==========================================
1. Thong tin rap chieu phim
2. Danh sach phim dang chieu
3. Danh sach phim sap chieu
4. Tim kiem phim
5. Tim kiem lich chieu (MC2)
6. Tra cuu ma suat chieu (MC1)
7. Dat mua ve xem phim (R2)
8. Tai khoan thanh vien
9. Lich su mua ve (R1)
10. Quan tri he thong
0. Thoat chuong trinh
Nhap lua chon:
```

Mục 7 phải đi qua bước tra cứu/xác nhận suất nếu chưa chọn suất hợp lệ. Mục 10 gồm quản trị phim/lịch (Hà), phòng/ghế (Tú), thống kê (Toàn); benchmark có thể đặt trong menu quản trị hoặc chạy riêng. Kiểm tra nhập sai, lựa chọn ngoài phạm vi, chuỗi rỗng; luôn có lựa chọn quay lại. Không cần dùng thư viện đồ họa.

## 10. Kiểm thử và tiêu chí nghiệm thu

Mỗi ca bắt đầu từ dữ liệu mẫu chuẩn (trừ ca kiểm tra liên tiếp có ghi rõ). Dùng các kết quả ở mục 7.7 của D2 mở rộng thay cho ví dụ rời ở mục 4. Đây là kết quả mong đợi, chưa phải kết quả chạy code thực tế.

| Mã | Thao tác | Kết quả mong đợi | Phụ trách |
|---|---|---|---|
| MC1-01 | SC001 | P001, R02, 18:00–19:45 ngày 05/12, 75.000 đ, 13 ghế trống; chưa tạo đơn | Hà |
| MC1-02 | SC006 | P003, R03, 18:00–21:00; không nhầm SC001 | Hà |
| MC1-03 | Mã rỗng/không tồn tại | Báo lỗi | Hà |
| MC2-01 | 05/12, [18:00, 22:00) | SC001, SC006, SC019, SC005, SC023, SC027, SC003; loại SC007 | Hà |
| MC2-02 | 05/12, cả ngày, P002 | SC002, SC005, SC007 | Hà |
| MC2-03 | 06/12, cả ngày | 27 suất, 18 phim | Hà |
| MC2-04 | Từ = đến / từ > đến | Rỗng / báo lỗi | Hà |
| MC2-05 | Thêm suất R02 lúc 19:50 ngày 05/12 | Từ chối vì SC001 kết thúc 19:45, dọn đến 20:00 | Hà |
| MC2-06 | Hủy hoặc chưa công bố SC011 | Không xuất hiện trong MC2 | Hà |
| MC2-07 | Mốc giả lập 19:00 ngày 05/12 | Loại suất bắt đầu lúc 19:00 hoặc sớm hơn | Hà |
| MC2-08 | Sửa giờ/phòng SC001 đã bán vé | Từ chối | Hà |
| R1-01 | KH001 mở lịch sử | DH000005 → DH000001 | Toàn |
| R1-02 | KH001 mở DH000002 | Từ chối vì thuộc KH002 | Toàn |
| R1-03 | KH006 mở lịch sử | Không có đơn | Toàn |
| R2-01 | KH001 mua A3, A4 tại SC001, thanh toán thành công | DH000009, V000015–V000016, 150.000 đ, +14 điểm, 11 trống, 6 bán | Tú |
| R2-02 | Mua A2/A3, A3/A3, A6 hoặc mã ghế không tồn tại | Từ chối toàn bộ, không thay đổi dữ liệu | Tú |
| R2-03 | Ghế hợp lệ, thanh toán thất bại | Không tạo đơn/vé, không cập nhật ghế/điểm/thống kê | Tú |
| R2-04 | Mua ghế VIP còn trống | Phụ thu 20.000 đ trước ưu đãi | Tú |
| R2-05 | Suất đóng bán, hết ghế, đã bắt đầu | MC1 vẫn trả đúng thông tin; không được mua | Hà, Tú |
| R3-01 | Top 5 trước giao dịch | P001:4, P009:3, P003:2, P004:2, P005:2 | Toàn |
| R3-02 | Sau R2-01 | P001:6, tổng 16 vé, 9 đơn, 1.197.250 đ | Toàn |
| R3-03 | K=0; K=100; bằng số vé | Báo lỗi; trả toàn bộ phim có vé; mã tăng | Toàn |
| SYS-01 | Khởi động lại sau giao dịch đã lưu | Đơn, vé, ghế, điểm và thống kê giữ nguyên, không nhân đôi | Cả nhóm |

### 10.1. Kịch bản demo tích hợp

Tại mốc giả lập 08:00 ngày 05/12/2026, tìm lịch 18:00–22:00 → chọn SC001 → xác nhận → chọn A3, A4 → đăng nhập KH001 → thanh toán thành công → xem hóa đơn → xem lịch sử → xem Top K.

| Chỉ tiêu | Trước | Sau |
|---|---:|---:|
| Số đơn | 8 | 9 |
| Số vé | 14 | 16 |
| Doanh thu (VND) | 1.047.250 | 1.197.250 |
| Ghế trống SC001 | 13 | 11 |
| Ghế đã bán SC001 | 4 | 6 |
| Điểm KH001 | 25 | 39 |
| Vé Doraemon P001 | 4 | 6 |

Hóa đơn dự kiến:

```text
CINEMAHUB - HOA DON
Ma don: DH000009
Khach: KH001
Phim: Doraemon | Suat: SC001 | Phong: R02
Ghe: A3, A4
So ve: 2 | Gia moi ve: 75000 VND
Phu thu: 0 | Giam gia: 0%
Tong tien: 150000 VND
Diem cong: 14
THANH TOAN THANH CONG
```

### 10.2. Benchmark của Hà

- Sinh hai tập dữ liệu 10.000 và 100.000 suất qua nhiều ngày/năm, bảo đảm mã duy nhất, lịch hợp lệ, không phải số suất trong một ngày.
- MC1: đối chứng tìm tuần tự; thử mã đầu/giữa/cuối và mã không tồn tại.
- MC2: đối chứng duyệt, lọc, sắp xếp; thử khoảng rỗng, 1 giờ, 4 giờ, cả ngày, có/không lọc phim; kiểm tra biên và đồng giờ.
- Dùng cùng tập bản ghi và cùng truy vấn cho mỗi phương án; xác minh kết quả đúng trước khi so thời gian.
- Dùng `std::chrono::steady_clock`, lặp đủ lần và ghi trung vị, số lần lặp, trình biên dịch, cấu hình máy. Không tính đọc file hoặc in Console vào thời gian truy vấn; ghi riêng chi phí xây chỉ mục và cập nhật nếu so sánh.
- Thử thêm/sửa/hủy suất chưa có vé rồi chạy lại cả MC1 và MC2; phân tích bộ nhớ và tính nhất quán.
- Không tự đặt số liệu benchmark khi chưa đo thực tế.

Mẫu bảng ghi kết quả:

| Quy mô | Truy vấn | Phương án | Số lần lặp | Trung vị (đơn vị) | Kết quả đúng? |
|---:|---|---|---:|---|---|
| 10.000 | MC1 | Duyệt tuần tự | | | |
| 10.000 | MC1 | Chỉ mục đã chọn | | | |
| 100.000 | MC1 | Duyệt tuần tự / chỉ mục | | | |
| 10.000 | MC2 | Duyệt, lọc, sắp xếp | | | |
| 10.000 | MC2 | Chỉ mục thời gian | | | |
| 100.000 | MC2 | Duyệt, lọc, sắp xếp / chỉ mục | | | |

## 11. Tiến độ đề xuất (7 ngày)

| Ngày | Nguyễn Ngọc Hà | Hà Minh Tú | Nguyễn Khánh Toàn |
|---|---|---|---|
| 1 | Chốt struct phim, suất, menu | Chốt struct phòng, ghế, đơn, vé | Chốt struct khách, hạng, thống kê |
| 2 | Nạp 22 phim, 189 suất | Nạp 6 phòng, 8 đơn, 14 vé | Nạp 6 khách, đối soát điểm |
| 3 | MC1, tìm kiếm phim | Sơ đồ và chọn ghế | Đăng nhập, ưu đãi, tích điểm |
| 4 | MC2, quản lý lịch | Kiểm tra ghế, tính tiền | R1, chi tiết đơn |
| 5 | Quản trị, sinh dữ liệu/benchmark | Thanh toán, tạo đơn/vé | R3, doanh thu |
| 6 | Ghép menu, chạy tích hợp | Kết nối luồng mua, lưu/nạp | Kết nối lịch sử, thống kê |
| 7 | Benchmark, báo cáo | Kiểm thử R2, báo cáo | Kiểm thử R1/R3, tổng hợp slide |

Đây là mốc làm việc đề xuất, không phải hạn nộp chính thức. Nếu thiếu thời gian, ưu tiên 5 yêu cầu trọng tâm và dữ liệu nhất quán trước chức năng quản trị phụ, trang trí Console hoặc web.

## 12. Báo cáo, Git và bảo vệ đồ án

| Hạng mục | Hà | Tú | Toàn |
|---|---|---|---|
| D2 | MC1, MC2; xung đột yêu cầu | R2 | R1, R3 |
| D3 | So sánh chỉ mục/giải thuật tìm kiếm | Thiết kế ghế và giao dịch | Thiết kế lịch sử và Top K |
| Hiện thực (D4 dự kiến) | Phim, lịch, menu | Đặt vé | Khách, lịch sử, thống kê |
| Kiểm chứng D5 | Benchmark 2 quy mô | Kiểm thử nhất quán R2 | Kiểm thử R1/R3, đối soát |
| Minh chứng | Ảnh Console và bảng đo | Ảnh sơ đồ, hóa đơn, lỗi | Ảnh lịch sử, điểm, Top K |
| Thuyết trình | Giới thiệu, MC1/MC2 | Demo R2 | Demo R1/R3, kết luận |

Tên và yêu cầu chính thức của D3–D5 phải đối chiếu rubric giảng viên. Mỗi thành viên cần giải thích được cấu trúc dữ liệu, đầu vào/đầu ra, giả mã, độ phức tạp, ca biên và kết quả module mình.

### 12.1. Quy trình quản lý code trên GitHub

1. Hà tạo cấu trúc ban đầu, README, `.gitignore`, thống nhất model và header giao tiếp với Tú, Toàn; commit lên nhánh `main` sau khi kiểm tra.
2. Mỗi thành viên tạo nhánh riêng (ví dụ `ha-mc1-mc2`, `tu-r2`, `toan-r1-r3`) từ phiên bản chung mới nhất; làm đúng các đường dẫn được phân công ở mục 7.3–7.4.
3. Commit theo nhóm chức năng nhỏ, ghi rõ nội dung thay đổi. Có thể tạo/chỉnh file trực tiếp trên GitHub nhưng vẫn cần tải về và biên dịch, chạy test trước khi hợp nhất.
4. Mở pull request vào `main`, mô tả file đã sửa, ca thử và các thay đổi giao diện hàm. Người sở hữu file chung tham gia xem xét; không tự ý sửa hoặc ghi đè phần người khác.
5. Hà điều phối merge sau khi cả nhóm kiểm tra build và demo tích hợp. Đồng bộ nhánh với bản mới nhất trước khi tiếp tục; xử lý xung đột cùng người phụ trách file.
6. Không commit executable, thư mục build, dữ liệu chạy tạm hoặc thông tin thật; giữ dữ liệu mẫu chuẩn và tài liệu hướng dẫn trong repository.

## 13. Checklist chung trước khi nộp

- [ ] Thống nhất tên tiếng Việt không dấu và chữ ký hàm trong header.
- [ ] Cây thư mục thực tế đúng mục 7; mỗi kiểu dữ liệu có một định nghĩa, mỗi kho có một nguồn bản ghi, giao diện tách khỏi nghiệp vụ.
- [ ] Các đường dẫn, quyền phụ trách, hướng dẫn build và ca kiểm thử được cập nhật trên GitHub.
- [ ] Nạp đúng một bộ dữ liệu mẫu, kiểm tra mã và các liên kết.
- [ ] Chương trình C++ Console biên dịch và chạy được trên máy cả ba thành viên.
- [ ] MC1, MC2, R1, R2, R3 đạt kết quả mong đợi.
- [ ] Không bán trùng ghế, không ghi đơn thất bại, không cộng điểm hai lần.
- [ ] Lịch sử, doanh thu và Top K khớp dữ liệu vé.
- [ ] Kiểm thử trường hợp biên, nhập sai và lưu/nạp nếu đã triển khai.
- [ ] Có số liệu benchmark thực tế và phân tích độ phức tạp.
- [ ] Mỗi người nộp code, kết quả kiểm thử, phần báo cáo riêng.
- [ ] Ghép báo cáo, chuẩn bị slide, chạy thử kịch bản demo chung.
- [ ] Chỉ xem xét website lấy điểm cộng khi chương trình Console đã ổn định.

## 14. Tóm tắt giao nhiệm vụ

| Thành viên | Hàm trọng tâm | Sản phẩm chính |
|---|---|---|
| Nguyễn Ngọc Hà | `timSuatChieuTheoMa()`, `timSuatChieuTheoKhoangGio()` | Phim, lịch, MC1/MC2, benchmark, menu và tích hợp |
| Hà Minh Tú | `datMuaVe()` | Phòng, ghế, R2, giá, thanh toán, đơn và vé |
| Nguyễn Khánh Toàn | `xemLichSuMuaVe()`, `timTopKPhimBanChay()` | Tài khoản, điểm, R1/R3, doanh thu, thống kê |

**Mục tiêu cuối cùng: một chương trình C++ Console hoàn chỉnh dùng dữ liệu mẫu D2, năm yêu cầu DSA chạy đúng, ba thành viên đều có phần code và nội dung bảo vệ riêng.**
