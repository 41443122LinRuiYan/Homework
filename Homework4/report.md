### 41443122 林睿彥
作業三

#### 解題說明
<img width="383" height="655" alt="image" src="https://github.com/user-attachments/assets/5d1bdecd-d5d7-4b07-bd89-f91bedf97981" />

1. 使用本節的表示法，實作一個完整的鏈結串列系統來對稀疏矩陣（sparse matrices）進行算術運算。你必須包含練習 6（Exercise 6）中列出的所有函式。
2. 當運算僅限於加法、減法和乘法時，可以得到一種更簡單且更有效率的稀疏矩陣表示法。現在，節點（nodes）包含以下資料成員：rowLink、colLink、row、col 和 value。每個非零項（nonzero term）都由一個節點表示。這些節點彼此連結，形成兩個環狀串列（circular lists）。第一個串列稱為列串列（row list），是依「列」連結節點，且在每一列內部依「行」排序連結，此連結是透過 right 資料成員完成。第二個串列稱為行串列（column list），是透過 down 資料成員連結節點；在這個串列中，節點依「行」連結，且在每一行內部依「列」排序連結。這兩個串列共用一個共同的表頭節點（header node）。此外，還會加入一個節點用來儲存矩陣的維度（dimensions）。請針對圖 4.25（Figure 4.25）的矩陣，畫出以此表示法呈現的結果。

##### 解題策略:
1. 製作稀疏矩陣節點類別 **MatrixNode**。
2. 製作稀疏矩陣類別 **Matrix**。
3. 製作解構子 **~Matrix()** 需所有節點歸還至可用空間串列(av)。
4. 製作複製建構子 **Matrix(const Matrix& a)**。
5. 撰寫私有函式 **Copy(const Matrix& a)** 運用到複製建構子的撰寫。
6. 撰寫 **operator=(const Matrix& b)**。
7. 撰寫加減法多載運算子時，因邏輯相似，所以可以合併程式碼，得函式 **AddorSub(const Matrix& b, int sign)const;**。
8. 剩下的多載運算子製作順序區別不大。
---
#### 程式實作
以下為主要程式碼:
<details>
<summary>點擊展開查看完整程式碼 (Matrix.cpp)</summary>

```cpp

```

</details>

#### 效能分析

| 函式名稱 | 時間複雜度  | 空間複雜度 | 原因說明 |
| --- | --- | --- | --- |
| operator>>（輸入） | $O(p + t)$ | $O(p)$ | 配置 head[p] 陣列與 $p$ 個表頭節點耗時 $O(p)$；逐一讀入並插入 $t$ 個非零節點耗時 $O(t)$。若計入結果矩陣本身儲存空間則為 $O(p + t)$。 |
| operator<<（輸出） | $O(m \cdot n)$ | $O(1)$ | 實作中會將包含 0 的完整二維矩陣逐格印出，雙層迴圈固定跑 $m \times n$ 次；只需數個指標變數。 | 
| Copy /複製建構子 | $O(p + t)$ | $O(p + t)$ | 走訪原矩陣的所有表頭節點 $O(p)$ 與非零節點 $O(t)$，並建立一份獨立的深度複製（暫存 head[p] 陣列為 $O(p)$）。|
| operator=（指派） | $O(p_{old} + t_{old} + p_b + t_b)$ | $O(p_b + t_b)$ | 先呼叫解構子回收舊節點 $O(p_{old} + t_{old})$，再執行 Copy(b) 耗時 $O(p_b + t_b)$。 |
| ~Matrix（解構） | $O(p)$ | $O(1)$ | 利用環狀串列特性，直接將每一列整串接至可用空間串列 av 的前端，不需逐一走訪非零節點，僅需走訪 $p$ 個表頭節點。 |
| operator+ / operator-(AddorSub) | $O(p + t_a + t_b)$ | $O(p + t_c)$ | 逐列進行雙指標合併，每個非零節點最多只被造訪一次；建立結果矩陣需配置 $O(p)$ 表頭與最多 $t_a + t_b$ 個節點。 |
| operator* | $O(q \cdot t_a + m \cdot t_b + m \cdot q)$  | $O(\max(m, q) + t_c)$ | 外層迴圈固定走訪 $A$ 的 $m$ 列與 $B$ 的 $q$ 行，每次內積同時掃描 $A$ 的該列與 $B$ 的該行，對非零元素進行配對相乘。 |
| Transpose(轉置) | $O(p + t)$  | $O(p + t)$ | 沿著原本的行串列（down）逐行往下走訪，順序剛好對應轉置矩陣的列串列，不需額外排序，僅需線性時間 $O(p + t)$。 |

