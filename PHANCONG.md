# CinemaHub · Nhóm 08 | Hồ sơ đồ án DSA từ D1 đến D4

**DASA230179 · Cấu trúc dữ liệu và giải thuật**  
Giảng viên Nguyễn Trần Thi Văn · Đồ án chiếm 50% điểm học phần


**Tra cứu nhanh** · [D1](#d1) · [D2](#d2) · [D3](#d3) · [D4](#d4)

## 01 · Các mốc cần theo dõi

| Ngày học | Đầu việc | Điều kiện hoàn thành |
|---|---|---|
| 5 | Nhóm và lĩnh vực | Xác nhận danh sách nhóm và lĩnh vực đặt vé sự kiện/địa điểm. Đề quy định 4–5 người, hồ sơ hiện có 3 người. Cần có xác nhận ngoại lệ hoặc bổ sung người và phân công thực chất. |
| 7 | D1, D2 | Mỗi người nộp D1 độc lập trước thảo luận thiết kế. Nhóm nộp D2 với lý do chọn ba nghiệp vụ riêng. |
| 7–12 | Thiết kế liên tục | Ghi phiên bản lập luận trước từng lựa chọn. Xem lại theo tiến độ học. |
| 10 | Bản chạy đầu | Chạy được MC1, MC2 và có khung đọc/ghi. |
| 13 | Kiểm tra cài đặt | Đủ năm nghiệp vụ, ba tầng, hai cấu trúc tự viết, xử lý xung đột, unit test, nhật ký debug và Git. Xin xác nhận quy mô đo. |
| 14 | D3 | Nộp bản nháp chính thức, ghi rõ tác giả từng phần biện minh. |


<a id="d1"></a>

## D1 · Đọc hiểu cá nhân

Mỗi người viết tối đa một trang bằng lời của mình. Nếu đã thảo luận trước khi viết, ghi nhận đúng trình tự và hỏi giảng viên cách bổ sung. Giữ nguyên bản cá nhân đã nộp.

| Mục tự viết | Câu hỏi kiểm tra |
|---|---|
| Họ tên, MSSV, thời điểm, liên kết bản cá nhân | Ai viết và phiên bản nào được nộp? |
| Bối cảnh | Ai cần quyết định điều gì khi lượng vé hoặc lịch tăng? |
| Hai yêu cầu chung | Cho một đầu vào, đầu ra và ràng buộc của từng yêu cầu. |
| Khám phá riêng | Ngoài tìm suất, người dùng cần thao tác nào và vì sao? |
| Phản ví dụ | Khi hai suất cùng giờ hoặc hai khách cùng chọn một ghế, cách xử lý đơn giản sai ở đâu? |
| Điều cần xác nhận | Giả định nào về dữ liệu, quy mô hoặc tần suất cần được kiểm tra? |

<a id="d2"></a>

## D2 · Yêu cầu và bài toán

Phần dưới giữ bộ dữ liệu gốc để các thành viên đối chiếu kết quả. Mốc thời gian demo cố định giúp các lần chạy có thể so sánh với nhau.

## 1. LĨNH VỰC VÀ BÀI TOÁN

Sản phẩm D2 – Tài liệu Yêu cầu & Bài toán (giai đoạn Conceive).

#### 1.1. Lĩnh vực được chọn và lý do lựa chọn

Nhóm 08 chọn lĩnh vực “Đặt vé sự kiện / địa điểm” trong danh sách đề bài, cụ thể là hệ thống đặt mua vé xem phim trực tuyến CinemaHub (Cinema Online Ticket Booking System).

**Lý do lựa chọn:** Khách hàng muốn chủ động xem phim, tìm lịch chiếu phù hợp, chọn chỗ ngồi và mua vé qua hệ thống mà không phải đến quầy thu ngân. Rạp cần quản lý lịch, ghế, đơn mua vé và số liệu bán vé chính xác khi dữ liệu tăng dần. Đây là lĩnh vực có nhu cầu tìm kiếm, truy xuất theo khoảng, quản lý nhóm bản ghi và cập nhật dữ liệu thường xuyên.

#### 1.2. Phát biểu bài toán

Một rạp chiếu phim có nhiều phòng, mỗi phim có thể có nhiều suất chiếu ở các ngày và giờ khác nhau. Khách hàng sử dụng hệ thống để xem phim đang chiếu hoặc sắp chiếu, chọn phim, ngày và suất chiếu. Sau khi kiểm tra thông tin suất và nhấn “Tiếp tục chọn ghế”, khách chọn một hoặc nhiều ghế, xác nhận thanh toán và nhận vé điện tử. Sau khi mua, khách có thể xem lại vé trong tài khoản cá nhân.

Quản trị viên cập nhật danh mục phim, phòng chiếu, lịch chiếu, giá vé, theo dõi số ghế còn trống, số vé đã bán, doanh thu và phim bán chạy. Mỗi ghế chỉ được bán một lần trong cùng một suất; một đơn nhiều ghế chỉ được ghi nhận khi toàn bộ ghế hợp lệ và thanh toán thành công.

**Bài toán DSA:** Xây dựng hệ thống lưu trữ các bản ghi tăng dần theo thời gian, trả lời nhanh các truy vấn nghiệp vụ và giữ dữ liệu nhất quán sau mỗi giao dịch. Hiệu quả truy vấn sẽ được kiểm chứng ở quy mô lớn.

#### 1.3. Đối tượng sử dụng và phạm vi

| Đối tượng | Nhu cầu |
| --- | --- |
| Khách hàng (chính) | Xem phim, tìm lịch, chọn ghế, mua vé, xem vé điện tử và lịch sử mua vé. |
| Quản trị viên | Quản lý phim, phòng, lịch, giá; kiểm soát vé và xem báo cáo. |

**Trong phạm vi:** Mô phỏng một rạp nhiều phòng, dùng giờ Việt Nam (UTC+7). Phiên bản bắt buộc của nhóm là chương trình C++ Console, sử dụng bộ dữ liệu mẫu tại mục 7, xử lý từng yêu cầu mua lần lượt. Nhóm dùng Console có chú thích để trình bày kết quả và các bước xử lý. Giao diện web là tùy chọn. Hệ thống mô phỏng cả trường hợp thanh toán thành công và thất bại.

**Ngoài phạm vi:** Không tích hợp ngân hàng, ví điện tử, email/SMS thật, ứng dụng di động, quản lý kho hoặc nhân sự. Vé mua thành công không được hủy, đổi hay hoàn tiền trong phạm vi đồ án. Dữ liệu khách hàng là giả lập.

#### 1.4. Mô tả các nhóm chức năng của hệ thống

Tám nhóm chức năng dưới đây mô tả hệ thống theo nhu cầu thực tế. Năm yêu cầu MC1, MC2 và R1–R3 là các thao tác xử lý dữ liệu trọng tâm nằm bên trong các nhóm chức năng này.

| Mã / Nhóm chức năng | Nội dung nghiệp vụ |
| --- | --- |
| M01 – Thông tin rạp | Hiển thị giờ mở cửa, đóng cửa, nội quy, bảng giá và chính sách vé đã mua không hủy/đổi. |
| M02 – Danh sách phim | Hiển thị phim đang chiếu, sắp chiếu; tìm theo tên, thể loại; xem nội dung, thời lượng, độ tuổi. |
| M03 – Lịch chiếu | Chọn phim, ngày và khung giờ (MC2); xem đúng thông tin suất đã chọn (MC1), xác nhận trước khi chuyển sang chọn ghế. |
| M04 – Chọn ghế và mua vé | Sau khi khách xác nhận suất, hiển thị sơ đồ ghế; chọn/bỏ chọn ghế, tính tiền, kiểm tra ghế, thanh toán giả lập, tạo đơn và vé (R2). |
| M05 – Tài khoản, thành viên | Đăng ký miễn phí, đăng nhập, cập nhật tên/email/số điện thoại; tích điểm và hưởng ưu đãi. |
| M06 – Vé đã mua | Hiển thị mã vé điện tử; xem lịch sử và chi tiết các đơn của chính khách đang đăng nhập (R1). |
| M07 – Quản trị dữ liệu | Thêm/sửa phim, phòng, sơ đồ ghế, suất và giá; kiểm tra trùng lịch và bảo toàn đơn đã mua. |
| M08 – Thống kê, kiểm soát vé | Số ghế trống/đã bán, doanh thu ngày/tuần/tháng, tỷ lệ lấp đầy, Top K phim bán chạy (R3). |

#### 1.5. Quy trình đặt mua vé

1. Mở chương trình Console → xem phim hoặc chọn ngày, khung giờ phù hợp.

2. Chọn một suất chiếu → xem thông tin phim, ngày giờ, phòng, giá và tình trạng còn ghế (MC1).

3. Kiểm tra thông tin, chọn “Tiếp tục chọn ghế” nếu suất còn mở bán và còn ghế → xem sơ đồ, chọn ghế (R2), kiểm tra tổng tiền và ưu đãi.

4. Đăng nhập nếu chưa đăng nhập → xác nhận thanh toán giả lập.

5. Hệ thống kiểm tra lại ghế, ghi nhận giao dịch thành công → tạo vé điện tử, cập nhật số ghế đã bán, điểm thành viên và thống kê.

6. Khách xem lại vé trong mục lịch sử mua vé; không được hủy hoặc đổi vé đã mua.

Tầng giao diện chỉ nhận lựa chọn và hiển thị kết quả. Tầng DSA Core thực hiện các truy vấn, kiểm tra và cập nhật; tầng lưu trữ chỉ nạp và lưu dữ liệu. Thiết kế cụ thể sẽ được trình bày ở D3.

#### 1.6. Đặc tả màn hình và thao tác người dùng


| Màn hình / mã | Thao tác chính | Kết quả và trạng thái cần hiển thị |
| --- | --- | --- |
| Trang chủ / M01–02 | Xem phim đang/sắp chiếu; đặt vé nhanh; thông tin rạp. | Danh sách theo trạng thái; điều hướng tới lịch hoặc chi tiết phim. |
| Chi tiết phim / M02 | Xem thể loại, thời lượng, phân loại tuổi, nội dung; chọn ngày. | Suất của phim đã chọn; thông báo chưa có lịch. |
| Lịch chiếu / MC2 | Lọc ngày, giờ từ–đến, phim (tùy chọn). | Danh sách tăng dần theo giờ và mã; rỗng hoặc lỗi khoảng giờ. |
| Xác nhận suất / MC1 | Chọn đúng một suất; quay lại hoặc tiếp tục. | Phòng, giờ, giá, ghế trống; không cho tiếp tục nếu không mua được. |
| Chọn ghế / R2 | Chọn/bỏ ghế; xem giá tạm tính. | Ký hiệu ghế trống/đã bán/không bán/đang chọn; không tạo vé. |
| Thanh toán / R2 | Đăng nhập, xem ưu đãi, xác nhận giả lập. | Thành công: mã đơn/vé; thất bại: thông báo, không đổi dữ liệu. |
| Tài khoản / M05–06, R1 | Xem điểm, hạng, lịch sử; chọn đơn. | Chỉ hiển thị dữ liệu của khách đang đăng nhập. |
| Quản trị / M07–08, R3 | Quản lý phim/phòng/suất, xem Top K và doanh thu. | Kiểm tra trùng lịch, ràng buộc vé; thống kê dựa trên giao dịch thành công. |

#### 1.7. Ràng buộc chung về phạm vi, vai trò và thao tác Console

- **RB-01** – Bắt buộc chạy được bằng C++ Console với dữ liệu mẫu mục 7; không phụ thuộc website, Internet, SQL hay tài khoản thật. Website chỉ được làm sau khi các yêu cầu trọng tâm đã đạt.

- **RB-02** – Menu chỉ nhận lựa chọn hợp lệ; nhập chữ vào ô số, số ngoài phạm vi, chuỗi rỗng hoặc dữ liệu sai định dạng phải báo lỗi và cho nhập lại hoặc quay về. Không treo chương trình, không lặp vô hạn; khi kết thúc đầu vào phải thoát an toàn.

- **RB-03** – Khách chưa đăng nhập được xem phim và lịch, nhưng không được xác nhận mua hoặc xem lịch sử. Khách đăng nhập chỉ thao tác trên tài khoản hiện tại. Chức năng quản trị nằm ở chế độ quản trị riêng, có xác thực giả lập; không dùng mã khách nhập tùy ý để cấp quyền.

- **RB-04** – Bắt đầu ở thời điểm mô phỏng 08:00 ngày 05/12/2026 (UTC+7); toàn bộ module dùng cùng một đồng hồ giả lập. Không dùng giờ máy thật để vô tình làm hết hạn toàn bộ lịch mẫu. Khi thử thời điểm khác phải ghi rõ và khôi phục sau ca thử.

- **RB-05** – Thao tác xem, tìm kiếm, chọn/bỏ ghế hoặc quay lại menu không tạo đơn, không thay đổi ghế đã bán, điểm hay doanh thu. Mỗi giao dịch chỉ xử lý một khách và một suất; không hỗ trợ đặt đồng thời nhiều suất hoặc nhiều tiến trình.

- **RB-06** – Thông báo lỗi phải chỉ rõ nguyên nhân (mã sai, khoảng giờ sai, hết vé, không đủ quyền, thanh toán thất bại…). Không in thông báo thành công khi dữ liệu chưa được ghi nhận đầy đủ.

### 2. DỮ LIỆU VÀ QUY MÔ GIẢ ĐỊNH

Các bản ghi cần quản lý ở mức nghiệp vụ (chưa xác định cấu trúc dữ liệu).

| Bản ghi | Thông tin quan trọng |
| --- | --- |
| Phim | Mã phim, tên, thể loại, nội dung, thời lượng, độ tuổi, ngày khởi chiếu, trạng thái. |
| Phòng chiếu / Ghế | Mã phòng, số hàng/cột, mã ghế, loại ghế thường/VIP, phụ thu, có bán được hay không. |
| Suất chiếu | Mã suất duy nhất, mã phim, mã phòng, ngày giờ bắt đầu/kết thúc, giá cơ bản, trạng thái công bố và mở bán. |
| Trạng thái ghế theo suất | Mã suất, mã ghế, trạng thái trống/đã bán/không bán được. |
| Khách hàng | Mã khách, tên, email đăng nhập duy nhất, số điện thoại, điểm tích lũy. |
| Đơn đặt vé | Mã đơn, mã khách, mã suất, thời điểm mua, danh sách vé, tổng tiền thực trả. |
| Vé điện tử | Mã vé, mã đơn, mã suất, mã ghế, giá thực trả, điểm đã cộng, trạng thái. |
| Số liệu thống kê | Mã phim, tổng vé bán thành công; tổng doanh thu theo kỳ báo cáo. |

#### 2.1. Mối quan hệ dữ liệu

- Phim – suất chiếu: Một phim có nhiều suất; một suất chỉ thuộc một phim và một phòng.

- Phòng – ghế – suất: Mỗi phòng có sơ đồ ghế. Trạng thái ghế được quản lý riêng theo từng suất. Ghế A1 của hai suất khác nhau độc lập.

- Khách – đơn – vé: Một khách có nhiều đơn; mỗi đơn thuộc một suất, gồm một hoặc nhiều vé. Một vé tương ứng đúng một ghế đã bán.

- Thống kê: Mỗi vé bán thành công được tính đúng một lần cho phim của suất tương ứng.

#### 2.2. Quy mô và mẫu truy cập dự kiến

Lịch chiếu được xem thường xuyên theo ngày giờ và theo mã suất; đơn và vé tăng dần sau mỗi giao dịch. Khách có thể xem lịch sử nhiều lần; sơ đồ ghế và số vé bán thay đổi sau khi mua thành công. Đây là giả định nghiệp vụ, chưa phải dữ liệu khảo sát.

MC1 và MC2 sử dụng cùng tập bản ghi suất chiếu giả lập ở hai quy mô 10.000 và 100.000 suất, trải qua nhiều ngày/năm. Chỉ các suất đủ điều kiện mới xuất hiện khi tìm lịch dành cho khách. Không coi số lượng này là số suất chiếu trong một ngày.

| Yêu cầu | Khi nào phát sinh? | Thao tác cần ưu tiên | Dữ liệu ảnh hưởng đến chi phí |
|---|---|---|---|
| MC1 | Khách chọn hoặc nhập mã suất | Tìm đúng một suất theo mã, kể cả khi suất đã đóng bán | Tổng số suất đã tích lũy |
| MC2 | Khách đổi ngày, giờ hoặc phim khi xem lịch | Lấy các suất bắt đầu trong khoảng và giữ đúng thứ tự | Tổng số suất, số suất trong khoảng và số kết quả sau lọc |
| R1 | Khách đăng nhập để xem lại đơn và vé | Lấy đủ đơn của đúng khách, mới nhất trước, kiểm tra quyền khi mở chi tiết | Tổng số đơn và số đơn của từng khách |
| R2 | Khách xác nhận mua một hoặc nhiều ghế | Kiểm tra từng cặp suất–ghế và ghi nhận toàn bộ đơn thành công | Số ghế được chọn, số vé đã bán và tần suất mua |
| R3 | Quản trị viên xem lại báo cáo sau các lượt bán | Tổng hợp vé thành công theo phim, xếp hạng và lấy K phim đầu | Tổng vé, số phim có vé và K |

Giả định khách xem lịch nhiều lần trước khi mua. Vào giờ cao điểm, nhiều giao dịch có thể diễn ra giữa hai lượt xem báo cáo. Nhóm cần kiểm tra cả trường hợp quản trị viên làm mới báo cáo sau mỗi giao dịch.

#### 2.3. Quy ước mã và kiểm tra dữ liệu

| Bản ghi / khóa nghiệp vụ | Quy tắc xác thực |
| --- | --- |
| Pxxx / mã phim | Duy nhất; tên không dùng làm khóa. Thời lượng nguyên dương; trạng thái đang/sắp/ngừng chiếu. |
| Rxx / mã phòng | Duy nhất; có số hàng/cột dương, danh sách ghế hợp lệ. |
| SC + số thứ tự / mã suất | Duy nhất toàn hệ thống, không tái sử dụng; ít nhất 3 chữ số (mở rộng khi sinh dữ liệu lớn); tham chiếu phim và phòng tồn tại. Giờ kết thúc = giờ bắt đầu + thời lượng. |
| Mã suất + mã ghế | Định danh ghế của một suất; cùng mã ghế ở hai suất là hai trạng thái riêng. |
| KHxxx / mã khách | Duy nhất; email không trùng; điểm nguyên không âm. |
| DHxxxxxx / mã đơn | Duy nhất; đúng một khách và một suất; tổng tiền bằng tổng các vé. |
| Vxxxxxx / mã vé | Duy nhất; thuộc một đơn và một ghế bán được; cặp suất–ghế không trùng. |
| Thống kê | Tổng vé theo phim và tổng tiền theo kỳ phải đối soát được với vé thành công. |

Quy mô demo: một rạp, 6 phòng; 22 phim trong danh mục, trong đó 18 phim khác nhau có lịch mỗi ngày; 27 suất/ngày trong 7 ngày (189 suất). Hai phim sắp chiếu chưa có lịch. Số liệu là thiết kế giả lập của nhóm, không phải lịch thực tế.

#### 2.4. Ràng buộc toàn vẹn dữ liệu và kiểm tra đầu vào

- **DL-01** – Các mã chuẩn dùng chữ hoa và chữ số: P + 3 chữ số, R + 2, KH + 3, DH/V + 6; SC ít nhất 3 chữ số. Cho phép bỏ khoảng trắng đầu/cuối khi nhập, sau đó đối chiếu mã chính xác. Không dùng tên làm khóa, không trùng hoặc tái sử dụng mã đã cấp. Quy mô benchmark dùng SC + 6 chữ số.

- **DL-02** – Tên phim, tên khách và email không được rỗng sau khi bỏ khoảng trắng. Thời lượng, số hàng/cột là số nguyên dương; giá và điểm không âm. Giá cơ bản của suất demo trong 65.000–90.000 đồng; phụ thu đúng mục 6.1. Phân loại tuổi và trạng thái phim lấy từ danh mục hợp lệ.

- **DL-03** – Ngày phải tồn tại trong lịch (kể cả năm nhuận); giờ 00:00–23:59, phút 00–59. Lưu hoặc so sánh cả ngày và giờ; giờ kết thúc 00:00 của suất đêm thuộc ngày kế tiếp. Không so sánh chuỗi ngày DD/MM/YYYY theo thứ tự từ điển.

- **DL-04** – Mọi suất tham chiếu phim và phòng có thật; mọi đơn tham chiếu khách và suất có thật; mọi vé tham chiếu đúng đơn, cùng suất và ghế hợp lệ trong phòng tương ứng. Một đơn thành công có ít nhất một vé; tổng tiền và tổng điểm cộng bằng tổng từng vé.

- **DL-05** – Cặp (mã suất, mã ghế) duy nhất trong các vé thành công; ghế không bán không được có vé. Số ghế trống = số ghế bán được − số ghế đã bán, không âm. Số ghế bán được = tổng vị trí − số ghế không bán.

- **DL-06** – Điểm hiện tại = điểm đầu kỳ + tổng điểm của các vé thành công của khách. Không cộng lại điểm khi nạp dữ liệu đã tính sẵn. Thống kê phải suy ra từ đơn/vé hoặc chỉ mục được cập nhật đồng bộ, không nhập tay một bộ số liệu độc lập.

- **DL-07** – Khi khởi tạo hoặc nạp dữ liệu, kiểm tra toàn bộ mã, tham chiếu và giá trị trước khi sử dụng. Nếu sai, báo bản ghi và trường gây lỗi; không ghi đè trạng thái hợp lệ bằng dữ liệu nạp dở. Cả ba module dùng chung một nguồn dữ liệu.

### 3. HAI YÊU CẦU BẮT BUỘC CHUNG (MC1, MC2)

#### 3.1. MC1 – Tra cứu chính xác thông tin suất chiếu

**Phát biểu**: Sau khi khách chọn một suất từ danh sách lịch chiếu, hệ thống tra cứu đúng bản ghi suất đó và hiển thị thông tin để khách kiểm tra. Chỉ khi khách chọn “Tiếp tục chọn ghế” và suất đủ điều kiện mua, hệ thống mới mở sơ đồ ghế (R2).

**Đầu vào**: Mã suất duy nhất tương ứng với suất khách chọn. Console nhận mã từ danh sách hoặc cho khách nhập trực tiếp.

**Đầu ra**: Một bản ghi suất chính xác: thông tin phim, ngày giờ, phòng, giá cơ bản và trạng thái mở bán; giao diện hiển thị thêm số ghế còn trống từ dữ liệu ghế. Nếu mã không tồn tại, thông báo lỗi.

**Ràng buộc**: Mã suất duy nhất, không rỗng; không nhầm các suất cùng phim hoặc giờ. Thông tin phải được cập nhật. Suất hết vé, đã bắt đầu, đã hủy hoặc không mở bán thì không cho tiếp tục chọn ghế.

**Cách xử lý**: Chọn suất → Console nhận mã suất → tra cứu đúng bản ghi → kiểm tra trạng thái và hiển thị thông tin. Khách có thể quay lại chọn suất khác hoặc chọn “Tiếp tục chọn ghế”. Khi xác nhận, kiểm tra lại điều kiện mở bán và còn ghế rồi mới chuyển sang R2.

**Lý do lựa chọn**: Khách cần kiểm tra đúng phim, ngày giờ, phòng và giá trước khi mua, tránh chọn nhầm. Khi dữ liệu suất tăng lớn, hệ thống phải tra cứu một bản ghi nhanh và chính xác.

**Tính chất truy cập**: Tra cứu chính xác một bản ghi theo mã suất duy nhất trên tập dữ liệu lớn; không yêu cầu sắp xếp kết quả.

##### Ví dụ minh họa

Ngày 05/12/2026, khách chọn Doraemon, suất 18:00. Chương trình nhận mã SC001 và hiển thị: phòng R02, giá cơ bản 75.000 VND, còn 13 ghế (theo sơ đồ mẫu R2), đang mở bán. Khách kiểm tra rồi chọn “Tiếp tục chọn ghế” mới thấy sơ đồ SC001. Nếu chưa xác nhận, khách vẫn ở bước xem thông tin và có thể chọn suất khác; chưa có ghế nào được đặt.

| Tình huống kiểm tra | Kết quả mong đợi |
| --- | --- |
| Khách nhấn suất SC001 tồn tại | Trả đúng SC001 và hiển thị thông tin; chưa mở sơ đồ ghế. |
| SC006 cũng bắt đầu lúc 18:00 | Không nhầm SC001 với SC006. |
| Mã không tồn tại hoặc bỏ trống | Thông báo lỗi phù hợp. |
| Suất hết vé, đã hủy hoặc đã bắt đầu | Hiển thị trạng thái phù hợp; không cho tiếp tục chọn ghế. |
| Khách nhấn “Tiếp tục chọn ghế” | Nếu suất còn mở bán và còn ghế, mở đúng sơ đồ suất; chưa tạo vé. |

**Tiêu chí nghiệm thu: MC2 tìm danh sách suất; MC1 xem đúng thông tin một suất; R2 chỉ mở sơ đồ sau khi khách xác nhận tiếp tục. MC1 không đặt ghế, không tạo đơn và không thay đổi dữ liệu.**

##### Ràng buộc chi tiết và điều kiện nghiệm thu MC1

- **MC1-RB01** – Đầu vào là đúng một mã suất hợp lệ; không dùng tên phim, giờ chiếu hoặc kết quả gần đúng để thay thế. Mã rỗng, không tồn tại hoặc sai định dạng phải báo lỗi, không trả bản ghi mặc định.

- **MC1-RB02** – Trả đúng mã, tên phim, phòng, ngày giờ bắt đầu/kết thúc, giá cơ bản, trạng thái công bố/mở bán và số ghế trống tại thời điểm truy vấn. Hai suất cùng phim hoặc cùng giờ vẫn là hai bản ghi riêng.

- **MC1-RB03** – Cho phép xem thông tin của suất tồn tại dù đã hủy, chưa công bố, đóng bán, hết vé hoặc đã bắt đầu; phải hiển thị trạng thái tương ứng và không cho tiếp tục đặt. Suất bắt đầu đúng thời điểm hiện tại cũng không được mua.

- **MC1-RB04** – Chỉ chuyển R2 khi người dùng xác nhận và kiểm tra lại: suất đã công bố, đang mở bán, chưa hủy, thời điểm bắt đầu lớn hơn hiện tại, còn ít nhất một ghế bán được đang trống. Quay lại không giữ ghế hay tạo đơn.

- **MC1-RB05** – Sau thêm/sửa/hủy hợp lệ, truy vấn theo mã phải phản ánh dữ liệu hiện hành; kết quả phải trùng với đối chứng duyệt tuần tự. MC1 không làm thay đổi bản ghi nghiệp vụ.

#### 3.2. MC2 – Tìm kiếm lịch chiếu theo ngày và khung giờ

**Phát biểu**: Khách chọn một ngày và khoảng giờ rảnh; hệ thống trả các suất chiếu đã công bố, chưa bắt đầu, chưa hủy, có giờ bắt đầu thuộc khoảng đã chọn. Có thể xem toàn ngày hoặc lọc thêm phim.

**Đầu vào**: Ngày chiếu, giờ bắt đầu, giờ kết thúc; tùy chọn mã phim. Nếu chọn cả ngày, dùng khoảng từ 00:00 tới 00:00 ngày kế tiếp.

**Đầu ra**: Danh sách suất phù hợp theo giờ bắt đầu tăng dần; nếu cùng giờ thì theo mã suất tăng dần. Hiển thị tên phim, phòng, giờ, giá, tình trạng còn ghế/hết ghế.

**Ràng buộc**: Khoảng [từ, đến): lấy suất đúng giờ bắt đầu, không lấy suất đúng giờ kết thúc. Từ &gt; đến báo lỗi; từ = đến hoặc không có kết quả trả danh sách rỗng. Không trả suất chưa công bố, đã hủy hoặc đã bắt đầu.

**Cách xử lý**: Chọn ngày và khung giờ → kiểm tra thời gian → lấy suất phù hợp → trả kết quả theo thứ tự → khách chọn một suất (MC1).

**Lý do lựa chọn**: Khách có thể chưa biết xem phim nào nhưng biết thời gian rảnh; tìm lịch theo ngày, khung giờ giúp nhanh chóng chọn phim và suất phù hợp.

**Tính chất truy cập**: Truy xuất nhiều bản ghi theo khoảng và thứ tự; khác với MC1 chỉ trả đúng một suất theo mã.

##### Ví dụ minh họa

Tại thời điểm giả lập 08:00 ngày 05/12/2026, khách chọn khung 18:00–22:00. Kết quả từ lịch mẫu ở mục 7:

| Giờ | Mã suất | Phim | Phòng |
| --- | --- | --- | --- |
| 18:00 | SC001 | Doraemon | R02 |
| 18:00 | SC006 | Avatar | R03 |
| 18:00 | SC019 | Quán cà phê cuối phố | R04 |
| 19:00 | SC005 | Conan | R01 |
| 19:00 | SC023 | Đường chân trời | R05 |
| 20:00 | SC027 | Bước qua bão | R06 |
| 20:30 | SC003 | Avatar | R02 |

SC007 lúc 22:00 không xuất hiện vì đúng biên cuối. Các suất cùng giờ được sắp theo mã. Suất hết ghế vẫn có thể hiển thị “Hết vé” nhưng không được tiếp tục mua.

| Tình huống kiểm tra | Kết quả mong đợi |
| --- | --- |
| Chọn 18:00–18:00 | Danh sách rỗng. |
| Chọn 22:00–18:00 | Báo khoảng giờ không hợp lệ. |
| Lịch được thêm/sửa/hủy hợp lệ | Kết quả phản ánh lịch hiện hành. |

**Phân biệt:** Danh sách phim đang chiếu/sắp chiếu và tìm tên phim là chức năng hỗ trợ M02; không dùng chúng thay cho MC1 vì chúng có thể trả nhiều bản ghi.

##### Ràng buộc chi tiết và điều kiện nghiệm thu MC2

- **MC2-RB01** – Nhập ngày hợp lệ, hai mốc giờ hợp lệ và mã phim tùy chọn. Nếu lọc theo mã phim không tồn tại, báo lỗi; không tự chuyển thành truy vấn tất cả phim. Ngày không có lịch hợp lệ trả danh sách rỗng.

- **MC2-RB02** – Dùng khoảng nửa mở [từ, đến) trên giờ bắt đầu: lấy đúng biên đầu, loại đúng biên cuối. Từ = đến trả rỗng; từ &gt; đến báo lỗi. Cả ngày là từ 00:00 đến 00:00 ngày kế tiếp; nếu cho nhập 24:00 thì chỉ dùng làm biên cuối của ngày, không là giờ bắt đầu.

- **MC2-RB03** – Chỉ lấy suất của ngày đã chọn, đã công bố, chưa hủy và bắt đầu sau đồng hồ mô phỏng. Suất đóng bán hoặc hết vé vẫn có thể hiển thị với trạng thái đúng, nhưng không cho đặt. Không lấy suất đã bắt đầu dù phim chưa kết thúc.

- **MC2-RB04** – Mỗi mã suất xuất hiện tối đa một lần. Sắp theo thời điểm bắt đầu tăng dần, nếu bằng nhau theo mã suất tăng dần (so sánh chuỗi mã chuẩn). Không sắp theo tên phim hoặc phòng thay cho thứ tự yêu cầu.

- **MC2-RB05** – Kết quả phải cập nhật sau thêm/sửa/hủy suất và nhất quán với MC1. Truy vấn không tạo đơn, không thay đổi ghế. So sánh cả số lượng, nội dung và thứ tự với kết quả duyệt-lọc-sắp xếp đối chứng.

### 4. BA YÊU CẦU DO NHÓM TỰ LỰA CHỌN (R1–R3)

Ba yêu cầu dưới đây xuất phát từ nhu cầu của khách hàng và quản trị viên trong hệ thống. Mỗi yêu cầu có nghiệp vụ riêng, không nêu trước tên cấu trúc dữ liệu.

#### 4.1. R1 – Xem lịch sử mua vé của khách hàng

**Phát biểu**: Khách đăng nhập và mở mục Lịch sử mua vé để xem toàn bộ các đơn đã mua thành công của mình. Mỗi lần mua thêm vé, đơn mới được bổ sung vào lịch sử, các đơn cũ vẫn được giữ nguyên. Khách có thể chọn bất kỳ đơn nào để xem lại vé điện tử.

**Đầu vào**: Mã khách hàng đang đăng nhập; mã đơn được chọn khi muốn xem chi tiết vé.

**Đầu ra**: Toàn bộ đơn mua thành công của khách, từ mới nhất đến cũ nhất (cùng thời điểm thì theo mã đơn). Mỗi đơn có tên phim, ngày giờ chiếu, ghế, tổng tiền, ngày mua và mã vé. Nếu chưa mua vé, thông báo chưa có giao dịch.

**Các thao tác**: (1) Mua thành công: thêm đơn mới, giữ nguyên các đơn cũ. (2) Mở lịch sử: hiển thị toàn bộ đơn của khách. (3) Chọn một đơn bất kỳ: xem chi tiết và vé điện tử.

**Ràng buộc**: Một khách có thể mua nhiều đơn; mỗi đơn có mã riêng và chỉ được ghi nhận một lần, không có nghĩa là chỉ hiển thị một đơn. Chỉ xem đơn của tài khoản hiện tại; không ghi nhận thanh toán thất bại. Vé đã mua không được hủy, đổi hoặc hoàn tiền.

**Lý do lựa chọn**: Khách cần xem lại vé mới mua để vào rạp hoặc kiểm tra các giao dịch trước đó mà không cần nhớ mã vé. Khi số đơn tăng, hệ thống cần truy xuất nhanh toàn bộ đơn của đúng khách hàng.

**Khác MC1/MC2**: R1 lấy nhiều đơn thuộc một khách hàng (quan hệ một – nhiều). MC1 lấy một suất theo mã; MC2 lấy suất theo khoảng giờ. R1 hiển thị đơn mới nhất trước.

##### Ví dụ minh họa

KH001 đã mua DH000125 (Doraemon) và DH000126 (Conan). Sau đó, KH001 mua thêm DH000128 (Avatar). Khi mở lịch sử, khách thấy cả ba đơn theo thứ tự DH000128 → DH000126 → DH000125. Khách có thể chọn đơn Avatar mới mua hoặc bất kỳ đơn cũ nào để xem vé. Đơn DH000127 của KH002 không hiển thị cho KH001. Đây là ví dụ độc lập minh họa R1; bộ dữ liệu liên kết dùng để chạy demo được trình bày ở mục 7.5–7.7.

| Mã đơn | Khách | Thời điểm mua | Phim | Ghế |
| --- | --- | --- | --- | --- |
| DH000128 | KH001 | 04/12, 14:00 | Avatar | E3, E4 |
| DH000126 | KH001 | 04/12, 10:00 | Conan | D5, D6 |
| DH000125 | KH001 | 03/12, 09:00 | Doraemon | A1 |
| DH000127 | KH002 | 04/12, 11:00 | Avatar | C2 |

| Tình huống kiểm tra | Kết quả mong đợi |
| --- | --- |
| Tài khoản mới chưa mua vé | Hiển thị chưa có giao dịch. |
| KH001 mua thêm đơn DH000128 | Thêm đơn mới vào lịch sử, giữ nguyên hai đơn cũ. |
| KH001 mở lịch sử sau khi mua | Hiển thị cả ba đơn: DH000128, DH000126, DH000125; mới nhất ở trên. |
| Khách chọn đơn mới hoặc đơn cũ | Hiển thị chi tiết và vé điện tử của đúng đơn được chọn. |
| Tải lại trang lịch sử | Giữ đầy đủ các đơn đã mua, không mất hoặc hiển thị trùng đơn. |
| Yêu cầu xem đơn của khách khác | Từ chối; không hiển thị dữ liệu riêng tư. |

##### Ràng buộc chi tiết và điều kiện nghiệm thu R1

- **R1-RB01** – Chỉ truy xuất khi có phiên đăng nhập hợp lệ; lấy mã khách từ phiên, không tin mã khách do người dùng nhập để xem đơn. Khi đăng xuất hoặc đổi tài khoản phải xóa lựa chọn đơn trước đó.

- **R1-RB02** – Trả toàn bộ đơn thành công của đúng khách, mỗi mã đơn một lần; sắp thời điểm mua giảm dần, cùng thời điểm thì mã đơn tăng dần (quy ước bổ sung của nhóm). Không bỏ đơn cũ khi thêm đơn mới.

- **R1-RB03** – Chi tiết đơn phải khớp mã đơn, mã suất, danh sách vé, ghế, giá từng vé và tổng thực trả đã ghi nhận. Không tính lại giá lịch sử theo giá hiện tại hoặc hạng thành viên hiện tại.

- **R1-RB04** – Đơn không tồn tại hoặc thuộc người khác đều bị từ chối; không lộ thông tin khách khác. Nếu chưa có đơn, thông báo rõ và không tạo dữ liệu giả. Xem lại đơn nhiều lần không cộng điểm, không tăng doanh thu.

- **R1-RB05** – Đơn chỉ xuất hiện sau khi R2 hoàn tất. Sau khi lưu và khởi động lại, lịch sử phải giữ đủ đơn và vé, đúng chủ sở hữu, không nhân đôi.

#### 4.2. R2 – Kiểm soát ghế ngồi và đặt mua vé

**Phát biểu**: Sau khi xem thông tin suất (MC1) và chọn “Tiếp tục chọn ghế”, khách xem sơ đồ, chọn một hoặc nhiều ghế còn trống, xem tổng tiền và xác nhận mua. Hệ thống kiểm tra lại toàn bộ ghế trước khi ghi nhận giao dịch.

**Đầu vào**: Mã khách, mã suất, danh sách mã ghế, kết quả thanh toán giả lập.

**Đầu ra**: Sơ đồ/trạng thái ghế, số ghế trống và đã bán, tổng tiền; khi thành công trả một đơn và các vé tương ứng. Khi lỗi, trả thông báo nguyên nhân.

**Các thao tác**: (1) Xem trạng thái ghế; (2) chọn/bỏ chọn ghế và tính tiền; (3) xác nhận mua, tạo đơn/vé và cập nhật dữ liệu.

**Ràng buộc**: Chỉ mua suất còn mở bán. Ghế tồn tại, bán được, chưa bán, không lặp trong cùng đơn. Mua nhiều ghế phải thành công tất cả hoặc không ghi nhận ghế nào. Thanh toán thất bại không đổi dữ liệu. Sau khi mua không được hủy/đổi vé.

**Lý do lựa chọn**: Khách cần chọn đúng chỗ ngồi; bán trùng ghế gây sai lệch vé và ảnh hưởng trực tiếp đến trải nghiệm. Đây là nghiệp vụ trung tâm của hệ thống.

**Khác MC1/MC2**: R2 kiểm tra và cập nhật trạng thái theo vị trí ghế, không chỉ tra cứu hoặc trả một danh sách suất.

##### Ví dụ minh họa sơ đồ ghế SC001

T = trống; B = đã bán; X = không bán được. Ghế đang chọn chỉ là lựa chọn trên giao diện, chưa tính là đã bán.

| Hàng | 1 | 2 | 3 | 4 | 5 | 6 |
| --- | --- | --- | --- | --- | --- | --- |
| A | T | B | T | T | T | X |
| B | T | T | B | B | T | T |
| C | T | T | T | T | B | T |

Sơ đồ có 18 vị trí, 1 ghế không bán được, 4 ghế đã bán và 13 ghế trống. KH001 chọn A3, A4 (ghế thường, 75.000 đ/ghế), tổng 150.000 đ trước ưu đãi. Nếu xác nhận thành công, tạo hai vé; số ghế đã bán thành 6, ghế trống còn 11.

| Tình huống kiểm tra | Kết quả mong đợi |
| --- | --- |
| A3, A4 đều trống; thanh toán thành công | Tạo một đơn, hai vé; cập nhật cả hai ghế. |
| A4 đã bán trước lúc xác nhận | Từ chối cả đơn, A3 giữ nguyên. |
| Chọn A3 hai lần hoặc chọn A6 | Báo lỗi; không tạo đơn. |
| Thanh toán thất bại | Không tạo đơn/vé, không cộng điểm hay doanh thu. |

##### Ràng buộc chi tiết và điều kiện nghiệm thu R2

- **R2-RB01** – Phải có suất đã được xác nhận ở MC1; trước khi thanh toán kiểm tra khách đang đăng nhập và suất vẫn đủ điều kiện mua. Không dùng giá, mã khách hoặc trạng thái ghế do người dùng tự khai báo thay cho dữ liệu hệ thống.

- **R2-RB02** – Danh sách chọn có ít nhất một ghế, không vượt số ghế trống. Mã ghế đúng hàng/cột của phòng, không trùng, không bị khóa và chưa bán trong chính suất đó. Ghế cùng mã ở suất khác không ảnh hưởng. Nếu một ghế sai, từ chối cả đơn.

- **R2-RB03** – Trạng thái đang chọn chỉ tồn tại tạm thời trong phiên đặt; chọn/bỏ chọn không làm ghế thành đã bán. Khi hủy thao tác hoặc quay lại, xóa lựa chọn tạm; không phát sinh đơn, vé hay điểm.

- **R2-RB04** – Chốt mức giảm theo hạng trước giao dịch cho tất cả vé. Giá từng vé = ((giá cơ bản + phụ thu) × (100 − phần trăm giảm)) chia nguyên 100; điểm từng vé = giá thực trả chia nguyên 10.000. Cộng tiền và điểm theo từng vé; dùng số nguyên VND, tổng tiền dùng kiểu đủ lớn.

- **R2-RB05** – Sau kiểm tra toàn bộ ghế, giá và xác nhận thanh toán giả lập, mới chuẩn bị một mã đơn và đúng số mã vé duy nhất. Kiểm tra lại điều kiện ngay trước ghi nhận. Không ghi nhận mã đơn/vé trùng; không dùng số dòng làm mã nếu có nguy cơ trùng.

- **R2-RB06** – Giao dịch phải toàn vẹn: đơn, vé, ghế, điểm và số liệu tổng hợp cùng phản ánh thành công; nếu thanh toán hoặc bước ghi nhận thất bại, khôi phục trạng thái trước giao dịch. Không để ghế đã bán mà thiếu vé, hoặc có vé nhưng chưa cập nhật ghế. Không cộng điểm hay thống kê hai lần khi xem lại kết quả.

- **R2-RB07** – Vé đã phát hành không được hủy, đổi, hoàn tiền hoặc giải phóng ghế; nếu in lại hóa đơn thì chỉ đọc dữ liệu đã ghi. Khi lưu hoặc thoát bình thường, hệ thống phải ghi lại trạng thái đã xác nhận. Nếu ghi thất bại, phải báo lỗi và cho phép thử lại.

- **R2-RB08** – Sau ca SC001 mua A3, A4 thành công từ trạng thái gốc: đúng một đơn, hai vé, tổng 150.000 đồng, +14 điểm, 6 ghế đã bán, 11 ghế trống. Với bất kỳ ca thất bại nào, toàn bộ các chỉ số trên phải giữ nguyên trạng thái trước ca.

#### 4.3. R3 – Thống kê Top K phim bán chạy

**Phát biểu**: Hệ thống duy trì tổng số vé bán thành công của từng phim sau mỗi giao dịch và cho quản trị viên xem danh sách K phim có số vé bán cao nhất.

**Đầu vào**: Mã phim tương ứng với suất, số vé trong giao dịch thành công; khi xem báo cáo nhập K (ví dụ 5).

**Đầu ra**: Tổng số vé bán theo phim và danh sách Top K phim theo số vé giảm dần. Nếu bằng nhau, sắp theo mã phim tăng dần.

**Các thao tác**: (1) Ghi nhận số vé mới sau mỗi giao dịch; (2) cập nhật tổng theo phim; (3) truy xuất Top K phim bán chạy.

**Ràng buộc**: Chỉ tính vé mua thành công, mỗi vé đúng một lần. Không tính lần chọn ghế hoặc thanh toán thất bại. K phải là số nguyên dương; nếu K lớn hơn số phim có vé thì trả toàn bộ phim có vé. Chưa có vé thì trả rỗng.

**Lý do lựa chọn**: Quản trị viên cần biết phim nào có nhu cầu cao để bố trí lịch và phòng chiếu phù hợp. Việc cập nhật số liệu sau giao dịch giúp báo cáo phản ánh kết quả bán vé hiện tại.

**Khác MC1/MC2**: R3 tổng hợp số lượng từ nhiều vé theo phim, duy trì số liệu thay đổi và xếp hạng theo tổng vé; MC2 chỉ lọc suất theo khoảng thời gian, không tổng hợp số liệu bán vé.

##### Ví dụ minh họa

| Mã phim | Tên phim | Vé đã bán |
| --- | --- | --- |
| P001 | Doraemon | 120 |
| P002 | Conan | 118 |
| P003 | Avatar | 95 |

Ban đầu Top 2 là Doraemon (120), Conan (118). Sau khi một khách mua thành công 3 vé Conan, tổng của Conan là 121. Top 2 mới là Conan (121), Doraemon (120). Các số liệu trên chỉ dùng minh họa. Đây là kịch bản độc lập để kiểm tra thay đổi thứ hạng, không phải số liệu khởi tạo demo tại mục 7.

| Tình huống kiểm tra | Kết quả mong đợi |
| --- | --- |
| Giao dịch mua 3 vé thành công | Tăng đúng 3 vé của phim tương ứng. |
| Hai phim bằng số vé | Phim có mã nhỏ hơn đứng trước. |
| Giao dịch thất bại hoặc xem lại đơn | Tổng vé không thay đổi. |
| K = 0 hoặc K vượt số phim có vé | K = 0 báo lỗi; K vượt số phim trả toàn bộ phim có vé. |

Báo cáo Top K là tổng hợp toàn bộ lịch sử bán vé trong phạm vi mô phỏng. Báo cáo doanh thu theo ngày/tuần/tháng là chức năng hỗ trợ M08, không phải một yêu cầu tự chọn thứ tư.

##### Ràng buộc chi tiết và điều kiện nghiệm thu R3

- **R3-RB01** – K là số nguyên dương, không nhận 0, số âm, số thực, ký tự hoặc giá trị vượt phạm vi kiểu dữ liệu. Nếu K lớn hơn số phim có vé, trả toàn bộ phim có vé; nếu không có vé, trả rỗng.

- **R3-RB02** – Chỉ tính các vé phát hành từ đơn thành công; mỗi mã vé đúng một lần, ánh xạ mã phim qua suất của vé. Không tính ghế đang chọn, giao dịch thất bại, vé in lại hay dữ liệu minh họa độc lập mục 4.3.

- **R3-RB03** – Xếp số vé giảm dần, nếu bằng nhau thì mã phim tăng dần. Chỉ lấy phim có ít nhất một vé; trả đúng min(K, số phim có vé). Không xếp hạng bằng doanh thu thay cho số vé.

- **R3-RB04** – Sau giao dịch thành công n vé, đúng phim tương ứng tăng n; tổng vé toàn hệ thống tăng n và doanh thu tăng đúng tổng thực trả. Sau giao dịch thất bại, mọi số liệu giữ nguyên. Nếu có chỉ mục thống kê, phải đối soát được với duyệt toàn bộ vé.

- **R3-RB05** – Doanh thu theo kỳ dùng thời điểm mua, không phải ngày chiếu; khoảng kỳ [đầu, cuối), tuần từ thứ Hai đến trước thứ Hai kế tiếp (quy ước bổ sung). Tỷ lệ lấp đầy dùng tổng ghế đã bán / tổng ghế bán được của các suất được chọn, không lấy trung bình phần trăm từng phòng; mẫu số 0 trả N/A.

### 5. XUNG ĐỘT GIỮA CÁC YÊU CẦU

#### 5.1. R2 và R3 – Ghi nhận giao dịch và cập nhật thứ hạng

R2 cần xác nhận nhanh một đơn dù lịch sử bán vé đã dài. R3 cần trả về đúng thứ hạng ở thời điểm truy vấn, kể cả khi giao dịch vừa hoàn tất làm thay đổi thứ tự. R2 kiểm tra theo suất và ghế, còn R3 tổng hợp theo phim trên nhiều suất. Một phim có thể có nhiều suất và mỗi đơn có thể gồm nhiều vé.

Ví dụ, đơn DH000009 mua hai ghế ở SC001. R2 phải kiểm tra hai ghế riêng biệt. R3 phải cộng hai vé cho P001 dù chỉ phát sinh một đơn. Nếu chỉ lưu từng vé theo suất và ghế, mỗi lần xem báo cáo có thể phải xét lại mọi vé. Nếu duy trì sẵn tổng và thứ hạng theo phim, mỗi lần bán phải cập nhật thêm dữ liệu và giữ đồng bộ khi có lỗi. Thứ hạng theo phim lại không cho biết ghế A3 của SC001 đã bán hay chưa.

**Ưu tiên nghiệp vụ.** Không bán trùng, không ghi nhận một phần đơn và không hiển thị số liệu cũ. Khi có nhiều lượt mua giữa hai báo cáo, nhóm ưu tiên giảm công việc trong lúc xác nhận đơn và chấp nhận báo cáo mất thêm thời gian tính toán. Nếu quản trị viên xem báo cáo liên tục, cần đánh giá lại lựa chọn này.

| Tình huống kiểm chứng | Kết quả bắt buộc |
|---|---|
| Mua hai vé thành công theo R2-01 | P001 tăng từ 4 lên 6 vé, tổng số vé tăng từ 14 lên 16. |
| Từ bộ mẫu, KH001 mua một ghế A3 còn trống ở SC001 nhưng thanh toán thất bại | P001 vẫn có 4 vé. Ghế A3 vẫn trống và không phát sinh đơn. |
| Trên bộ thử riêng, hai phim có cùng số vé và chỉ còn một vị trí trong Top K | Phim có mã nhỏ hơn đứng trước. Nếu phim còn lại bán thêm một vé và vượt lên, báo cáo kế tiếp phải đổi thứ hạng. |

Trong D3, nhóm sẽ so sánh chi phí ghi nhận giao dịch, thời gian trả báo cáo và bộ nhớ khi thay đổi số vé, số phim và tần suất xem báo cáo. Với ít phim, xếp hạng lại có thể ít tốn thời gian. Cần đo riêng công việc tổng hợp vé và công việc xếp hạng để đánh giá mức độ đánh đổi.

#### 5.2. MC1 và MC2 – Tra cứu cùng một lịch theo hai tiêu chí

Cặp MC1 – MC2 cùng xử lý trên một tập suất chiếu nhưng cần truy xuất hiệu quả theo hai tiêu chí khác nhau.

| MC1: tra cứu theo mã suất | MC2: truy xuất theo thời gian |
| --- | --- |
| SC001 – 18:00<br>SC002 – 09:30<br>SC003 – 20:30<br>SC004 – 13:30<br>SC005 – 19:00 | 09:30 – SC002<br>13:30 – SC004<br>18:00 – SC001<br>19:00 – SC005<br>20:30 – SC003 |

Nếu dữ liệu được tổ chức chỉ thuận lợi cho tìm mã suất, các giờ chiếu có thể không theo thứ tự, nên truy xuất một khoảng giờ có thể phải xét nhiều bản ghi. Nếu tổ chức chỉ thuận lợi cho ngày giờ, việc tìm một mã suất không biết giờ có thể phải duyệt rộng. Khi lịch được cập nhật, cả hai thao tác phải phản ánh đúng cùng một dữ liệu.

Xung đột là sự đánh đổi về hiệu quả truy xuất, cập nhật và bộ nhớ, không phải hai chức năng không thể cùng tồn tại. Nhóm sẽ kiểm chứng mức độ xung đột, so sánh phương án kết hợp hoặc chấp nhận đánh đổi bằng Q1–Q4 và bảng bảy tiêu chí ở D3; chưa quyết định cấu trúc ở D2.

#### 5.3. Điều kiện nhất quán

- **XD-01** – MC1 và MC2 phải đọc cùng một nguồn suất chiếu. Khi đổi giờ hợp lệ, suất biến mất khỏi khoảng cũ và xuất hiện đúng một lần trong khoảng mới. Các suất khác cùng giờ vẫn được giữ.
- **XD-02** – Một suất đã hủy vẫn tra cứu được trạng thái qua MC1 nhưng không xuất hiện trong lịch bán vé MC2.
- **XD-03** – Sau mỗi giao dịch, số ghế đã bán, chi tiết đơn của khách và tổng vé theo phim phải đối chiếu được trên cùng tập vé thành công.

### 6. QUY TẮC NGHIỆP VỤ

- Phim và lịch chiếu: Phim đang chiếu/sắp chiếu/ngừng chiếu; phim sắp chiếu chỉ mở bán khi đã công bố suất. Chỉ sửa hoặc hủy suất tương lai chưa bán vé; không sửa lịch/phòng ảnh hưởng đến vé đã mua.

- Trùng phòng: Hai suất trong cùng phòng không giao nhau, tính cả 15 phút dọn phòng giả lập.

- Ghế và vé: Ghế trống/đã bán/không bán được. Ghế đang chọn chưa phải đã bán. Sau khi mua, không hủy/đổi/hoàn tiền; khách không đến xem vẫn không giải phóng ghế. Vé đã mua có thể được đánh dấu đã sử dụng nếu triển khai kiểm tra vé.

- Thành viên: Đăng ký miễn phí; mỗi 10.000 VND thực trả được 1 điểm, làm tròn xuống theo từng vé. Hạng STANDARD 0–99, SILVER 100–499, GOLD 500–999, VIP từ 1.000 điểm; giảm 0%, 5%, 10%, 15% tương ứng. Đây là chính sách giả lập.

- Tính tiền: Giá cơ bản cộng phụ thu ghế, giảm theo hạng trước khi mua, làm tròn xuống VND. Cộng điểm khi mua thành công; không đảo điểm do không có hủy vé.

- Thống kê: Doanh thu bằng tổng tiền thực trả của vé đã bán trong kỳ theo thời điểm mua; tỷ lệ lấp đầy = số ghế đã bán / số ghế bán được. Nếu không có ghế bán được, trả N/A.

#### 6.1. Bảng giá, quy định vận hành và lỗi nghiệp vụ

| Nội dung | Quy định giả lập |
| --- | --- |
| Giờ hoạt động | 09:00–00:30 hôm sau; suất cuối phải kết thúc và dọn phòng chậm nhất 00:30 ngày kế tiếp. |
| Giá vé cơ bản | 65.000–90.000 VND theo từng suất; lấy đúng giá ghi trong dữ liệu lịch. |
| Ghế VIP | Phụ thu 20.000 VND; ghế thường không phụ thu. |
| Ưu đãi thành viên | STANDARD 0%; SILVER 5%; GOLD 10%; VIP 15%. Dùng hạng trước giao dịch cho toàn bộ vé trong đơn. |
| Làm tròn | Giá từng vé = làm tròn xuống (giá cơ bản + phụ thu) × (1 − tỷ lệ giảm). Điểm = phần nguyên của giá thực trả từng vé / 10.000. |
| Lỗi đặt mua | Mã không tồn tại, suất đóng bán/đã bắt đầu, ghế trùng/không hợp lệ/đã bán, thanh toán thất bại: không ghi nhận đơn hoặc vé. |
| Quyền quản trị | Không được thay đổi lịch/phòng/giá của suất đã bán vé; không xóa vật lý bản ghi đã được tham chiếu. |

#### 6.2. Ràng buộc quản trị, tài khoản và bảo toàn lịch sử

- **QT-01** – Chỉ quản trị viên được thêm/sửa/hủy phim, phòng và suất hoặc xem báo cáo toàn rạp. Không xóa vật lý bản ghi đã được tham chiếu. Đổi cấu hình phòng hoặc thời lượng phim không được làm sai lịch hay vé đã phát hành; nếu ảnh hưởng suất hiện có thì từ chối thay đổi.

- **QT-02** – Suất mới phải tham chiếu phim/phòng tồn tại, có giờ bắt đầu hợp lệ, kết thúc = bắt đầu + thời lượng; bắt đầu từ 09:00, kết thúc cộng 15 phút dọn phòng không muộn hơn 00:30 hôm sau. Phim ngừng chiếu không được tạo suất mở bán mới.

- **QT-03** – Hai suất chưa hủy cùng phòng không được giao nhau khi tính khoảng chiếm phòng [bắt đầu, kết thúc + 15 phút), kể cả qua nửa đêm. Suất sau bắt đầu đúng khi dọn phòng kết thúc là hợp lệ nếu không vi phạm điều kiện khác.

- **QT-04** – Chỉ sửa/hủy suất tương lai chưa bán vé; suất đã có vé không được đổi giờ, phòng, phim, giá, hoặc hủy. Có thể đóng bán mà vẫn bảo toàn các vé đã phát hành. Mã suất không được tái sử dụng sau khi hủy.

- **QT-05** – Đăng ký miễn phí bằng dữ liệu giả lập; email duy nhất sau khi bỏ khoảng trắng và chuẩn hóa chữ thường (quy ước bổ sung), không được đổi sang email đã có. Chỉ người đang đăng nhập sửa thông tin của mình; không cho tự chỉnh điểm, hạng hoặc quyền quản trị.

- **QT-06** – Hạng được xác định từ điểm nguyên không âm: 0–99, 100–499, 500–999 và từ 1.000; mức giảm lần lượt 0%, 5%, 10%, 15%. Sau khi lên hạng, mức mới chỉ áp dụng cho giao dịch kế tiếp. Phân loại tuổi là thông tin hiển thị trong dữ liệu D2; phiên bản Console không xác minh giấy tờ hay thu thập dữ liệu cá nhân thật.

#### 6.3. Lưu và khôi phục dữ liệu

Khi khởi động, hệ thống nạp dữ liệu CSV vào bộ nhớ. Khi người dùng lưu hoặc thoát bình thường, hệ thống ghi lại dữ liệu hiện hành. Tầng lưu trữ chỉ đọc và ghi. Cả năm thao tác nghiệp vụ do DSA Core thực hiện trong bộ nhớ. Không nạp chồng bộ mẫu vào dữ liệu đã lưu.

Các số lượng tại mục 7 chỉ dùng để đối chiếu trạng thái ban đầu. Hệ thống phải chấp nhận bản ghi mới hợp lệ. Khi nạp thất bại, cần chỉ rõ lỗi và giữ nguyên trạng thái hợp lệ trước đó.

### 7. DỮ LIỆU MẪU VÀ KẾT QUẢ MONG ĐỢI

Bộ dữ liệu mẫu mở rộng phục vụ trình diễn Console, kiểm tra kết quả MC1, MC2, R1–R3 trong C++. Tất cả lịch chiếu, giá, nội dung, độ tuổi và tài khoản dưới đây là giả lập; không phải thông tin phát hành hay phân loại chính thức. Mốc thời gian kiểm thử mặc định là 08:00 ngày 05/12/2026 (UTC+7).

#### 7.1. Danh mục phim

Danh mục có 20 phim đang chiếu (18 phim được xếp lịch vào mỗi ngày) và 2 phim sắp chiếu. P001–P003 giữ nguyên tên và thời lượng từ D2 ban đầu; P004–P022 là tên phim hư cấu phục vụ mô phỏng. Các phim đang chiếu giả định khởi chiếu 01/12/2026; hai phim sắp chiếu dự kiến 15/12 và 18/12/2026.

| Mã | Tên phim | Thể loại | Phút | Tuổi | Trạng thái |
| --- | --- | --- | --- | --- | --- |
| P001 | Doraemon | Hoạt hình / gia đình | 105 | P | Đang chiếu |
| P002 | Conan | Hoạt hình / trinh thám | 120 | T13 | Đang chiếu |
| P003 | Avatar | Khoa học viễn tưởng | 180 | T13 | Đang chiếu |
| P004 | Đường chân trời | Phiêu lưu / hành động | 115 | T13 | Đang chiếu |
| P005 | Mùa hè năm ấy | Tình cảm / học đường | 100 | T13 | Đang chiếu |
| P006 | Mật mã thành phố | Trinh thám / ly kỳ | 110 | T16 | Đang chiếu |
| P007 | Vương quốc mây | Hoạt hình / kỳ ảo | 95 | P | Đang chiếu |
| P008 | Nhà có ba người | Hài / gia đình | 100 | P | Đang chiếu |
| P009 | Bước qua bão | Tâm lý / chính kịch | 110 | T13 | Đang chiếu |
| P010 | Ga cuối đêm | Bí ẩn / kinh dị | 100 | T16 | Đang chiếu |
| P011 | Nhịp điệu mùa xuân | Âm nhạc / tình cảm | 105 | P | Đang chiếu |
| P012 | Hành tinh xanh | Tài liệu / thiên nhiên | 100 | P | Đang chiếu |
| P013 | Đội bóng ngày mai | Thể thao / gia đình | 110 | P | Đang chiếu |
| P014 | Huyền thoại phương Nam | Lịch sử / phiêu lưu | 115 | T13 | Đang chiếu |
| P015 | Quán cà phê cuối phố | Hài / tình cảm | 100 | T13 | Đang chiếu |
| P016 | Khu vườn ánh sáng | Kỳ ảo / gia đình | 100 | P | Đang chiếu |
| P017 | Chuyến tàu ký ức | Tâm lý / bí ẩn | 110 | T13 | Đang chiếu |
| P018 | Robot và bạn nhỏ | Hoạt hình / khoa học | 95 | P | Đang chiếu |
| P019 | Sóng nơi xa | Tài liệu / du lịch | 105 | P | Đang chiếu |
| P020 | Bức thư tháng mười | Tình cảm / chính kịch | 100 | T13 | Đang chiếu |
| P021 | Ánh sao mùa đông | Hoạt hình / gia đình | 105 | P | Sắp chiếu |
| P022 | Thành phố tương lai | Khoa học viễn tưởng | 120 | T13 | Sắp chiếu |

#### 7.2. Nội dung ngắn hiển thị trên thẻ phim

| Mã | Nội dung giới thiệu giả lập |
| --- | --- |
| P001 | Hành trình khám phá và tình bạn. |
| P002 | Một vụ án bí ẩn cần được giải mã. |
| P003 | Khám phá thế giới ngoài Trái Đất. |
| P004 | Một hành trình vượt qua vùng đất xa lạ. |
| P005 | Những kỷ niệm tuổi trẻ và tình bạn. |
| P006 | Một nhóm bạn lần theo các manh mối. |
| P007 | Cuộc phiêu lưu trên những đảo mây. |
| P008 | Những tình huống vui trong một gia đình. |
| P009 | Một người trẻ tìm lại niềm tin. |
| P010 | Bí mật của một ga tàu vắng. |
| P011 | Hành trình theo đuổi đam mê âm nhạc. |
| P012 | Khám phá hệ sinh thái và bảo tồn. |
| P013 | Một đội trẻ cùng nhau vượt thử thách. |
| P014 | Chuyến đi tìm dấu tích văn hóa. |
| P015 | Những cuộc gặp gỡ thay đổi cuộc sống. |
| P016 | Một khu vườn lưu giữ điều kỳ diệu. |
| P017 | Những ký ức được nối lại qua chuyến tàu. |
| P018 | Tình bạn giữa robot và một em nhỏ. |
| P019 | Hành trình tìm hiểu đời sống ven biển. |
| P020 | Một lá thư mở ra câu chuyện cũ. |
| P021 | Cuộc hành trình tìm ánh sao. |
| P022 | Một đô thị với những công nghệ mới. |

#### 7.3. Phòng chiếu và sơ đồ ghế

| Mã phòng | Hàng × cột | Vị trí | Ghế VIP | Không bán | Bán được |
| --- | --- | --- | --- | --- | --- |
| R01 | 6 × 8 | 48 | F1–F8 | A8 | 47 |
| R02 | 3 × 6 | 18 | C1–C6 | A6 | 17 |
| R03 | 6 × 10 | 60 | F1–F10 | A10 | 59 |
| R04 | 5 × 8 | 40 | E1–E8 | A8 | 39 |
| R05 | 5 × 10 | 50 | E1–E10 | A10 | 49 |
| R06 | 4 × 8 | 32 | D1–D8 | A8 | 31 |

Hàng ghế đánh chữ A, B, C…; cột bắt đầu từ 1. Ghế hàng cuối là VIP, phụ thu 20.000 VND; ghế không bán được được quy định theo từng phòng. R02 giữ 18 vị trí và A6 không bán được như sơ đồ gốc. Trạng thái đã bán được suy ra từ vé thành công của chính suất đó; các ghế còn lại là trống.

#### 7.4. Lịch chiếu mẫu trong 7 ngày (05–11/12/2026)

Mỗi ngày có 27 suất và đúng 18 mã phim khác nhau, tổng cộng 189 mã suất duy nhất. Một phim có thể chiếu nhiều suất. Các suất SC001–SC007 được giữ đúng dữ liệu gốc. Mỗi bảng ngày được sắp theo giờ bắt đầu, sau đó theo mã suất; thời gian kết thúc tính theo thời lượng. 00:00 ở cột kết thúc là đầu ngày kế tiếp. Tất cả suất ở trạng thái đã công bố, mở bán tại mốc kiểm thử, ngoại trừ các biến thể kiểm thử riêng. Đơn giá VND chưa gồm phụ thu và ưu đãi.

| Ngày | Số phim | Số suất | Mã suất | Phim luân phiên |
| --- | --- | --- | --- | --- |
| 05/12/2026 | 18 | 27 | SC001–SC027 | P017, P018 |
| 06/12/2026 | 18 | 27 | SC028–SC054 | P019, P020 |
| 07/12/2026 | 18 | 27 | SC055–SC081 | P018, P019 |
| 08/12/2026 | 18 | 27 | SC082–SC108 | P019, P020 |
| 09/12/2026 | 18 | 27 | SC109–SC135 | P017, P018 |
| 10/12/2026 | 18 | 27 | SC136–SC162 | P019, P020 |
| 11/12/2026 | 18 | 27 | SC163–SC189 | P017, P018 |

##### 7.4.1. Lịch ngày 05/12/2026 – 18 phim, 27 suất

| Mã suất | Mã phim | Tên phim | Phòng | Bắt đầu | Kết thúc | Giá (đ) |
| --- | --- | --- | --- | --- | --- | --- |
| SC002 | P002 | Conan | R01 | 09:30 | 11:30 | 75.000 |
| SC011 | P007 | Vương quốc mây | R02 | 09:30 | 11:05 | 65.000 |
| SC013 | P009 | Bước qua bão | R03 | 09:30 | 11:20 | 65.000 |
| SC016 | P012 | Hành tinh xanh | R04 | 10:00 | 11:40 | 65.000 |
| SC020 | P016 | Khu vườn ánh sáng | R05 | 10:00 | 11:40 | 65.000 |
| SC024 | P005 | Mùa hè năm ấy | R06 | 10:00 | 11:40 | 65.000 |
| SC008 | P004 | Đường chân trời | R01 | 12:00 | 13:55 | 75.000 |
| SC014 | P010 | Ga cuối đêm | R03 | 12:00 | 13:40 | 75.000 |
| SC017 | P013 | Đội bóng ngày mai | R04 | 12:30 | 14:20 | 75.000 |
| SC021 | P017 | Chuyến tàu ký ức | R05 | 13:00 | 14:50 | 75.000 |
| SC025 | P007 | Vương quốc mây | R06 | 13:00 | 14:35 | 75.000 |
| SC004 | P001 | Doraemon | R02 | 13:30 | 15:15 | 75.000 |
| SC009 | P005 | Mùa hè năm ấy | R01 | 14:30 | 16:10 | 75.000 |
| SC015 | P011 | Nhịp điệu mùa xuân | R03 | 14:30 | 16:15 | 75.000 |
| SC018 | P014 | Huyền thoại phương Nam | R04 | 15:00 | 16:55 | 80.000 |
| SC012 | P008 | Nhà có ba người | R02 | 15:45 | 17:25 | 75.000 |
| SC022 | P018 | Robot và bạn nhỏ | R05 | 16:00 | 17:35 | 80.000 |
| SC026 | P008 | Nhà có ba người | R06 | 16:00 | 17:40 | 80.000 |
| SC010 | P006 | Mật mã thành phố | R01 | 16:30 | 18:20 | 80.000 |
| SC001 | P001 | Doraemon | R02 | 18:00 | 19:45 | 75.000 |
| SC006 | P003 | Avatar | R03 | 18:00 | 21:00 | 90.000 |
| SC019 | P015 | Quán cà phê cuối phố | R04 | 18:00 | 19:40 | 85.000 |
| SC005 | P002 | Conan | R01 | 19:00 | 21:00 | 75.000 |
| SC023 | P004 | Đường chân trời | R05 | 19:00 | 20:55 | 85.000 |
| SC027 | P009 | Bước qua bão | R06 | 20:00 | 21:50 | 85.000 |
| SC003 | P003 | Avatar | R02 | 20:30 | 23:30 | 90.000 |
| SC007 | P002 | Conan | R01 | 22:00 | 00:00 | 75.000 |

Ghi chú: các suất trong cùng phòng cách nhau tối thiểu 15 phút sau khi phim kết thúc; mã phim tra tại mục 7.1.

##### 7.4.2. Lịch ngày 06/12/2026 – 18 phim, 27 suất

| Mã suất | Mã phim | Tên phim | Phòng | Bắt đầu | Kết thúc | Giá (đ) |
| --- | --- | --- | --- | --- | --- | --- |
| SC029 | P002 | Conan | R01 | 09:30 | 11:30 | 75.000 |
| SC038 | P007 | Vương quốc mây | R02 | 09:30 | 11:05 | 65.000 |
| SC040 | P009 | Bước qua bão | R03 | 09:30 | 11:20 | 65.000 |
| SC043 | P012 | Hành tinh xanh | R04 | 10:05 | 11:45 | 65.000 |
| SC047 | P016 | Khu vườn ánh sáng | R05 | 10:05 | 11:45 | 65.000 |
| SC051 | P005 | Mùa hè năm ấy | R06 | 10:05 | 11:45 | 65.000 |
| SC035 | P004 | Đường chân trời | R01 | 12:00 | 13:55 | 75.000 |
| SC041 | P010 | Ga cuối đêm | R03 | 12:00 | 13:40 | 75.000 |
| SC044 | P013 | Đội bóng ngày mai | R04 | 12:35 | 14:25 | 75.000 |
| SC048 | P019 | Sóng nơi xa | R05 | 13:05 | 14:50 | 75.000 |
| SC052 | P007 | Vương quốc mây | R06 | 13:05 | 14:40 | 75.000 |
| SC031 | P001 | Doraemon | R02 | 13:30 | 15:15 | 75.000 |
| SC036 | P005 | Mùa hè năm ấy | R01 | 14:30 | 16:10 | 75.000 |
| SC042 | P011 | Nhịp điệu mùa xuân | R03 | 14:30 | 16:15 | 75.000 |
| SC045 | P014 | Huyền thoại phương Nam | R04 | 15:05 | 17:00 | 80.000 |
| SC039 | P008 | Nhà có ba người | R02 | 15:45 | 17:25 | 75.000 |
| SC049 | P020 | Bức thư tháng mười | R05 | 16:05 | 17:45 | 80.000 |
| SC053 | P008 | Nhà có ba người | R06 | 16:05 | 17:45 | 80.000 |
| SC037 | P006 | Mật mã thành phố | R01 | 16:30 | 18:20 | 80.000 |
| SC028 | P001 | Doraemon | R02 | 18:00 | 19:45 | 75.000 |
| SC033 | P003 | Avatar | R03 | 18:00 | 21:00 | 90.000 |
| SC046 | P015 | Quán cà phê cuối phố | R04 | 18:05 | 19:45 | 85.000 |
| SC032 | P002 | Conan | R01 | 19:00 | 21:00 | 75.000 |
| SC050 | P004 | Đường chân trời | R05 | 19:05 | 21:00 | 85.000 |
| SC054 | P009 | Bước qua bão | R06 | 20:05 | 21:55 | 85.000 |
| SC030 | P003 | Avatar | R02 | 20:30 | 23:30 | 90.000 |
| SC034 | P002 | Conan | R01 | 22:00 | 00:00 | 75.000 |

Ghi chú: các suất trong cùng phòng cách nhau tối thiểu 15 phút sau khi phim kết thúc; mã phim tra tại mục 7.1.

##### 7.4.3. Lịch ngày 07/12/2026 – 18 phim, 27 suất

| Mã suất | Mã phim | Tên phim | Phòng | Bắt đầu | Kết thúc | Giá (đ) |
| --- | --- | --- | --- | --- | --- | --- |
| SC056 | P002 | Conan | R01 | 09:30 | 11:30 | 75.000 |
| SC065 | P007 | Vương quốc mây | R02 | 09:30 | 11:05 | 65.000 |
| SC067 | P009 | Bước qua bão | R03 | 09:30 | 11:20 | 65.000 |
| SC070 | P012 | Hành tinh xanh | R04 | 10:10 | 11:50 | 65.000 |
| SC074 | P016 | Khu vườn ánh sáng | R05 | 10:10 | 11:50 | 65.000 |
| SC078 | P005 | Mùa hè năm ấy | R06 | 10:10 | 11:50 | 65.000 |
| SC062 | P004 | Đường chân trời | R01 | 12:00 | 13:55 | 75.000 |
| SC068 | P010 | Ga cuối đêm | R03 | 12:00 | 13:40 | 75.000 |
| SC071 | P013 | Đội bóng ngày mai | R04 | 12:40 | 14:30 | 75.000 |
| SC075 | P019 | Sóng nơi xa | R05 | 13:10 | 14:55 | 75.000 |
| SC079 | P007 | Vương quốc mây | R06 | 13:10 | 14:45 | 75.000 |
| SC058 | P001 | Doraemon | R02 | 13:30 | 15:15 | 75.000 |
| SC063 | P005 | Mùa hè năm ấy | R01 | 14:30 | 16:10 | 75.000 |
| SC069 | P011 | Nhịp điệu mùa xuân | R03 | 14:30 | 16:15 | 75.000 |
| SC072 | P014 | Huyền thoại phương Nam | R04 | 15:10 | 17:05 | 80.000 |
| SC066 | P008 | Nhà có ba người | R02 | 15:45 | 17:25 | 75.000 |
| SC076 | P018 | Robot và bạn nhỏ | R05 | 16:10 | 17:45 | 80.000 |
| SC080 | P008 | Nhà có ba người | R06 | 16:10 | 17:50 | 80.000 |
| SC064 | P006 | Mật mã thành phố | R01 | 16:30 | 18:20 | 80.000 |
| SC055 | P001 | Doraemon | R02 | 18:00 | 19:45 | 75.000 |
| SC060 | P003 | Avatar | R03 | 18:00 | 21:00 | 90.000 |
| SC073 | P015 | Quán cà phê cuối phố | R04 | 18:10 | 19:50 | 85.000 |
| SC059 | P002 | Conan | R01 | 19:00 | 21:00 | 75.000 |
| SC077 | P004 | Đường chân trời | R05 | 19:10 | 21:05 | 85.000 |
| SC081 | P009 | Bước qua bão | R06 | 20:10 | 22:00 | 85.000 |
| SC057 | P003 | Avatar | R02 | 20:30 | 23:30 | 90.000 |
| SC061 | P002 | Conan | R01 | 22:00 | 00:00 | 75.000 |

Ghi chú: các suất trong cùng phòng cách nhau tối thiểu 15 phút sau khi phim kết thúc; mã phim tra tại mục 7.1.

##### 7.4.4. Lịch ngày 08/12/2026 – 18 phim, 27 suất

| Mã suất | Mã phim | Tên phim | Phòng | Bắt đầu | Kết thúc | Giá (đ) |
| --- | --- | --- | --- | --- | --- | --- |
| SC083 | P002 | Conan | R01 | 09:30 | 11:30 | 75.000 |
| SC092 | P007 | Vương quốc mây | R02 | 09:30 | 11:05 | 65.000 |
| SC094 | P009 | Bước qua bão | R03 | 09:30 | 11:20 | 65.000 |
| SC097 | P012 | Hành tinh xanh | R04 | 10:00 | 11:40 | 65.000 |
| SC101 | P016 | Khu vườn ánh sáng | R05 | 10:00 | 11:40 | 65.000 |
| SC105 | P005 | Mùa hè năm ấy | R06 | 10:00 | 11:40 | 65.000 |
| SC089 | P004 | Đường chân trời | R01 | 12:00 | 13:55 | 75.000 |
| SC095 | P010 | Ga cuối đêm | R03 | 12:00 | 13:40 | 75.000 |
| SC098 | P013 | Đội bóng ngày mai | R04 | 12:30 | 14:20 | 75.000 |
| SC102 | P019 | Sóng nơi xa | R05 | 13:00 | 14:45 | 75.000 |
| SC106 | P007 | Vương quốc mây | R06 | 13:00 | 14:35 | 75.000 |
| SC085 | P001 | Doraemon | R02 | 13:30 | 15:15 | 75.000 |
| SC090 | P005 | Mùa hè năm ấy | R01 | 14:30 | 16:10 | 75.000 |
| SC096 | P011 | Nhịp điệu mùa xuân | R03 | 14:30 | 16:15 | 75.000 |
| SC099 | P014 | Huyền thoại phương Nam | R04 | 15:00 | 16:55 | 80.000 |
| SC093 | P008 | Nhà có ba người | R02 | 15:45 | 17:25 | 75.000 |
| SC103 | P020 | Bức thư tháng mười | R05 | 16:00 | 17:40 | 80.000 |
| SC107 | P008 | Nhà có ba người | R06 | 16:00 | 17:40 | 80.000 |
| SC091 | P006 | Mật mã thành phố | R01 | 16:30 | 18:20 | 80.000 |
| SC082 | P001 | Doraemon | R02 | 18:00 | 19:45 | 75.000 |
| SC087 | P003 | Avatar | R03 | 18:00 | 21:00 | 90.000 |
| SC100 | P015 | Quán cà phê cuối phố | R04 | 18:00 | 19:40 | 85.000 |
| SC086 | P002 | Conan | R01 | 19:00 | 21:00 | 75.000 |
| SC104 | P004 | Đường chân trời | R05 | 19:00 | 20:55 | 85.000 |
| SC108 | P009 | Bước qua bão | R06 | 20:00 | 21:50 | 85.000 |
| SC084 | P003 | Avatar | R02 | 20:30 | 23:30 | 90.000 |
| SC088 | P002 | Conan | R01 | 22:00 | 00:00 | 75.000 |

Ghi chú: các suất trong cùng phòng cách nhau tối thiểu 15 phút sau khi phim kết thúc; mã phim tra tại mục 7.1.

##### 7.4.5. Lịch ngày 09/12/2026 – 18 phim, 27 suất

| Mã suất | Mã phim | Tên phim | Phòng | Bắt đầu | Kết thúc | Giá (đ) |
| --- | --- | --- | --- | --- | --- | --- |
| SC110 | P002 | Conan | R01 | 09:30 | 11:30 | 75.000 |
| SC119 | P007 | Vương quốc mây | R02 | 09:30 | 11:05 | 65.000 |
| SC121 | P009 | Bước qua bão | R03 | 09:30 | 11:20 | 65.000 |
| SC124 | P012 | Hành tinh xanh | R04 | 10:05 | 11:45 | 65.000 |
| SC128 | P016 | Khu vườn ánh sáng | R05 | 10:05 | 11:45 | 65.000 |
| SC132 | P005 | Mùa hè năm ấy | R06 | 10:05 | 11:45 | 65.000 |
| SC116 | P004 | Đường chân trời | R01 | 12:00 | 13:55 | 75.000 |
| SC122 | P010 | Ga cuối đêm | R03 | 12:00 | 13:40 | 75.000 |
| SC125 | P013 | Đội bóng ngày mai | R04 | 12:35 | 14:25 | 75.000 |
| SC129 | P017 | Chuyến tàu ký ức | R05 | 13:05 | 14:55 | 75.000 |
| SC133 | P007 | Vương quốc mây | R06 | 13:05 | 14:40 | 75.000 |
| SC112 | P001 | Doraemon | R02 | 13:30 | 15:15 | 75.000 |
| SC117 | P005 | Mùa hè năm ấy | R01 | 14:30 | 16:10 | 75.000 |
| SC123 | P011 | Nhịp điệu mùa xuân | R03 | 14:30 | 16:15 | 75.000 |
| SC126 | P014 | Huyền thoại phương Nam | R04 | 15:05 | 17:00 | 80.000 |
| SC120 | P008 | Nhà có ba người | R02 | 15:45 | 17:25 | 75.000 |
| SC130 | P018 | Robot và bạn nhỏ | R05 | 16:05 | 17:40 | 80.000 |
| SC134 | P008 | Nhà có ba người | R06 | 16:05 | 17:45 | 80.000 |
| SC118 | P006 | Mật mã thành phố | R01 | 16:30 | 18:20 | 80.000 |
| SC109 | P001 | Doraemon | R02 | 18:00 | 19:45 | 75.000 |
| SC114 | P003 | Avatar | R03 | 18:00 | 21:00 | 90.000 |
| SC127 | P015 | Quán cà phê cuối phố | R04 | 18:05 | 19:45 | 85.000 |
| SC113 | P002 | Conan | R01 | 19:00 | 21:00 | 75.000 |
| SC131 | P004 | Đường chân trời | R05 | 19:05 | 21:00 | 85.000 |
| SC135 | P009 | Bước qua bão | R06 | 20:05 | 21:55 | 85.000 |
| SC111 | P003 | Avatar | R02 | 20:30 | 23:30 | 90.000 |
| SC115 | P002 | Conan | R01 | 22:00 | 00:00 | 75.000 |

Ghi chú: các suất trong cùng phòng cách nhau tối thiểu 15 phút sau khi phim kết thúc; mã phim tra tại mục 7.1.

##### 7.4.6. Lịch ngày 10/12/2026 – 18 phim, 27 suất

| Mã suất | Mã phim | Tên phim | Phòng | Bắt đầu | Kết thúc | Giá (đ) |
| --- | --- | --- | --- | --- | --- | --- |
| SC137 | P002 | Conan | R01 | 09:30 | 11:30 | 75.000 |
| SC146 | P007 | Vương quốc mây | R02 | 09:30 | 11:05 | 65.000 |
| SC148 | P009 | Bước qua bão | R03 | 09:30 | 11:20 | 65.000 |
| SC151 | P012 | Hành tinh xanh | R04 | 10:10 | 11:50 | 65.000 |
| SC155 | P016 | Khu vườn ánh sáng | R05 | 10:10 | 11:50 | 65.000 |
| SC159 | P005 | Mùa hè năm ấy | R06 | 10:10 | 11:50 | 65.000 |
| SC143 | P004 | Đường chân trời | R01 | 12:00 | 13:55 | 75.000 |
| SC149 | P010 | Ga cuối đêm | R03 | 12:00 | 13:40 | 75.000 |
| SC152 | P013 | Đội bóng ngày mai | R04 | 12:40 | 14:30 | 75.000 |
| SC156 | P019 | Sóng nơi xa | R05 | 13:10 | 14:55 | 75.000 |
| SC160 | P007 | Vương quốc mây | R06 | 13:10 | 14:45 | 75.000 |
| SC139 | P001 | Doraemon | R02 | 13:30 | 15:15 | 75.000 |
| SC144 | P005 | Mùa hè năm ấy | R01 | 14:30 | 16:10 | 75.000 |
| SC150 | P011 | Nhịp điệu mùa xuân | R03 | 14:30 | 16:15 | 75.000 |
| SC153 | P014 | Huyền thoại phương Nam | R04 | 15:10 | 17:05 | 80.000 |
| SC147 | P008 | Nhà có ba người | R02 | 15:45 | 17:25 | 75.000 |
| SC157 | P020 | Bức thư tháng mười | R05 | 16:10 | 17:50 | 80.000 |
| SC161 | P008 | Nhà có ba người | R06 | 16:10 | 17:50 | 80.000 |
| SC145 | P006 | Mật mã thành phố | R01 | 16:30 | 18:20 | 80.000 |
| SC136 | P001 | Doraemon | R02 | 18:00 | 19:45 | 75.000 |
| SC141 | P003 | Avatar | R03 | 18:00 | 21:00 | 90.000 |
| SC154 | P015 | Quán cà phê cuối phố | R04 | 18:10 | 19:50 | 85.000 |
| SC140 | P002 | Conan | R01 | 19:00 | 21:00 | 75.000 |
| SC158 | P004 | Đường chân trời | R05 | 19:10 | 21:05 | 85.000 |
| SC162 | P009 | Bước qua bão | R06 | 20:10 | 22:00 | 85.000 |
| SC138 | P003 | Avatar | R02 | 20:30 | 23:30 | 90.000 |
| SC142 | P002 | Conan | R01 | 22:00 | 00:00 | 75.000 |

Ghi chú: các suất trong cùng phòng cách nhau tối thiểu 15 phút sau khi phim kết thúc; mã phim tra tại mục 7.1.

##### 7.4.7. Lịch ngày 11/12/2026 – 18 phim, 27 suất

| Mã suất | Mã phim | Tên phim | Phòng | Bắt đầu | Kết thúc | Giá (đ) |
| --- | --- | --- | --- | --- | --- | --- |
| SC164 | P002 | Conan | R01 | 09:30 | 11:30 | 75.000 |
| SC173 | P007 | Vương quốc mây | R02 | 09:30 | 11:05 | 65.000 |
| SC175 | P009 | Bước qua bão | R03 | 09:30 | 11:20 | 65.000 |
| SC178 | P012 | Hành tinh xanh | R04 | 10:00 | 11:40 | 65.000 |
| SC182 | P016 | Khu vườn ánh sáng | R05 | 10:00 | 11:40 | 65.000 |
| SC186 | P005 | Mùa hè năm ấy | R06 | 10:00 | 11:40 | 65.000 |
| SC170 | P004 | Đường chân trời | R01 | 12:00 | 13:55 | 75.000 |
| SC176 | P010 | Ga cuối đêm | R03 | 12:00 | 13:40 | 75.000 |
| SC179 | P013 | Đội bóng ngày mai | R04 | 12:30 | 14:20 | 75.000 |
| SC183 | P017 | Chuyến tàu ký ức | R05 | 13:00 | 14:50 | 75.000 |
| SC187 | P007 | Vương quốc mây | R06 | 13:00 | 14:35 | 75.000 |
| SC166 | P001 | Doraemon | R02 | 13:30 | 15:15 | 75.000 |
| SC171 | P005 | Mùa hè năm ấy | R01 | 14:30 | 16:10 | 75.000 |
| SC177 | P011 | Nhịp điệu mùa xuân | R03 | 14:30 | 16:15 | 75.000 |
| SC180 | P014 | Huyền thoại phương Nam | R04 | 15:00 | 16:55 | 80.000 |
| SC174 | P008 | Nhà có ba người | R02 | 15:45 | 17:25 | 75.000 |
| SC184 | P018 | Robot và bạn nhỏ | R05 | 16:00 | 17:35 | 80.000 |
| SC188 | P008 | Nhà có ba người | R06 | 16:00 | 17:40 | 80.000 |
| SC172 | P006 | Mật mã thành phố | R01 | 16:30 | 18:20 | 80.000 |
| SC163 | P001 | Doraemon | R02 | 18:00 | 19:45 | 75.000 |
| SC168 | P003 | Avatar | R03 | 18:00 | 21:00 | 90.000 |
| SC181 | P015 | Quán cà phê cuối phố | R04 | 18:00 | 19:40 | 85.000 |
| SC167 | P002 | Conan | R01 | 19:00 | 21:00 | 75.000 |
| SC185 | P004 | Đường chân trời | R05 | 19:00 | 20:55 | 85.000 |
| SC189 | P009 | Bước qua bão | R06 | 20:00 | 21:50 | 85.000 |
| SC165 | P003 | Avatar | R02 | 20:30 | 23:30 | 90.000 |
| SC169 | P002 | Conan | R01 | 22:00 | 00:00 | 75.000 |

Ghi chú: các suất trong cùng phòng cách nhau tối thiểu 15 phút sau khi phim kết thúc; mã phim tra tại mục 7.1.

#### 7.5. Khách hàng và số dư điểm mẫu

Các tài khoản KH001–KH006 là bản ghi giả lập, sử dụng email miền example.test; không có dữ liệu cá nhân thật. Điểm đầu kỳ là giá trị khởi tạo độc lập để thử phân hạng, không suy ra từ các vé mẫu. Điểm hiện tại được cộng từ các vé ở mục 7.6. Tên hiển thị lần lượt là Khách mẫu 01–06; số điện thoại để trống trong bộ mẫu. KH006 chưa có đơn.

| Mã khách | Email giả lập | Điểm đầu | Điểm hiện tại | Hạng hiện tại |
| --- | --- | --- | --- | --- |
| KH001 | kh001@example.test | 0 | 25 | STANDARD |
| KH002 | kh002@example.test | 98 | 119 | SILVER |
| KH003 | kh003@example.test | 480 | 512 | GOLD |
| KH004 | kh004@example.test | 995 | 1003 | VIP |
| KH005 | kh005@example.test | 1000 | 1016 | VIP |
| KH006 | kh006@example.test | 0 | 0 | STANDARD |

#### 7.6. Đơn đặt vé và vé điện tử liên kết

Tất cả các đơn sau là giao dịch đã thành công, được mua trước ngày chiếu. Thời điểm mua thuộc năm 2026; số tiền đã giảm theo hạng trước khi mua. Dữ liệu không bao gồm đơn thất bại.

| Mã đơn | Khách | Mã suất | Mua (ngày giờ) | Ghế | Thực trả (đ) | Điểm + |
| --- | --- | --- | --- | --- | --- | --- |
| DH000001 | KH001 | SC002 | 03/12 09:00 | A1 | 75.000 | 7 |
| DH000002 | KH002 | SC001 | 03/12 10:00 | A2 | 75.000 | 7 |
| DH000003 | KH003 | SC001 | 03/12 11:00 | B3, B4 | 142.500 | 14 |
| DH000004 | KH004 | SC001 | 03/12 12:00 | C5 | 85.500 | 8 |
| DH000005 | KH001 | SC006 | 04/12 09:00 | E3, E4 | 180.000 | 18 |
| DH000006 | KH005 | SC008 | 04/12 10:00 | F1, F2 | 161.500 | 16 |
| DH000007 | KH002 | SC009 | 04/12 11:00 | B1, B2 | 142.500 | 14 |
| DH000008 | KH003 | SC013 | 04/12 12:00 | A1, A2, A3 | 185.250 | 18 |

##### Chi tiết vé điện tử (mỗi vé tương ứng một ghế)

| Mã vé | Mã đơn | Mã suất | Ghế | Phụ thu | Thực trả | Điểm |
| --- | --- | --- | --- | --- | --- | --- |
| V000001 | DH000001 | SC002 | A1 | 0 | 75.000 | 7 |
| V000002 | DH000002 | SC001 | A2 | 0 | 75.000 | 7 |
| V000003 | DH000003 | SC001 | B3 | 0 | 71.250 | 7 |
| V000004 | DH000003 | SC001 | B4 | 0 | 71.250 | 7 |
| V000005 | DH000004 | SC001 | C5 | 20.000 | 85.500 | 8 |
| V000006 | DH000005 | SC006 | E3 | 0 | 90.000 | 9 |
| V000007 | DH000005 | SC006 | E4 | 0 | 90.000 | 9 |
| V000008 | DH000006 | SC008 | F1 | 20.000 | 80.750 | 8 |
| V000009 | DH000006 | SC008 | F2 | 20.000 | 80.750 | 8 |
| V000010 | DH000007 | SC009 | B1 | 0 | 71.250 | 7 |
| V000011 | DH000007 | SC009 | B2 | 0 | 71.250 | 7 |
| V000012 | DH000008 | SC013 | A1 | 0 | 61.750 | 6 |
| V000013 | DH000008 | SC013 | A2 | 0 | 61.750 | 6 |
| V000014 | DH000008 | SC013 | A3 | 0 | 61.750 | 6 |

Tổng khởi tạo: 8 đơn, 14 vé, doanh thu 1.047.250 VND. Tất cả vé có trạng thái đã phát hành (chưa đánh dấu sử dụng). Mỗi ghế đã bán được lấy từ đúng một vé, không nhập số ghế đã bán bằng tay.

#### 7.7. Kết quả mong đợi với dữ liệu liên kết

| Mã kiểm thử | Đầu vào / thao tác | Kết quả mong đợi |
| --- | --- | --- |
| MC1-01 | Chọn SC001 | P001, R02, 18:00–19:45 ngày 05/12, 75.000 đ, 13 ghế trống. Chưa tạo đơn. |
| MC1-02 | Chọn SC006 cùng giờ | P003, R03, 18:00–21:00; không nhầm SC001. |
| MC2-01 | 05/12, [18:00, 22:00) | 7 suất: SC001, SC006, SC019, SC005, SC023, SC027, SC003. Loại SC007. |
| MC2-02 | 05/12, cả ngày; lọc P002 | 3 suất: SC002, SC005, SC007 theo giờ. |
| MC2-03 | 06/12, cả ngày | 27 suất, 18 phim; không lẫn mã suất của 05/12. |
| R1-01 | KH001 mở lịch sử | DH000005 → DH000001; KH006 không có đơn. |
| R1-02 | KH001 mở DH000002 | Từ chối vì đơn thuộc KH002. |
| R2-01 | KH001 mua A3, A4 ở SC001, thanh toán thành công | Tạo DH000009 và hai vé V000015–V000016 (quy ước mã tiếp theo); tổng 150.000 đ, +14 điểm; 11 trống, 6 đã bán. |
| R2-02 | Thử mua A2/A3, A3/A3 hoặc A6 ở SC001 | Từ chối toàn bộ; không cập nhật ghế, đơn, điểm, thống kê. |
| R2-03 | Mua ghế hợp lệ nhưng thanh toán thất bại | Không tạo đơn/vé, không cập nhật dữ liệu. |
| R3-01 | Top K=5 trước giao dịch mới | P001: 4; P009: 3; P003: 2; P004: 2; P005: 2. |
| R3-02 | Sau R2-01 | P001 tăng từ 4 lên 6 vé, đứng đầu; tổng 16 vé, 9 đơn; doanh thu 1.197.250 đ. |
| R3-03 | K=0, K=100, hai phim bằng vé | K=0 báo lỗi; K=100 trả toàn bộ phim có vé; bằng vé sắp mã tăng. |
| SYS-01 | Sau R2-01, lưu, thoát và mở lại | Có 9 đơn, 16 vé, KH001 có 39 điểm, SC001 còn 11 ghế trống. Doanh thu 1.197.250 đ. Nạp lại lần nữa không làm tăng các số liệu. |
| SYS-02 | Từ bộ mẫu, thêm SC190 cho P001 ở R02 ngày 12/12/2026, 18:00–19:45, giá 75.000 đ, công bố và mở bán. Lưu rồi mở lại. | Có 190 suất. MC1 tìm được SC190 và MC2 trả về đúng một lần khi tìm ngày 12/12 trong khoảng [18:00, 20:00). |

Top toàn bộ ban đầu: P001: 4 vé; P009: 3 vé; P003: 2 vé; P004: 2 vé; P005: 2 vé; P002: 1 vé. Khi kiểm thử từng ca độc lập, phải nạp lại trạng thái gốc. Nếu kiểm thử liên tiếp, cập nhật kỳ vọng theo giao dịch thành công trước đó.

#### 7.8. Tình huống biên và dữ liệu sai dùng để kiểm thử

| Biến thể (không ghi vào dữ liệu gốc) | Kết quả yêu cầu |
| --- | --- |
| Suất SC001 bị đóng bán; suất hết ghế | MC1 vẫn trả đúng thông tin; không cho tiếp tục mua. MC2 vẫn có thể hiển thị nếu đã công bố và chưa hủy/chưa bắt đầu. |
| SC011 bị hủy hoặc chưa công bố | Suất chưa có vé; không xuất hiện trong MC2, MC1 trả đúng trạng thái và không cho mua. |
| Đổi mốc kiểm thử sang 19:00 ngày 05/12 | Không trả các suất có giờ bắt đầu ≤ mốc kiểm thử; SC001 không được mua. |
| Thêm suất R02 lúc 19:50 ngày 05/12 | Từ chối do SC001 kết thúc 19:45, dọn đến 20:00. |
| Trùng mã SC001 hoặc mã phim không tồn tại | Từ chối thêm dữ liệu; không ghi đè bản ghi hợp lệ. |
| Giá hoặc thời lượng âm; ghế ngoài sơ đồ | Từ chối dữ liệu không hợp lệ. |
| Sửa phòng/giờ của SC001 đã có vé | Từ chối cập nhật để bảo toàn vé đã phát hành. |

#### 7.9. Ràng buộc kiểm thử bộ dữ liệu và ca biên bổ sung

- **KT-01** – Nạp trạng thái gốc đúng 22 phim (20 đang chiếu, 2 sắp chiếu), 6 phòng, 189 suất, 6 khách, 8 đơn, 14 vé; mỗi ngày có 27 suất và 18 mã phim khác nhau. Đây là điều kiện của bộ mẫu ban đầu, không phải giới hạn sau khi quản trị thêm dữ liệu.

- **KT-02** – Mốc gốc 08:00 ngày 05/12/2026: SC001 có 13 ghế trống; MC2 [18:00, 22:00) trả đúng SC001, SC006, SC019, SC005, SC023, SC027, SC003 theo thứ tự. Không có SC007. Mốc 18:00 cùng ngày phải loại SC001, SC006, SC019 khỏi MC2.

- **KT-03** – SC001: mua A3/A4 thành công tăng từ 8 lên 9 đơn, 14 lên 16 vé, điểm KH001 từ 25 lên 39; doanh thu từ 1.047.250 lên 1.197.250 đồng. Top P001 tăng 4 lên 6. Sau đó mua lại A3 phải thất bại, không tăng bất kỳ chỉ số nào.

- **KT-04** – Ca tính tiền độc lập: khách hạng SILVER mua ghế VIP có giá cơ bản 75.000 đồng, phụ thu 20.000 đồng → 90.250 đồng và 9 điểm. Khách 98 điểm mua một vé thường 75.000 đồng → không giảm, cộng 7 điểm, lên SILVER sau giao dịch.

- **KT-05** – Ca kiểm tra trùng lịch độc lập: SC001 kết thúc 19:45, dọn đến 20:00. Thử suất mới R02 bắt đầu 19:50 phải bị từ chối. Bắt đầu 20:00 đạt điều kiện với riêng SC001 nhưng vẫn phải kiểm tra mọi suất khác trong phòng, gồm SC003 lúc 20:30.

- **KT-06** – Ca lỗi nhập: 31/02/2026, 25:00, phút 60, mã rỗng, ghế ngoài sơ đồ, K âm hoặc K = 1,5, menu nhập chữ; báo lỗi, không đổi dữ liệu. Truy vấn ngày hợp lệ không có lịch hoặc khoảng bằng nhau trả rỗng, không coi là lỗi hệ thống.

- **KT-07** – Ca quyền: khách chưa đăng nhập xác nhận mua/xem lịch sử bị từ chối; KH001 mở DH000002 bị từ chối; KH006 có lịch sử rỗng; khách thường không vào chức năng quản trị. Các thao tác đọc không làm thay đổi dữ liệu.

- **KT-08** – Mỗi ca độc lập phải khởi tạo lại bộ gốc; ca nối tiếp phải ghi rõ trạng thái trước và sau. Kiểm thử cả đường thành công và thất bại, ghi đầu vào, kết quả mong đợi, kết quả thực tế, đạt/không đạt. Không tự ghi kết quả đạt khi chưa chạy chương trình.

### 8. MỤC TIÊU KIỂM CHỨNG HIỆU NĂNG

| Yêu cầu | Quy mô 1 | Quy mô 2 | Đối chứng |
| --- | --- | --- | --- |
| MC1 | 10.000 suất | 100.000 suất | Duyệt lần lượt tìm đúng mã suất. |
| MC2 | 10.000 suất | 100.000 suất | Duyệt, lọc theo điều kiện và sắp xếp kết quả. |

Nhóm đề xuất xác nhận hai quy mô trên với giảng viên tại mốc ngày học thứ 13. Khi đo, nhóm dùng cùng tập dữ liệu, cùng đầu vào và cùng kết quả; thử mã tồn tại/không tồn tại, khoảng hẹp/rộng, nhiều suất cùng giờ, dữ liệu sau cập nhật. So sánh thời gian xử lý truy vấn, không tính đọc file hoặc hiển thị giao diện.

#### 8.1. Kế hoạch sinh dữ liệu lớn và kiểm chứng

Tập 189 suất ở mục 7 chỉ phục vụ demo và kiểm tra tính đúng. Để tạo 10.000 hoặc 100.000 suất, lặp mẫu 27 suất/ngày qua các ngày liên tiếp, tăng mã suất duy nhất (SC + 6 chữ số trong tập benchmark), giữ quan hệ phim–phòng và khoảng nghỉ; cắt ở đúng N bản ghi. Tương ứng cần 371 hoặc 3.704 ngày nếu giữ nhịp 27 suất/ngày. Không hiểu đây là số suất trong một ngày. Đặt mốc thời gian giả lập trước ngày truy vấn để kiểm soát điều kiện chưa bắt đầu.

| Nhóm phép thử | Dữ liệu / phép đo |
| --- | --- |
| MC1 | Mã đầu, giữa, cuối, không tồn tại; dùng cùng truy vấn và so sánh bản ghi trả về. |
| MC2 | Khoảng rỗng, 1 giờ, 4 giờ, cả ngày; có/không lọc phim; kiểm tra biên [từ, đến) và thứ tự mã khi cùng giờ. |
| Cập nhật | Thêm, sửa, hủy một suất tương lai chưa có vé; chạy lại MC1 và MC2 để kiểm tra đồng nhất. |
| Đo lường | Tách thời gian chuẩn bị/nạp dữ liệu khỏi thời gian truy vấn; lặp cùng tập truy vấn, ghi số lần lặp, thời gian trung vị và môi trường chạy. |
| Đối chứng | MC1 duyệt lần lượt; MC2 duyệt, lọc rồi sắp xếp. Đối chiếu kết quả trước khi so sánh tốc độ. |

Các phương án cấu trúc dữ liệu cụ thể, Q1–Q4 và bảng bảy tiêu chí sẽ được quyết định ở D3 theo yêu cầu giảng viên; D2 không khẳng định trước phương án tối ưu. Các kết quả chạy bản tích hợp cần được ghi riêng.

#### 8.2. Ràng buộc đo hiệu năng và đối chứng

- **HP-01** – Sinh đúng 10.000 và 100.000 suất bằng quy tắc mục 8.1; mã duy nhất, tham chiếu hợp lệ, thời lượng và khoảng dọn phòng đúng; không nhân bản mã suất hoặc dồn toàn bộ vào một ngày. Tách bộ benchmark khỏi bộ demo 189 suất.

- **HP-02** – Mỗi phương án dùng cùng bộ dữ liệu, cùng mốc thời gian và danh sách truy vấn đã lưu; kiểm tra kết quả đúng trước khi đo. MC1 so bản ghi/không tìm thấy; MC2 so đầy đủ danh sách và thứ tự, không chỉ số lượng.

- **HP-03** – Đo riêng thời gian tạo/nạp và xây dựng chỉ mục, thời gian truy vấn, thời gian cập nhật nếu so sánh. Không tính nhập bàn phím, in Console hoặc đọc file vào thời gian truy vấn. Cùng máy, trình biên dịch và cấu hình tối ưu.

- **HP-04** – Đề xuất lặp tối thiểu 5 lượt cho mỗi tập truy vấn, ghi số lần truy vấn và đơn vị thời gian, báo trung vị; nếu thời gian quá nhỏ thì đo theo lô nhiều truy vấn. Ghi cấu hình máy, phiên bản trình biên dịch, số bản ghi và điều kiện thử.

- **HP-05** – Phân tích độ phức tạp theo kích thước dữ liệu và số kết quả, nêu trường hợp trung bình/xấu nhất nếu phù hợp. Không suy diễn độ phức tạp từ một phép đo đơn lẻ. Không đặt số liệu benchmark giả; D2 chỉ xác định mục tiêu và điều kiện đo.

### 9. BẢNG TỔNG HỢP YÊU CẦU D2

| Mã | Yêu cầu | Đầu vào → đầu ra |
| --- | --- | --- |
| MC1 | Tra cứu chính xác thông tin suất chiếu | Mã suất → thông tin đúng một suất hoặc báo lỗi; khách xác nhận mới sang R2. |
| MC2 | Tìm lịch chiếu theo ngày và khung giờ | Ngày, khoảng giờ → danh sách suất theo thứ tự. |
| R1 | Xem lịch sử mua vé | Mã khách → toàn bộ đơn đã mua của khách, mới nhất trước; xem vé từng đơn. |
| R2 | Kiểm soát ghế và đặt mua vé | Mã suất, mã khách, ghế → trạng thái hoặc kết quả giao dịch. |
| R3 | Thống kê Top K phim bán chạy | Giao dịch, K → tổng vé và danh sách xếp hạng. |

#### 9.1. Lý do lựa chọn ba yêu cầu riêng

| Mã | Nhu cầu thực tế | Khác với MC1 và MC2 |
| --- | --- | --- |
| R1 | Xem lại giao dịch và vé điện tử. | Khách cần tìm lại vé đã mua. Hệ thống phải liên kết nhiều đơn với các vé tương ứng và giới hạn quyền xem theo tài khoản. |
| R2 | Mua đúng ghế, không bán trùng. | Khách mua theo nhóm cần nhận đủ chỗ đã chọn. Chỉ một ghế không hợp lệ cũng khiến toàn bộ đơn bị từ chối. |
| R3 | Theo dõi phim được mua nhiều. | Rạp cần biết phim nào thu hút khách để cân nhắc tăng suất. Thứ hạng phụ thuộc tổng vé bán qua nhiều suất và thay đổi sau giao dịch. |

#### 9.2. Tiêu chí chấp nhận chung của năm yêu cầu

- **NT-01** – MC1 phải trả đúng một suất hoặc lỗi; MC2 trả danh sách đúng điều kiện và thứ tự; R1 chỉ trả các đơn của khách hiện tại; R2 không bán trùng và không ghi nhận một phần; R3 trả đúng Top K và tổng số vé.

- **NT-02** – Một yêu cầu chỉ được nghiệm thu khi chạy trên dữ liệu mẫu chung, qua ca thành công, ca rỗng/biên và ca lỗi phù hợp. Kết quả từ các module phải đối soát được với bảng mục 7.7, không sử dụng kết quả ghi cứng để thay thế giải thuật.

Tham khảo ý tưởng tổ chức giao diện: Cinestar – https://cinestar.com.vn/. Dữ liệu và nghiệp vụ trong báo cáo do nhóm giả lập, không đại diện cho chính sách hoặc lịch chiếu của Cinestar.

---

<a id="d3"></a>

## D3 · Thiết kế và biện minh lựa chọn

**Bản phân tích tham khảo có AI hỗ trợ.** Mỗi người tự kiểm chứng và viết lại phần biện minh thuộc yêu cầu mình sở hữu, ghi phiên bản và lý do nếu đổi lựa chọn. Các giả định về tần suất cần kiểm chứng với kịch bản thực tế.

### 3A. Quyền sở hữu đề xuất

| Người | Biện minh cá nhân | Phần cài đặt và kiểm chứng |
|---|---|---|
| Nguyễn Ngọc Hà | MC1 và MC2 | Phim, suất, hai cách truy xuất, cập nhật lịch, đối chứng, đo hiệu năng, tích hợp menu |
| Hà Minh Tú | R2 | Phòng, ghế, tính tiền, xử lý giao dịch, điều phối lưu/nạp, kiểm tra không ghi dở |
| Nguyễn Khánh Toàn | R1 và R3 | Quyền truy cập, lịch sử, hạng và điểm, thống kê, đối chiếu doanh thu |
| Tú và Toàn | Xung đột R2–R3 | Cùng xác nhận dữ liệu trước/sau mua. Hà kiểm tra tích hợp với lịch và mã phim. |

### 3B. Phân tích Chương 16 trước khi lựa chọn

| Yêu cầu | Q1 · Có cần thứ tự? | Q2 · Khóa và tần suất | Q3 · Trường hợp xấu | Q4 · Yếu tố thực tế |
|---|---|---|---|---|
| MC1 | Chỉ cần đúng một suất | Mã chuỗi duy nhất, tra cứu nhiều, thay đổi ít | Đôi lúc quét dài có thể chấp nhận khi demo. Nếu phải cam kết thời gian tối đa thì cần thay phương án. | Chi phí bộ nhớ, xử lý mã trùng, độ dài mã và đồng bộ sau sửa lịch |
| MC2 | Ngày, giờ, mã tăng dần | Khoảng thời gian, lọc phim tùy chọn. Đọc nhiều sau khi nạp. | Không thể bỏ qua chi phí xuất nhiều kết quả. Tránh đọc cả năm lịch khi chỉ hỏi một giờ. | Phút qua ngày, nhiều suất đồng giờ, chi phí nạp lại và thay đổi lịch |
| R1 | Mới nhất trước, cùng thời điểm thì mã đơn tăng | Mã khách từ phiên, nhiều đơn mỗi khách, xem theo nhu cầu | Duyệt toàn bộ đơn có thể tạm chấp nhận ở rạp nhỏ, cần đổi nếu lịch sử tăng nhanh. | Quyền riêng tư, giữ giá đã trả, thứ tự khi trùng giờ |
| R2 | Không cần thứ tự ưu tiên giữa ghế | Cặp suất và ghế, nhiều lần kiểm tra trước một lần mua | Không cho phép một phần đơn bị ghi. Chi phí kiểm tra trong một phòng phải dự đoán được. | Phòng có kích thước khác nhau, ghế khóa, ghế VIP, giả lập xử lý lần lượt |
| R3 | Vé giảm dần rồi mã phim tăng | Tổng theo phim, cập nhật khi bán, K do quản trị viên nhập | Không chấp nhận kết quả cũ. Có thể chờ tính báo cáo nếu ít xem. | Chỉ 22 phim trong mẫu, K có thể gần số phim, cần cân nhắc chi phí duy trì xếp hạng |

### 3C. So sánh bảy tiêu chí

Ký hiệu **n** là số phần tử của phương án đang xét, **r** là số phần tử trong khoảng, **k** là giới hạn xếp hạng. Giả sử so sánh khóa chuẩn có chi phí hằng. Cột cuối mô tả trung bình và xấu nhất. Chèn/xóa bao gồm chi phí duy trì thứ tự. Bảng dùng chung, từng yêu cầu đối chiếu riêng ở bảng kế tiếp.

| Phương án | 1. Tìm khóa | 2. Tìm vị trí i | 3. Chèn/xóa | 4. Duyệt có thứ tự | 5. Khoảng/lân cận | 6. Cực trị | 7. Trung bình và xấu nhất |
|---|---|---|---|---|---|---|---|
| A. Mảng động chưa sắp | O(n) | O(1) | Cuối O(1) khấu hao, giữa O(n) | Sắp bản sao O(n log n) | O(n) lọc | O(n) | Quét tuyến tính, lần tăng sức chứa có thể O(n) |
| B. Mảng đã sắp theo khóa | O(log n) | O(1) | O(n) | O(n) | O(log n + r) | O(1) ở hai đầu | Tra cứu có chặn logarit, cập nhật thường phải dời phần tử |
| C. Bảng băm nối chuỗi | Kỳ vọng O(1) | Không có thứ hạng, duyệt O(n+b) | Kỳ vọng O(1) khi tải được kiểm soát | Thu thập rồi sắp O(b+n log n) | O(b+n) | O(b+n) | b ngăn, đụng độ tập trung làm tìm/xóa O(n) |
| D. Cây tìm kiếm cân bằng | O(log n) | O(n) khi không lưu kích thước cây con | O(log n) | O(n) | O(log n + r) | O(log n) | Có chặn logarit nếu duy trì cân bằng |
| E. Heap nhị phân | Khóa bất kỳ O(n) | Ô vật lý O(1), thứ hạng i không trực tiếp | Thêm hoặc bỏ đỉnh O(log n), xóa theo khóa O(n) | Lấy lần lượt từ bản sao O(n log n) | O(n) | Đỉnh O(1), phía đối diện O(n) | Đẩy/sàng tối đa O(log n), xem đỉnh luôn O(1) |
| F. Mảng ghế đánh địa chỉ trực tiếp | O(1) với tọa độ hợp lệ | O(1) | Đổi trạng thái O(1), đổi kích thước O(n) | O(n) theo hàng/cột | O(r) cho dải ô liên tục | Tìm ghế trống đầu tiên O(n) | Truy cập ô luôn O(1) sau khi xác định suất |

| Yêu cầu | 1. Khóa | 2. Vị trí | 3. Ghi | 4. Thứ tự | 5. Khoảng | 6. Cực trị | 7. Rủi ro chi phối |
|---|---|---|---|---|---|---|---|
| MC1 · A/B/C/D | C nhanh kỳ vọng, B/D có chặn | Không cần | C tránh dời như B | Không cần | Không cần | Không cần | C có thể suy giảm về A |
| MC2 · A/B/C/D | B/D theo thời gian | B truy cập giữa trực tiếp | D thuận lợi hơn B khi sửa dày | B/D có sẵn | B/D tìm biên, A/C quét | B xem đầu nhanh | B chậm khi chèn liên tục |
| R1 · A/B/C | A lọc, C nhóm theo khách | B thuận khi phân trang | A thêm cuối rẻ, B duy trì thứ tự tốn hơn | A/C phải sắp phần phù hợp nếu chưa sắp | B theo khách và thời điểm | B xem đơn đầu của nhóm sau tìm biên | A duyệt mọi đơn kể cả khách mới |
| R2 · A/C/F | F theo tọa độ, C theo cặp mã | F trực tiếp | F đổi ô, A có thể quét vé | F in đúng hàng | F đọc một hàng | Không cần | F tốn chỗ khi phòng rất thưa |
| R3 · A/B/E | Cần tổng theo phim trước khi chọn | B đọc hạng i, E không bảo đảm | B dời khi đổi hạng, E sàng lúc báo cáo | B có sẵn, E cần sắp K kết quả | Không cần | E xem ngưỡng loại nhanh | Khi K gần số phim, E mất lợi thế so với sắp A |

### 3D. Phương án đề xuất sau phân tích

1. **MC1 · Hà.** Tự viết bảng băm C lưu vị trí bản ghi theo mã. Mỗi nút nối sang nút đụng độ trong cùng ngăn. So sánh đủ mã trước khi trả về. Chọn vì đọc theo khóa nhiều, không cần thứ tự. A làm đối chứng, B tốn dời khi chèn, D phù hợp hơn nếu phải bảo đảm thời gian xấu nhất. Đổi khi các mã dồn ngăn hoặc bộ nhớ hạn chế. Theo dõi hệ số tải và chuỗi dài nhất.
2. **MC2 · Hà.** Dùng B chứa vị trí suất theo bộ (ngày, giờ, mã). Tìm nhị phân điểm đầu rồi quét đến trước biên cuối. Chi phí tạo O(n log n), truy vấn O(log n + r) với r tính cả suất sau đó bị loại. A và C phải quét. D đáng cân nhắc nếu sửa lịch thường xuyên. Sắp xếp hàng loạt hữu ích khi lịch đầu vào không theo thứ tự. Bản thử dùng hàm sắp xếp thư viện, không tính đó là cấu trúc tự viết.
3. **R1 · Toàn.** Giai đoạn rạp nhỏ dùng A lọc theo phiên rồi sắp h đơn của khách, O(n + h log h). Dễ đối soát và ít dữ liệu phụ. Nếu nhiều khách tra cứu đồng thời hoặc n lớn, đo lại B theo khách và thời điểm hoặc C nhóm mã đơn theo khách. Cần kiểm tra quyền cả lúc mở chi tiết.
4. **R2 · Tú.** Dùng F theo từng suất đang quản lý. Tự xây mô hình ghế từ cấu hình phòng và vé. Với m ghế chọn, dùng dấu tạm để phát hiện trùng trong O(m) sau khi xác định suất và chuẩn bị vùng đánh dấu. Tạo mới cả vùng tốn O(số ô). Tránh quét mọi vé cho từng ghế. C có thể tiết kiệm chỗ khi số suất rất lớn nhưng bán thưa. Bản sản phẩm nên cấp phát theo nhu cầu và phải xem lại trạng thái khi xác nhận.
5. **R3 · Toàn.** Khi chỉ 22 phim, sắp toàn bộ số đếm là đối chứng đơn giản. Để hỗ trợ truy vấn K nhỏ trên danh mục tăng dần, tự viết E giới hạn K, giữ phim kém nhất trong nhóm đang chọn ở đỉnh. Nếu có F phim có vé và k = min(K,F), chọn và xuất theo thứ tự mất O(F log(k+1) + k log(k+1)), bộ nhớ phụ O(k), chưa gồm tổng hợp vé. Khi K gần F hoặc danh mục luôn nhỏ, dùng kết quả đo để cân nhắc sắp toàn bộ. Đây là quyết định cần kiểm chứng, chưa có số đo chứng minh heap nhanh hơn với 22 phim.

**Hai cấu trúc tự cài đặt đề xuất theo mục 6.2** là bảng băm MC1 và heap giới hạn K của R3. Mảng thư viện chỉ chứa các ô. Nhóm phải tự xử lý băm, đụng độ, liên kết, quy tắc ưu tiên và sàng heap. Không tính các hàm tìm kiếm hoặc sắp xếp thành cấu trúc thứ ba. Heap đóng góp minh chứng CLO7 qua quan hệ cha–con và chiều cao. Nếu loại heap sau thực nghiệm, phải đánh giá lại và bảo đảm còn hai cấu trúc tự viết thực sự trọng tâm.

### 3E. Giải quyết xung đột và tính đúng

**R2–R3.** Chọn đánh đổi có chủ đích. Khi thanh toán thành công, ghi đơn và vé theo một lần xác nhận. Không duy trì sẵn thứ hạng sau từng vé. Khi quản trị viên hỏi, gom các vé hợp lệ theo mã phim qua suất rồi tính Top K. Chi phí báo cáo gồm đọc V vé và tra cứu các khóa liên quan, kỳ vọng O(V) nếu các phép tra và tăng đếm có chi phí kỳ vọng hằng. Với cách duyệt danh mục F phim để tìm từng bộ đếm, chi phí có thể lên O(VF). Chấp nhận tính lại vì giả định xem báo cáo ít hơn đặt vé. Nếu xem liên tục, đo phương án cập nhật tổng theo phim trong cùng lần ghi và khôi phục tổng nếu giao dịch lỗi.

**MC1–MC2.** Một nguồn bản ghi, hai đường truy xuất. Sau sửa lịch, tạo lại hai chỉ mục trên bản tạm, chỉ thay thế khi cả hai hợp lệ. Chi phí dựng lại theo lô cao nhưng ít nguy cơ lệch. Không giữ con trỏ qua lần thay đổi vùng nhớ. Hủy mềm giữ mã cho MC1 và loại khỏi MC2.

| Bất biến cần giữ | Vì sao đúng | Ca có thể làm sai |
|---|---|---|
| MC1 tìm trong đúng ngăn | Mọi mã được chèn và tìm bằng cùng hàm băm, đối chiếu cả chuỗi | Hai mã cùng ngăn, mã rỗng, mã trùng |
| MC2 không bỏ suất cùng giờ | Tìm biên trái đầu tiên có thời điểm ≥ từ, dừng khi ≥ đến | Dừng ngay lần thấy 18:00 ở giữa nhóm |
| R1 đúng chủ đơn | Mã khách lấy từ phiên và đối chiếu trước khi trả chi tiết | KH001 gửi mã đơn của KH002 |
| R2 không bán một phần | Kiểm tra toàn bộ trước khi công bố trạng thái mới | A3 trống nhưng A2 đã bán |
| R3 giữ đúng k phim tốt nhất | Khi đã đầy, chỉ thay đỉnh nếu ứng viên tốt hơn phim yếu nhất. Sau sàng, đỉnh lại là phim yếu nhất. | Hai phim đồng vé ở ranh giới K, quên so mã |

### 3F. Kiến trúc và trách nhiệm

| Tầng | MC1 / MC2 | R1 | R2 | R3 |
|---|---|---|---|---|
| Presentation | Nhận mã, ngày, giờ và hiển thị | Nhận lựa chọn đơn | Chọn ghế, xác nhận | Nhận K, in bảng |
| DSA Core | Tra mã, lọc khoảng, kiểm tra mở bán | Xác thực chủ đơn và sắp lịch sử | Kiểm tra, tính tiền, ghi nhận | Tổng hợp vé, xếp hạng |
| Persistence | Đọc/ghi phim và lịch | Đọc/ghi khách và đơn | Đọc/ghi thay đổi đã xác nhận | Nạp vé nguồn, không tính báo cáo |

Console đủ để trình bày các bước tra cứu, biến đổi ghế, điểm và xếp hạng. Nhóm ưu tiên hiển thị dấu vết thuật toán và bảng đo. Nếu không làm web, dùng chính lý do này trong phần thiết kế sau khi nhóm thống nhất.

<a id="d4"></a>

## D4 · Mã nguồn và trình tự tích hợp

| Thứ tự | Đường dẫn dự kiến | Người phụ trách và điều kiện bàn giao |
|---|---|---|
| 1 | `src/dsa_core/models/{Phim,SuatChieu,KieuDuLieu}.h` | Hà tổng hợp. Tú thêm phòng, ghế, đơn, vé. Toàn thêm khách, hạng và thống kê. Mỗi kiểu định nghĩa một lần. |
| 2 | `src/persistence/{DuLieuPhim,DuLieuDatVe,DuLieuKhachHang,DuLieuMau,LuuTru}.{h,cpp}` | Mỗi người nạp dữ liệu mình quản lý. Tú điều phối ghi. Hà ghép lúc khởi động. Kiểm tra lỗi trước khi dùng. |
| 3 | `src/dsa_core/repositories/` | Hà quản lý KhoPhim, KhoSuatChieu. Tú quản lý KhoPhongChieu, KhoGheTheoSuat, KhoDonHang, KhoVe. Toàn quản lý KhoKhachHang. |
| 4 | `src/dsa_core/structures/BangBam.h`, `algorithms/Search/`, `algorithms/Sort/` trong core | Hà viết hàm tra cứu đối chứng, chỉ mục mã, sắp lịch và tìm biên. |
| 5 | `src/dsa_core/services/QuanLyPhim.{h,cpp}` | Hà cung cấp timPhimTheoMa, timSuatChieuTheoMa, timSuatChieuTheoKhoangGio, kiemTraMoBan và kiểm tra trùng lịch. |
| 6 | `src/dsa_core/services/QuanLyDatVe.{h,cpp}` | Tú cung cấp demGheTrong, demGheDaBan, datMuaVe. Trả kết quả giao dịch hoặc lỗi, không in từ core. |
| 7 | `src/dsa_core/services/{QuanLyKhachHang,ThongKe}.{h,cpp}`, `src/dsa_core/structures/Heap.h` | Toàn cung cấp layMucGiamGia, tinhDiemTichLuy, xemLichSuMuaVe, timTopKPhimBanChay và doanh thu. |
| 8 | `src/presentation/` và `src/main.cpp` | Hà ghép MenuChinh, MenuPhim với MenuDatVe của Tú, MenuKhachHang và MenuThongKe của Toàn. |
| 9 | `tests/unit/`, `tests/integration/`, `benchmarks/`, `data/`, `README.md` | Test, đo, ghi lệnh build thực tế và bộ dữ liệu. Mỗi chương trình chỉ có một main. |

**Quy ước nhóm.** Dùng C++17, struct, hàm tiếng Việt không dấu, using namespace std; và include guard bằng #ifndef, #define, #endif. Chỉ include header. Các ký hiệu ngoặc nhọn trong bảng liệt kê các tên file riêng.

**Quy trình lưu.** Đọc CSV vào vùng tạm, chuyển sang core kiểm tra mã, tham chiếu, thời gian, giá và liên kết. Dựng lại trạng thái ghế từ vé và chỉ mục từ bản ghi nguồn. Chỉ dùng dữ liệu mới sau khi kiểm tra xong. Ghi một bộ file phiên bản mới, kiểm tra đầy đủ rồi chuyển sang phiên bản đó. Nếu lỗi giữ bản cũ và báo lỗi. Không cộng lại điểm đã lưu. Không khóa kích thước ở 22 hoặc 189. Phải quy định cách đọc chuỗi chứa dấu phẩy và dấu nháy.

**Git và họp nhóm.** Mỗi người dùng tài khoản riêng, nhánh riêng, commit theo thay đổi thực, kèm ca kiểm thử. Người khác review trước khi ghép. Ghi biên bản từng buổi theo mẫu “ngày thực tế | người dự | vấn đề | lựa chọn và lý do | ai làm | hạn | liên kết commit”. Không suy ra mức đóng góp chỉ từ số commit.
