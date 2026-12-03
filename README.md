# WordSnake v0.4 — C++17 / SDL3 原型

臺大電機物件導向遊戲專題。Wordle 是目標，貪吃蛇是輸入與生存機制。

## 下載與編譯

本儲存庫提供原始碼，下載者需有支援 C++17 的編譯器及 SDL3 3.2 以上開發環境（含標頭與連結函式庫）。使用 CMake 建置時，另需 CMake 3.16 以上；也可使用下方的 Code::Blocks 專案。

在 GitHub 點選 **Code → Download ZIP**，解壓縮後在包含 CMakeLists.txt 的資料夾開啟終端機：

```sh
cmake -S . -B build-game
cmake --build build-game --config Release
```

執行位置依建置工具而定：

- Windows / Visual Studio：`./build-game/Release/WordSnake.exe`
- Windows / MinGW：`./build-game/WordSnake.exe`
- Linux / macOS（單一組態建置）：`./build-game/WordSnake`

Windows 使用動態連結時，SDL3.dll 及其相依 DLL 必須可由系統載入（例如已在 PATH 上）。本儲存庫不附第三方 DLL、編譯器或預先編譯的執行檔。CMake 會自動將 assets 複製到執行檔旁；內建字典已編譯進程式，assets/extra_words.txt 可追加五字母猜測字。

若找不到 SDL3，配置時指定 `-DSDL3_DIR="你的SDL3安裝路徑/lib/cmake/SDL3"`，使其指向含 SDL3Config.cmake 的目錄。使用 MinGW 時可加上 `-G "MinGW Makefiles"`；編譯器須與 SDL3 套件相容。

## 快速開始（Windows / Code::Blocks）

1. 解壓縮整個 WordSnake 資料夾，再開啟 WordSnake.cbp；不要只開啟 main.cpp。
2. 預設專案使用 GNU GCC，SDL3 路徑是 C:/msys64/ucrt64/include 與 C:/msys64/ucrt64/lib。
   這是依照先前使用的 MSYS2 UCRT64 GCC 預設；不是已確認的 SDL3 安裝位置。
3. 在 Settings > Compiler > Toolchain executables 確認 Code::Blocks 使用與 SDL3 相容的 64 位元編譯工具鏈。
   若使用 UCRT64，編譯器安裝目錄是 C:/msys64/ucrt64，C++ 編譯器是 g++.exe。
4. 若 SDL3 放在其他資料夾，進入 Project > Build options，選最上層 WordSnake：
   - Search directories > Compiler：改成包含 SDL3/SDL.h 的 include 資料夾。
   - Search directories > Linker：改成包含 libSDL3.dll.a（或相容的 SDL3 函式庫）的 lib 資料夾。
   - Linker settings：確認 SDL3 已列入連結函式庫。
5. 確認 SDL3.dll 在 Windows PATH 上，或把相容版本的 SDL3.dll 放在 bin/Debug/WordSnake.exe 旁。
   如果使用 Release，放在 bin/Release/WordSnake.exe 旁。
6. 按 F9 (Build and run)。需要 SDL 3.2 以上。

錯誤排除：
* SDL3/SDL.h: No such file or directory：編譯器 include 路徑錯誤。
* cannot find -lSDL3：連結器 lib 路徑不正確，或開發版函式庫未安裝。
* SDL3.dll was not found：DLL 未在 PATH 或 exe 所在資料夾。
* undefined reference：確認連結 SDL3，且不要混用 MSVC 與 MinGW 的函式庫。

## 玩法

* 主選單按 1 / 2 / 3 選擇 Easy / Medium / Hard。
* 方向鍵或 WASD 移動，P 暫停，Esc 回主選單（在選單按 Esc 退出）。
* 初始 3 格長、20×20 地圖、6 格/秒。
* 地圖顯示 12 個不同字母、一個青色 @ 刷新道具及一個紫色 U 撤回道具。吃字母就長一格且補入新字母。
* 吃 @（刷新道具，本版沒有獨立 Clear 道具）會刷新未收集字母與刷新道具的位置，並增加一格蛇身；原有 U 道具保留。
* 吃紫色 U：刪除收集欄最後一個字母，並增加一格蛇身、不增加速度、不影響已提交的 Wordle 歷史。收集欄空時仍會增加一格蛇身。使用後會補入一個 U。
* 吃到任何字母或道具後，所有新生成物件均避開以該格為中心的 5×5 方形區域（x、y 各差不超過 2 格）。已存在的物件不受影響；若沒有合法空格，等待後續補充。
* 收集第 5 個字母的當下自動提交並清空收集欄，不需要 Enter。未猜中時繼續移動；可在收滿前吃 U 修改本次猜測。
* 合法猜測出現綠（位置正確）、黃（位置不對）、灰（不在答案或重複超量）；猜中即勝。
* 地圖上的字母依全部合法猜測的歷史變色：綠色表示曾在正確位置，黃色表示在答案中但位置不對，灰色表示未匹配，淺色表示尚未猜過。提示優先順序為綠 > 黃 > 灰，避免重複字母的灰色或後來的黃色覆蓋較強提示；新生成及現有字母都適用。綠色不代表此字母放在任何位置都正確。新局重設提示。
* 非法單字沒有提示，清空收集欄並觸發懲罰一次。Easy +3 待成長格；Medium +0.5 格/秒；Hard 兩者都有。
* 額外成長在後續步進逐格完成；速度暫定上限 18 格/秒。
* 取消六次限制，猜測後不縮短蛇身。撞牆或蛇身即死亡。
* PgUp/PgDn 瀏覽舊猜測紀錄。沒有可選擇放棄字母的按鍵，避免跳過非法單字懲罰。