---
#### 效能量測
取用下圖執行結果的量測:
<img width="1115" height="628" alt="image" src="https://github.com/user-attachments/assets/7ae9e5e7-e821-4478-bce3-63e247d96173" />
GPU使用量如下圖:
<img width="1411" height="1075" alt="image" src="https://github.com/user-attachments/assets/2732732f-a96b-427b-858f-796acdcda3ba" />
GPU使用率,CPU使用率，處理序記憶體如下圖:
<img width="1867" height="283" alt="image" src="https://github.com/user-attachments/assets/f2f3e5a6-c2de-4cd3-8d08-7ede194af11c" />
畫面格時間(FPS)如下圖:
<img width="1864" height="274" alt="image" src="https://github.com/user-attachments/assets/b054a83f-52c7-45dd-af8f-8654e07c3fe0" />

#### 測試與驗證
##### 測試案例
##### 小黑窗
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/8f9f566a-33b8-42a9-9e3b-a626041ff8ed" />



##### 編譯與執行指令
```shell
g++ Matrix.cpp -std=c++17 -o Matrix.exe
.\Matrix.exe
```
---
##### 結論與心得

#### 開發報告
### 1.結構 Triple：
```cpp
struct Triple { int row, col, value; };
```
- **非零元素節點** ：紀錄該元素的列索引（ `row `）、行索引（ `col `）與數值（ `value `）。
- **總標頭節點**（ `headnode `）：借用  `Triple ` 欄位分別紀錄矩陣的總列數、總行數與非零項總數。
---

### 2.節點類別 MatrixNode:
- **指標成員** ： `MatrixNode *down, *right;` 分別串聯同一行（垂直方向）與同一列（水平方向）的節點。
- **節點類型旗標** ： `bool head;` 用以區分表頭節點（ `true `）與資料節點／總表頭節點（ `false `）。
- **匿名聯合**（`union`）：節省記憶體空間，使同一塊記憶體依用途切換：
  1.`MatrixNode* next;`：表頭節點用來將所有列/行表頭串成環狀串列（建構矩陣時，暫時借用為該行最後一個節點的指標）。
  2.`Triple triple;`：元素節點或總標頭節點用來存放結構`Triple`的資料。
---

### 3.矩陣類別 Matrix:
- `static MatrixNode* av;`：靜態可用空間串列指標，統一管理所有已釋放的節點。
- `MatrixNode* headnode;`：指向該矩陣的總標頭節點。
- 輔助函式 `Copy(const Matrix& a)` 與 `AddorSub(const Matrix& b, int sign) const`。
---

### 4. 建構子與解構子: 
- 預設建構子 `Matrix()`：將 `headnode` 初始化為 `nullptr`，避免未讀取資料前即觸發解構導致存取無效指標。
- 解構子 `~Matrix()`：
- 利用環狀列串列特性，將 `headnode` 與每一列整串透過 `right` 欄位接回靜態 `av` 串列前端。
- 不需逐一走訪每個非零元素，僅需走訪表頭節點即可完成整張矩陣的節點歸還，最後將 `headnode` 設為 `0`。
---
### 5. 建構子與解構子: 

