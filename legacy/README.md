# legacy —— 历史版本快照

本目录存放 2024 年导线测量计算程序（控制台版）的**历史快照**，按版本分目录。
每个版本目录固定为 3 个文件：`main.cpp`、`Angle_conversion_module.h`、`Point_angle_conversion_module.h`。
文件名不带版本号，版本由目录名区分；源文件为 UTF-8 + CRLF，转换时仅改扩展名/文件名，**未改动任何代码内容**。
`main` 分支上的当前代码（Qt Widgets 工程）不在此目录，历史版本不做常设分支，用 tag 标识。

## 版本与头文件配对

| 版本目录 | `main.cpp` 源 | `Angle_conversion_module.h` 源 | 配对依据 |
|---|---|---|---|
| `1.0/` | `main CPP1.0.txt` | `Angle_conversion_module-h.txt`（原始版） | 09-14；已调用 `twopoint_to_azimuth`、`angleDMS_to_angle_dot`，未用 1.2/1.3 新增符号 |
| `1.1/` | `main CPP1.1.txt` | `Angle_conversion_module-h.txt`（原始版） | 09-18 11:52，与两个头文件备份 11:53 同刻，「模块分离」里程碑 |
| `1.2.0/` | `main CPP1.2.0.txt` | `Angle_conversion_module-h 1.2.txt` | 09-21 10:58，与 1.2 头文件 10:57 同分钟 |
| `1.2.1/` | `main CPP1.2.1.txt` | `Angle_conversion_module-h 1.2.txt` | 09-23，介于 1.2 与 1.3 之间 |
| `1.2.4/` | `main CPP1.2.4.txt` | `Angle_conversion_module-h 1.2.txt` | 同上 |
| `1.3.2/` | `main CPP1.3.2.txt` | `Angle_conversion_module-h 1.3.txt` | 09-30 14:22，1.3 头文件 14:14；仅 1.3 版定义了 `DMS_angle_Output`，1.3.2 调用了它 |

`Point_angle_conversion_module.h` 只有唯一版本（`Point_angle_conversion_module-h.txt`，含 `coordinate_points` 与 `twopoint_to_azimuth`），复制 6 份。
Angle 头文件：原始版 2 份、1.2 版 3 份、1.3 版 1 份；1.2 只修负号丢失，1.3 只新增 `DMS_angle_Output`，均未删改其他接口。

原始工程没有独立 `.cpp` 实现文件，逻辑全在 `main` 里，两个 `.h` 直接写 `struct` 与非 `inline` 全局函数体。
6 个 `main.cpp` 的 `#include` 顺序一律 Angle → Point，因为 Point 头文件用到 `PI` 和 `radian_to_angle_dot()`（定义在 Angle 头文件），顺序颠倒会编译失败。

## 编译验证

任一版本目录内执行（MinGW/GCC，UTF-8 中文注释无额外选项）：

```
g++ -std=c++17 main.cpp -o app
```

用 MSVC 编译时需保留 UTF-8 BOM 或加 `/utf-8`，否则易触发 C4819 警告/乱码。

已用 MinGW g++ 13.1 逐个做 `-fsyntax-only` 检查：`1.0`、`1.2.0`、`1.2.1`、`1.2.4`、`1.3.2` 通过。
**`1.1/main.cpp` 不通过**：原始 `main CPP1.1.txt` 自身缺少 `main()` 的结尾 `}`（末行停在注释，g++ 报 `expected '}' at end of input`）。
按「不改变历史原貌」原则未补括号，该快照保留 2024 年归档时的真实状态。

## 其他资料

`_docs/` 存放不属于任何版本源码的归档材料：两份闭合测试数据、`后续版本开发内容.txt`（1.4 计划文档）、两份 Qt 安装/镜像源文档。
`1.4` 没有代码，只作为 `main` 上的开发目标，不设历史版本目录。

## 标签规划

`v1.0`、`v1.1`、`v1.2.0`、`v1.2.1`、`v1.2.4`、`v1.3.2` 各自指向对应的导入提交，
顺序按真实版本演进，提交日期用真实当天，不回填 2024 年日期。
