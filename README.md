# BÀI TẬP LỚN MÔN VI XỬ LÝ – VI ĐIỀU KHIỂN
## Thông tin chung

Học kì: 261  
Môn học: Vi xử lý - Vi điều khiển (CO3009)  
Lớp: L01  
Nhóm thực hiện đề tài: 855-980-638  
Giảng viên hướng dẫn: TS. Lê Trọng Nhân

---

## Sinh viên thực hiện
1. Nguyễn Mạnh Lân - 2411855
2. Trần Ngọc Luân - 2411980
3. Lê Quang Nguyên Phong - 2412638

---

## Mô tả dự án
Nhóm hiện thực hệ thống đèn giao thông cho ngã tư 2 tuyến đường trên mạch XNUCLEO-F103RB (chip STM32F103RB), gồm các chế độ:
 * Chế độ tự động: Hai tuyến đường hiển thị đèn Đỏ – Xanh – Vàng hoạt động luân phiên theo thời gian cài đặt.
 * Chế độ điều chỉnh bằng tay: Người dùng chuyển trạng thái đèn bằng nút nhấn.
 * Chế độ chỉnh thời gian: Người dùng thay đổi thời gian mỗi đèn bằng nút nhấn, thông tin hiển thị trên LCD.
 * Chế độ hiển thị thông số môi trường: Hệ thống đọc cảm biến DHT20, hiển thị nhiệt độ và độ ẩm trên LCD.

---

## Cấu trúc chương trình

```text
CO3009-Assignment/  
├── .settings/  
│   ├── language.settings.xml  
│   ├── org.eclipse.cdt.core.prefs  
|   └── stm32cubeide.project.prefs  
├── Core/
│   ├── Inc/     button.h, dht20.h, display.h, fsm_automatic.h,  
│   │            fsm_manual.h, fsm_sensor.h, fsm_traffic.h, fsm_tuning.h,  
|   |            fsm_ui.h, global.h, input.h, lcd_i2c.h, led.h, main.h,  
|   |            scheduler.h, sensor.h, software_timer.h, stm32f1xx_hal_conf.h,  
|   |            stm32f1xx_it.h, system_stm32f1xx.c, traffic_light.h  
│   ├── Src/     button.c, dht20.c, display.c, fsm_automatic.c,  
│   │            fsm_manual.c, fsm_sensor.c, fsm_traffic.c, fsm_tuning.c,  
|   |            fsm_ui.c, global.c, input.c, lcd_i2c.c, led.c, main.c,  
|   |            scheduler.c, sensor.c, software_timer.c, stm32f1xx_hal_msp.c,  
|   |            stm32f1xx_it.c, syscalls.c, sysmem.c, system_stm32f1xx.c,  
|   |            traffic_light.c  
|   └── Startup/ startup_stm32f103rbtx.s  
├── Drivers/  
│   ├── CMSIS/  
|   |   ├──Device/ST/STM32F1xx/Include/ stm32f103xb.h, stm32f1xx.h, system_stm32f1xx.h  
|   |   └──Include/ cmsis_armcc.h, cmsis_armclang.h, cmsis_compiler.h, cmsis_gcc.h,  
|   |               cmsis_iccarm.h, cmsis_version.h, core_armv8mbl.h, core_armv8mml.h,  
|   |               core_cm0.h, core_cm0plus.h, core_cm1.h, core_cm23.h, core_cm3.h,  
|   |               core_cm33.h, core_cm4.h, core_cm7.h, core_sc000.h, core_sc300.h,  
|   |               mpu_armv7.h, mpu_armv8.h, tz_context.h  
|   └── STM32F1xx_HAL_Driver/  
|       ├──Inc/ stm32f1xx_hal.h, stm32f1xx_hal_cortex.h, stm32f1xx_hal_def.h,  
|       |  |    stm32f1xx_hal_dma.h, stm32f1xx_hal_dma_ex.h, stm32f1xx_hal_exti.h,  
|       |  |    stm32f1xx_hal_flash.h, stm32f1xx_hal_flash_ex.h, stm32f1xx_hal_gpio.h,  
|       |  |    stm32f1xx_hal_gpio_ex.h, stm32f1xx_hal_i2c.h, stm32f1xx_hal_pwr.h,  
|       |  |    stm32f1xx_hal_rcc.h, stm32f1xx_hal_rcc_ex.h, stm32f1xx_hal_tim.h,  
|       |  |    stm32f1xx_hal_tim_ex.h, stm32f1xx_hal_uart.h  
|       |  └──Legacy/ stm32_hal_legacy.h  
|       └──Src/ stm32f1xx_hal.c, stm32f1xx_hal_cortex.c, stm32f1xx_hal_dma.c,  
|               stm32f1xx_hal_exti.c, stm32f1xx_hal_flash.c, stm32f1xx_hal_flash_ex.c,  
|               stm32f1xx_hal_gpio.c, stm32f1xx_hal_gpio_ex.c, stm32f1xx_hal_i2c.c,  
|               stm32f1xx_hal_pwr.c, stm32f1xx_hal_rcc.c, stm32f1xx_hal_rcc_ex.c,  
|               stm32f1xx_hal_tim.c, stm32f1xx_hal_tim_ex.c, stm32f1xx_hal_uart.c  
├── .cproject  
├── .gitignore  
├── .mxproject  
├── .project  
├── CO3009_Assignment.ioc  
├── STM32F103RBTX_FLASH.ld  
└── README.md  
```
---