## 物件導向架構

| 類別 | 職責 |
|---|---|
| Game | SDL 初始化、事件與固定時間步進、資源釋放 |
| GameSession | 遊戲狀態、碰撞及提交的協調；不依賴 SDL |
| Snake | 蛇身、方向、待成長量與速度 |
| Board | 地圖內道具、隨機生成、刷新、碰撞前查詢 |
| Item | 抽象基底類別，透過虛擬函式產生收集效果 |
| LetterTile / RefreshItem / UndoItem | 字母、刷新與撤回的不同效果 |
| DifficultyStrategy | 抽象難度策略 |
| EasyMode / MediumMode / HardMode | 三套懲罰行為 |
| Dictionary | 合法字典及答案選擇 |
| WordleEngine | 雙階段綠黃灰判定、無上限猜測歷史 |
| Renderer | 只讀取 GameSession 狀態，繪製 SDL 畫面 |

推薦閱讀順序：Types.h → Snake → Item / Board → Dictionary / WordleEngine →
DifficultyStrategy → GameSession → Game / Renderer。

設計重點：封裝 (private)、組合 (GameSession 持有 Snake 與 Board 等)、
繼承與動態多型 (Item、DifficultyStrategy)、unique_ptr 管理多型物件生命週期。

## 獨立測試

不必安裝 SDL3，也可以用 C++17 執行核心測試：

```sh
g++ -std=c++17 -Wall -Wextra -Iinclude src/Snake.cpp src/Board.cpp src/Dictionary.cpp src/WordleEngine.cpp src/GameSession.cpp tests/CoreTests.cpp -o CoreTests
./CoreTests
```

Windows PowerShell 執行檔為 CoreTests.exe，使用 .\CoreTests.exe。
也可用 CMake：

```sh
cmake -S . -B build -DBUILD_GAME=OFF
cmake --build build
ctest --test-dir build --output-on-failure -C Debug
```

完整 SDL3 遊戲（CMake 替代方式）：

```sh
cmake -S . -B build-game
cmake --build build-game --config Debug
```

如果 CMake 找不到 SDL3，設定 SDL3_DIR 指向 SDL3Config.cmake 所在資料夾。

## 原型限制與後續工作

* 這個版本不需 SDL_ttf 或圖檔，但先使用 SDL_RenderDebugText 畫 ASCII 字型。
  SDL 官方說明：https://wiki.libsdl.org/SDL3/SDL_RenderDebugText
* 合法猜測包括五字母名詞複數及動詞第三人稱單數，例如 BOOKS、BIRDS、PLAYS、READS、BOXES、FIXES、TRIES，以及 TEETH、GEESE、WOMEN 等不規則複數。另在 include/GuessInflections.inc 明確維護常用變化形，補入 BLOGS、VLOGS、MEMES。使用明確字表判斷，不會將任何字串加 S 都當成單字。仍限定五字母，因此 CATS（4 字母）、APPLES（6 字母）不接受。答案池維持原有常見單字。
* 猜測字典新增 [dwyl/english-words](https://github.com/dwyl/english-words) 的 15,921 個五字母 ASCII 字彙，編譯於 include/GuessWords.inc，不受啟動目錄影響。保留原有字彙與常見答案池；不是官方 Wordle 字典，也無法保證涵蓋所有英文字。可在 assets/extra_words.txt 追加合法單字（大寫、小寫均可）；優先讀取執行檔旁的 assets，也讀取工作目錄的補充清單。來源與授權見 assets/WORD_LIST_SOURCE.md 和 WORD_LIST_LICENSE.txt。
* 隨機生成不保證指定字母立即出現，也不保證道具物理可達；後續可改善生成功能、難度平衡、字型、音效。
* 核心測試已與 SDL3 分離，涵蓋自動提交、非法字懲罰、兩種道具成長、重複字母與歷史提示優先順序。圖形版仍建議實際遊玩確認操作手感。
