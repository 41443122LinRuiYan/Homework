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
<img width="1919" height="1079" alt="image" src="https://github.com/user-attachments/assets/50a32dee-0e72-4078-bbd0-563866aa5314" />
GPU使用量如下圖:
<img width="1918" height="1078" alt="image" src="https://github.com/user-attachments/assets/56f6c315-faf5-4ad5-839d-7375ed4d9d42" />
GPU使用率,CPU使用率，處理序記憶體如下圖:
<img width="1859" height="278" alt="image" src="https://github.com/user-attachments/assets/46a7f937-03d7-4fa4-a99e-c4708346e396" />
畫面格時間(FPS)如下圖:
<img width="1858" height="292" alt="image" src="https://github.com/user-attachments/assets/35f74c5c-352b-40a5-92c7-ee4f790d85a9" />

#### 測試與驗證
##### 測試案例
##### 小黑窗
<img width="1115" height="628" alt="image" src="https://github.com/user-attachments/assets/859781a2-755f-4226-9ab6-4b967ec6cfa3" />


##### 編譯與執行指令
```shell
$ g++ Polynomial.cpp -std=c++17 -o Polynomial.exe
$ .\Polynomial.exe
```
---
##### 結論與心得
- 此程式輸入多載運算子(``operator>>``),不可判別輸入格式為 3x^2+2x+1 ,如果需要判別此種輸入需引入函式庫``string``與``sstream``來幫助我們重新改寫輸入多載運算子。

- **Homework3** 與 **Homework2** 的功能差異並不大，相較於 **Homework2**，功能上比上一次作業多了指派、減法功能，以及新增``+``、``-``、``*``、``=``的多載運算子，能夠使程式能夠以更簡單的方式來撰寫(*例:A+B來表達多項式加法*)。
  **Homework2** 使用動態陣列（*備註:判斷容量是否足夠或重新配置搬移*），而 **Homework3** 改用環狀鏈結串列，能動態配置非零項節點，不浪費連續記憶體空間。
  可用空間串列（``av``）與 ``last`` 指標，讓多項式解構與清空時能在 $O(1)$ 時間內回收節點並重複利用，所以效能表現上相較於動態陣列，有效的減少頻繁配置與釋放記憶體的額外開銷，大幅提升記憶體管理與回收的效率。

- 在寫這些程式時，與 **Homework2** 一樣比較需要注意的地方有**乘法分配律**時，兩係數相乘會等於``0``需要跳過，還有**多載運算子輸出**部分，需要多宣告一些限制條件,才能讓輸出的多項式變得直觀一些。
  此外這個程式只能輸入整理過(*同類項合併*)後的多項式，否則輸出的多項式格式有可能跑出多筆相同次方相加的樣式。可以改寫 ``Insert()`` 或在 ``operator>>``中依指數大小插入並合併(*同類項合併*)，但就算不進行**同類項合併**經過數學運算，他們的帶入解也還是正確的。
  在撰寫這份作業時，讓我深刻體會到**迭代器（Iterator）**的設計價值。透過實作 `ChainIterator` 並重載 `++`、`*`、`->` 與 `!=` 等運算子，在撰寫 `Polynomial` 的各項運算時大幅簡化了走訪串列的寫法（例如直接以 `aHere++` 移動節點、`aHere->coef` 存取資料，以及 `while (Here != End)`），
  讓程式碼邏輯更直覺易讀的同時，隱藏鏈結串列的指標操作細節。

- *多項式格式有可能跑出多筆相同次方相加的形式例圖如下*
<img width="1914" height="1076" alt="image" src="https://github.com/user-attachments/assets/17388f11-a2ec-4a71-839a-ff5e8b83ac30" />



#### 開發報告
### 1. 節點類別：`template <class T> class ChainNode`
用來存多項式裡每一項的資料，每個節點包含三個成員：
* `T coef` ：存係數（用模板 `T` 這樣整數或 `double` 小數都能用）。
* `int exp` ：存指數（*備註：數學定義上多項式的指數不能是小數，所以直接限定為 `int` *）。
* `ChainNode<T>* link` ：指向下一個節點的指標。
* 因為這三個成員都設成 `private` ，所以用 `friend` 開放給 `Chain` 、 `ChainIterator` 、 `Polynomial` 跟 `operator<<` 直接讀取，寫起來比較方便。

---

