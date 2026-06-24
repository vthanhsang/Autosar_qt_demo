# AutosarQtDemo

Mô phỏng kiến trúc layer của AUTOSAR (ASW → RTE → ECU Abstraction → MCAL)
hoàn toàn trên PC bằng Qt Widgets.

```
ASW (TemperatureSWC, FanControlSWC)
 ↓ chỉ gọi Rte_Read_xxx / Rte_Write_xxx / Rte_Call_xxx
RTE (Rte) — VSA buffer + điều phối giữa các layer
 ↓ gọi API của ECU Abstraction
ECU Abstraction (TemperatureSensor, FanDriver) — quy đổi raw <-> giá trị vật lý
 ↓ gọi API của MCAL
MCAL (AdcDriver, DioDriver) — mô phỏng truy cập "phần cứng"
```

## Quy tắc kiến trúc được tuân thủ trong code

- **ASW không include ECU Abstraction hay MCAL.** `TemperatureSWC.cpp` và
  `FanControlSWC.cpp` chỉ `#include "RTE/Rte.h"`. Toàn bộ giao tiếp đi qua
  `Rte_Read_*`, `Rte_Write_*`, `Rte_Call_*` — đúng tinh thần Sender-Receiver
  / Client-Server port của AUTOSAR.
- **2 SWC không gọi trực tiếp lẫn nhau.** `TemperatureSWC` ghi nhiệt độ vào
  RTE; `FanControlSWC` đọc nhiệt độ từ RTE — chúng không biết sự tồn tại
  của nhau.
- **RTE là nơi duy nhất "biết" cả 2 phía.** RTE chuyển tiếp xuống
  `TemperatureSensor`/`FanDriver` (ECU Abstraction), việc này mô phỏng đúng
  vai trò RTE sinh ra bởi RTE Generator dựa trên port mapping.
- **ECU Abstraction quy đổi đơn vị, MCAL chỉ biết số thô.** `AdcDriver` chỉ
  trả về 0–4095; `TemperatureSensor` mới là nơi map sang độ C.

## Luồng dữ liệu khi chạy demo

1. Người dùng kéo `QSlider` trên dashboard → `MainWindow::onSliderMoved()`
   ghi giá trị thô vào `AdcDriver` (đóng vai trò "thế giới vật lý" tác động
   lên MCU — đây là phần nằm *ngoài* 4 layer, giống một test bench).
2. Mỗi 200ms, `TemperatureSWC::Runnable_ReadAndSend()` chạy (mô phỏng OS Task),
   gọi `Rte_Call_PT_RawSensor_ReadTemperature()` → RTE gọi xuống
   `TemperatureSensor::ReadTemperature()` → `AdcDriver::Adc_ReadGroup()`.
3. `TemperatureSWC` ghi giá trị độ C vào RTE qua `Rte_Write_PT_Temperature_value()`.
4. `FanControlSWC::Runnable_DecideAndActuate()` đọc giá trị này qua
   `Rte_Read_PT_Temperature_value()`, so với ngưỡng 40°C, quyết định ON/OFF.
5. `FanControlSWC` ghi quyết định qua `Rte_Write_PT_FanCmd_state()` → RTE gọi
   xuống `FanDriver::SetFanState()` → `DioDriver::Dio_WriteChannel()`.
6. RTE phát signal Qt (`temperatureUpdated`, `fanStateUpdated`) để
   `MainWindow` cập nhật dashboard real-time (đóng vai trò một tool giám sát
   gắn ngoài, không phải một phần của 4 layer).

## Build

Cần Qt5 (hoặc Qt6, chỉnh `QT_VERSION` nếu dùng qmake6) với qmake.

```bash
# Ubuntu/Debian
sudo apt-get install qtbase5-dev qt5-qmake

cd AutosarQtDemo
qmake AutosarQtDemo.pro
make
./AutosarQtDemo
```

Hoặc mở `AutosarQtDemo.pro` trực tiếp bằng **Qt Creator** → Build → Run.

## Tùy biến thêm

- Đổi ngưỡng bật quạt: gọi `m_fanControlSWC->SetThreshold(value)` trong
  `MainWindow` (hiện đang fix 40°C, có thể thêm 1 QSlider/QSpinBox nữa).
- Thêm SWC thứ 3 (ví dụ `LedWarningSWC` cảnh báo quá nhiệt): chỉ cần thêm
  port mới trong `Rte.h`/`Rte.cpp`, không cần sửa 2 SWC hiện có — đó chính
  là lợi ích của kiến trúc layer này.
