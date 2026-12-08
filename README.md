# MSPM0_Robot_Template

零 SysConfig、零 RTOS 的 MSPM0G3507 / MSPM0G3519 通用赛题应用模板，底层框架与硬件生成器统一由外部仓库 `MSPM0_Robot_Lib` 提供。

## 目录结构

| 路径 | 职责 |
| --- | --- |
| `boards/mspm0g3507.json` / `boards/mspm0g3519.json` | 声明主控型号、时钟、UART/I2C/PWM/GPIO 引脚（改硬件只改这里） |
| `app/app_main.c` | 赛题业务逻辑入口（覆写 `App_Init` / `App_RegisterTasks`） |
| `CMakeLists.txt` | 自动定位外部库 `MSPM0_Robot_Lib` 并调用 `mspm0_add_robot_firmware()` |

## 外部库定位顺序

1. `-DMSPM0_LIB_DIR=<本地路径>`
2. `lib/MSPM0_Robot_Lib`（推荐用于比赛锁版本的 Git Submodule）
3. `../MSPM0_Robot_Lib`（同级开发目录自动探测）
4. `-DMSPM0_LIB_GIT_URL=<远端 Git URL>`（CMake `FetchContent` 自动拉取）

## 构建与烧录

```powershell
# MSPM0G3507
cmake --preset local
cmake --build --preset local
cmake --build --preset local --target flash

# MSPM0G3519
cmake --preset local-g3519
cmake --build --preset local-g3519
cmake --build --preset local-g3519 --target flash
```