### 2. 環狀鏈結串列與記憶體回收：`template <class T> class Chain`
負責管理帶有標頭節點（Header Node）的環狀串列，並實作課本 4-30 頁的 **Available Lists（加分項）**。
* **指標設計**：
  * `header` ：標頭節點，本身不存多項式資料。建構時會先跟 `GetNode()` 要一個位址，並把 `header->link` 指回自己，形成空的環狀串列。
  * `last` ：永遠指向串列的最後一個節點（空串列時就指著 `header` ）。有這個指標，每次 `Insert()` 新增項次時就能直接接在 `last` 後面再更新 `last` ，不用每次都從頭跑到尾，時間複雜度只要 $O(1)$ 。
  * `static ChainNode<T>* av` ：回收桶的頭指標。因為要讓所有 `Chain` 物件共用同一條回收串列，所以必須宣告成 `static` （並在類別外面初始化為 `nullptr` ）。
* **節點取得與 $O(1)$ 回收機制**：
  * **`GetNode()`**：要新節點時先看 `av` 裡面有沒有之前回收的節點，有的話直接從 `av` 前端拿來用（ `av = av->link` ）；只有 `av` 是空的時候才用 `new` 跟系統要新記憶體。
  * **`Delete()` 與 `~Chain()`**：
    * `Delete()` 會保留 `header` 繼續用（清空串列變回空環狀），把整串資料節點的頭尾直接接進 `av` 。
    * `~Chain()` 在物件結束時直接把整條環狀串列接進 `av` 回收。因為有 `last` 指標，不需要用迴圈一顆一顆釋放，直接把頭尾指標接上就能在 $O(1)$ 時間內整串回收。
* **`Begin()` 與 `End()`**：分別回傳 `header->link` （第一筆資料）與 `header` （當作走訪一圈的終點）。

---

### 3. 迭代器類別：`template <class T> class ChainIterator`
參考課本 4-22 頁實作，用來把底層指標的移動包起來，讓外面寫 `Polynomial` 時不用一直碰 `link` 指標：
* **`*`（反參照運算子）與 `->`（箭頭運算子）**： `*it` 直接回傳節點資料本體（ `ChainNode<T>&` ）； `it->` 回傳節點位址，讓外面可以直接用 `it->coef` 和 `it->exp` 抓係數跟指數。
* **`++`（前置與後置遞增）**：把內部的 `current` 指標往下一格移動（ `current = current->link` ）。（*備註：後置遞增 `operator++(int)` 括號裡的 `int` 是 C++ 語法的啞元參數，專門用來讓編譯器區分前置跟後置而已。*）
* **`!=` 與 `==`**：用來比較兩個迭代器指的位址一不一樣，方便在迴圈裡用 `while (Here != End)` 判斷是不是走完一圈了。

---

### 4. 多項式類別：`template <class T> class Polynomial`
把 `Chain<T> poly` 包在裡面，實作多項式的各種功能（*備註：在樣板裡面宣告迭代器時，前面一定要加 `typename` ，不然編譯會過不了*）：
* **複製建構子與指派運算子（ `=` ）**：
  * **複製建構子**：一項一項把 `b` 複製過來（拷貝），避免兩個多項式共用同一條串列指標，導致程式結束重複解構當機。
  * **指派運算子 `=`**：先用 `if (this != &b)` 檢查是不是自己指派給自己（防止 `C = C` 把自己清空），接著呼叫 `poly.Delete()` 把原本的節點丟回 `av` 回收，再逐項複製 `b` 。
* **加（ `+` ）、減（ `-` ）、乘（ `*` ）運算子**：
  * **加法與減法**：用 `aHere` 和 `bHere` 兩個迭代器同步往下走，指數較大的先放進結果 `c` ；指數一樣就把係數相加或相減，**計算結果不等於 `0` 才存入**。減法在處理 `b` 剩下的項次時，記得把係數變號（ `-(bHere->coef)` ）。
  * **乘法**：用兩層 `while` 迴圈做分配律，係數相乘（不為 `0` 才存）、指數相加，每乘完一輪存進暫存多項式 `temp` ，再用前面寫好的 `c = c + temp` 合併同類項。
* **`Evaluate(T x)`（代入求值）**：走訪每一項，用 `pow(x, Here->exp)` 算出次方再乘上係數累加起來。
* **輸入（ `>>` ）與輸出（ `<<` ）**：
  * **`>>`**：先清空原本的串列，讀入項數 $n$ 後依序讀取係數與指數，如果係數是 `0` 就直接跳過不存入。
  * **`<<`**：如果 `Here == End` 代表是空串列（零多項式），直接印 `0` ；走訪時用布林值 `first` 判斷前面有沒有印過東西來決定正負號連接，用 `abs()` 去掉多餘負號，並針對指數大於 `0` （ `x^exp` ）、等於 `0` （只印數字）與小於 `0` （ `/x^|exp|` ）切換不同輸出格式。