## Build và nạp chương trình
1.	Clone mã nguồn: git clone https://github.com/MLana-protoSignal/CO3009-Assignment.git  
2.	Mở STM32CubeIDE → File → Open Projects from File System → chọn thư mục dự án.  
3.	Kiểm tra cấu hình: Board NUCLEO-F103RB, SYS → Debug: Serial Wire.  
4.	Build chương trình (Ctrl + B).  
5.	Nạp chương trình bằng STM32CubeProgrammer thông qua file HEX (File có đuôi .hex ở folder Debug).
---

## Hướng dẫn vận hành
### I. Trạng thái khởi động:
Ở trạng thái khởi động, hệ thống mặc định ở trạng thái ĐỎ-XANH (Làn 1 đèn đỏ và làn 2 đèn xanh) của chế độ tự động (AUTO). Thời gian đèn đỏ được thiết lập sẵn là 33 giây, thời gian đèn xanh được thiết lập sẵn là 30 giây và thời gian đèn vàng được thiết lập sẵn là 3 giây. Màn hình LCD mặc định ở trạng thái xem đèn (VIEW_LIGHT) của chế độ xem (VIEW) hiển thị trạng thái đèn của 2 làn cùng với thời gian đèn mỗi làn kèm với chữ "AUTO" thể hiện hệ thống đang ở chế độ tự động (AUTO).
### II. Máy trạng thái đèn giao thông:
1. Chế độ tự động (AUTO):  
 * Ở chế độ tự động (AUTO), hệ thống sẽ chuyển đèn tự động theo thứ tự ĐỎ-XANH, ĐỎ-VÀNG, XANH-ĐỎ, VÀNG-ĐỎ, ĐỎ-XANH, ...
2. Chế độ điều chỉnh bằng tay (MAN):  
 * Ở chế độ điều chỉnh bằng tay (MAN), mỗi lần người dùng nhấn BTN 3, hệ thống sẽ chuyển đèn theo thứ tự ĐỎ-XANH, ĐỎ-VÀNG, XANH-ĐỎ, VÀNG-ĐỎ, ĐỎ-XANH, ... Ngoài ra, với các trạng thái điều chỉnh bằng tay có đèn vàng, hệ thống sẽ load thời gian đèn vàng dùng cho trạng thái đèn vàng của làn đường tương ứng được dùng trong chế độ AUTO rồi tự động đếm ngược và chuyển sang trạng thái đèn tiếp theo.
3. Chuyển đổi giữa chế độ tự động (AUTO) và chế độ điều chỉnh bằng tay (MAN):  
 * Để chuyển đổi giữa các các trạng thái tự động và các trạng thái điều chỉnh bằng tay, người dùng chỉ cần nhấn BTN 1 (Khi máy trạng thái của LCD không ở chế độ chỉnh thời gian (SET)). Tuy nhiên, khi nhấn BTN 2 (Hệ thống vào chế độ chỉnh thời gian (SET)), chế độ MAN tự động chuyển sang chế độ AUTO cho tới khi thoát khỏi chế độ chỉnh thời gian.
