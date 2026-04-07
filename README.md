# u8g2-chinese-font-notes

## 依赖

1. **u8g2 子模块**（`vendor/u8g2`，与 `fonts/build_font.sh` 默认一致）  
   - 克隆时一并拉取：`git clone --recurse-submodules <本仓库 URL>`  
   - 若已克隆未带子模块：`git submodule update --init --recursive`（可选加 `--depth 1` 浅克隆子模块）
2. 自备 `wenquanyi_10pt.bdf` → `vendor/wenquanyi_10pt.bdf`（该文件在 `.gitignore` 中，不提交）
3. `cd vendor/u8g2/tools/font/bdfconv && mingw32-make`（或 `make`），得到 `bdfconv` / `bdfconv.exe`

## 新字的码点 `$XXXX` 怎么写

- `$` 后是 **Unicode 码位**的十六进制（常用 BMP：四位，如 `U+4E2D` → 写 `$4E2D`）。
- 查法任选：系统「字符映射表」、在线「某字 Unicode」、编辑器/插件显示码位。
- `main.cpp` 里字符串须 **UTF-8** 保存；码表里的字必须与源码里实际用到的字符一致（简繁不同字 → 不同码点）。

## U8g2 库与本工程字库的关系

- **`platformio.ini` 的 `lib_deps` U8g2**：固件只用它做 **显示 API**（`U8g2lib`、`setFont`、`drawUTF8` 等），不依赖其内置的 `wqy*_chinese*` 等整段中文字库来显示你的界面。
- **`src/u8g2_font_wqy13_t_notes.c`**：由 **本仓库 BDF + `bdfconv` + `notes_zh.map`** 生成，字形数据只含码表中的字。
- **`vendor/u8g2`（子模块）**：仅用于在本机 **编译 `bdfconv`**；与 PIO 拉取的 U8g2 库 **可不同版本**，只要 `tools/font/bdfconv` 能编过即可。

## 生成字库

1. 编辑 `fonts/notes_zh.map`：界面出现的每个汉字一行 `$Unicode`，保留 `32-128,`
2. 工程根目录：`bash fonts/build_font.sh`

（可选）自定义路径：`U8G2_ROOT=… WQY_BDF=… bash fonts/build_font.sh`

输出 `src/u8g2_font_wqy13_t_notes.c`，只应由本脚本生成；勿手改、勿替换为外部现成的 `.c` 字库文件。

## 编译烧录

```bash
pio run -t upload
pio device monitor
```

（若无 `pio`：`python -m platformio run -t upload`）

STM32F103C8，OLED I2C：PB6=SCL，PB7=SDA，115200。

## 改界面文案

改 `main.cpp` 里 `drawUTF8` → 新字加入 `notes_zh.map`（`$XXXX`）→ 再跑 `build_font.sh`。