### III. Máy trạng thái cho LCD:
1. Chế độ xem (VIEW):  
 * Trạng thái mặc định của chế độ xem (VIEW) là trạng thái xem đèn (VIEW_LIGHT). Trạng thái này sẽ hiển thị trạng thái đèn của 2 làn cùng với thời gian đèn mỗi làn kèm với chữ "AUTO" hoặc "MAN" thể hiện hệ thống đang ở chế độ AUTO hoặc chế độ MAN của máy trạng thái đèn giao thông.  
 * Khi nhấn BTN 4 từ trạng thái xem đèn (VIEW_LIGHT), hệ thống sẽ chuyển sang trạng thái xem nhiệt độ (VIEW_TEMP). Trạng thái này sẽ hiển thị nhiệt độ đọc được từ cảm biến DHT20 (Cảm biến đọc mỗi 2 giây). Khi không nhấn BTN 2, BTN 3 (Khi máy trạng thái đèn giao thông ở chế độ AUTO) hay BTN 4, sau 5s, hệ thống sẽ tự động chuyển trạng thái xem nhiệt độ (VIEW_TEMP) về lại trạng thái xem đèn (VIEW_LIGHT).  
 * Khi nhấn BTN 4 từ trạng thái xem nhiệt độ (VIEW_TEMP), hệ thống sẽ chuyển sang trạng thái xem độ ẩm (VIEW_HUMI). Trạng thái này sẽ hiển thị độ ẩm đọc được từ cảm biến DHT20. Khi không nhấn BTN 2, BTN 3 (Khi máy trạng thái đèn giao thông ở chế độ AUTO) hay BTN 4, sau 5s, hệ thống sẽ tự động chuyển trạng thái xem độ ẩm (VIEW_HUMI) về lại trạng thái xem đèn (VIEW_LIGHT).  
 * Khi nhấn BTN 4 từ trạng thái xem độ ẩm (VIEW_HUMI), hệ thống sẽ chuyển sang trạng thái xem đèn (VIEW_LIGHT).  
 * Khi máy trạng thái đèn giao thông ở chế độ AUTO, BTN 3 sẽ thực hiện tác vụ ngược lại với BTN 4, với mỗi lần người dùng nhấn BTN 3, hệ thống sẽ đi từ qua trạng thái theo thứ tự VIEW_LIGHT, VIEW_HUMI, VIEW_TEMP, VIEW_LIGHT, ...
2. Chế độ chỉnh thời gian (SET):  
 * Khi vào chế độ chỉnh thời gian (SET), với mỗi lần người dùng nhấn BTN 2, hệ thống sẽ lần lượt đi vào các trạng thái theo thứ tự chỉnh thời gian đèn xanh làn 1 (SET_G1), chỉnh thời gian đèn vàng làn 1 (SET_A1), chỉnh thời gian đèn xanh làn 2 (SET_G2), chỉnh thời gian đèn vàng làn 2 (SET_A2). Chỉ khi người dùng nhấn BTN 2 sau khi hoàn tất chỉnh thời gian đèn vàng làn 2 (SET_A2), hệ thống mới lưu thời gian các đèn đã được chỉnh và đưa người dùng về trạng thái VIEW_LIGHT của chế độ VIEW.  
 * Trong quá trình chỉnh thời gian, trước khi nhấn BTN 2 ở trạng thái SET_A2, chỉ cần người dùng nhấn BTN 1, hệ thống sẽ hủy chế độ SET và thời gian vừa chỉnh sẽ không được lưu vào hệ thống.  
 * Sau khi hệ thống lưu thời gian các đèn đã được chỉnh và đưa người dùng về trạng thái VIEW_LIGHT của chế độ VIEW, người dùng phải đợi máy trạng thái của đèn giao thông về lại trạng thái ĐỎ-XANH của chế độ AUTO, hệ thống lúc này mới sử dụng thời gian mà người dùng vừa lưu trước đó. Trong quá trình đợi, máy trạng thái của đèn giao thông về lại trạng thái ĐỎ-XANH của chế độ AUTO, LCD sẽ hiển thị kèm "*MOI" để báo hiệu cho người dùng biết hệ thống chưa sử dụng thời gian mà người dùng vừa lưu trước đó.  
 * Công thức tính toán thời gian đèn đỏ ở cả 2 làn:  
   +) T(Đỏ làn 1) = T(Xanh làn 2) + T(Vàng làn 2)  
   +) T(Đỏ làn 2) = T(Xanh làn 1) + T(Vàng làn 1)  
### IV. Link video demo: 

Video Demo các sử dụng: https://drive.google.com/file/d/1_Huc8RFnLdKb0QYvOQ7KSUDz9o-on0Tl/view?usp=drive_link

---
