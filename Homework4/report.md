### 41443122 林睿彥
作業四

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
﻿#include <cstdlib>
#include <algorithm>
#include <iostream>
using namespace std;

struct Triple { int row, col, value; };
class Matrix;//向前宣告
class MatrixNode {
	friend class Matrix;
	friend istream& operator>>(istream&, Matrix&);//input多載運算子
	friend ostream& operator<<(ostream&, const Matrix&);//output多載運算子
private:
	MatrixNode *down, *right;
	bool head;
	union {
		MatrixNode* next;
		Triple triple;
	};
	MatrixNode(bool, Triple*);
};

MatrixNode::MatrixNode(bool b, Triple* t) 
{
	head = b;
	if (b) { right = down = next = this; }//列/行的標頭節點
	else triple = *t;// 標頭節點串列的元素節點或標頭節點
}




class Matrix {
	friend istream& operator>>(istream&, Matrix&);//input多載運算子
	friend ostream& operator<<(ostream&, const Matrix&);//output多載運算子
private:
	static MatrixNode* av;
	MatrixNode* headnode;
	void Copy(const Matrix& a);
	Matrix AddorSub(const Matrix& b, int sign)const;
public:
	Matrix():headnode(nullptr) {}//預設建構子
	Matrix(const Matrix& a);//複製建構子
	Matrix& operator=(const Matrix& b);
	Matrix operator+(const Matrix& b) const;
	Matrix operator-(const Matrix& b) const;
	Matrix operator*(const Matrix& b) const;
	Matrix Transpose() const;
	~Matrix();
};

MatrixNode* Matrix::av = nullptr;
Matrix::~Matrix() {
//回傳所有節點至av串列。這個串列是由right欄位鏈結起來的鏈。
//av 靜態變數是一個指向av串列第一個節點變數。
	if (!headnode) return;
	MatrixNode* x = headnode->right;
	headnode->right = av; 
	av = headnode;//回傳headnode
	while (x != headnode) {//一列一列清除
		MatrixNode* y = x->right;
		x->right = av;
		av = y;
		x = x->next;//指到下一列
	}
	headnode = 0;
}
void Matrix::Copy(const Matrix& b) {
	if (!b.headnode) {
		headnode = nullptr;
		return;
	}

	Triple s = b.headnode->triple;
	int p = max(s.row, s.col);

	//建立總標頭節點
	headnode = new MatrixNode(false, &s);
	if (p == 0) {
		headnode->right = headnode;
		return;
	}
	//建立所有列或行的標頭節點
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) {
		head[i] = new MatrixNode(true, nullptr);
	}

	//逐列走訪b,將每個非零節點複製並同時串進列串列與行串列
	int currentRow = 0;
	MatrixNode* last = head[0];
	MatrixNode* bRowHead = b.headnode->right;

	while (bRowHead != b.headnode) {
		MatrixNode* bCurr = bRowHead->right;
		while (bCurr != bRowHead) {
			Triple t = bCurr->triple;
			if (t.row > currentRow) {
				last->right = head[currentRow];
				currentRow = t.row;
				last = head[currentRow];
			}
			//建立新節點，並串進目前這一列與對應的行
			last = last->right = new MatrixNode(false, &t);
			head[t.col]->next = head[t.col]->next->down = last;

			bCurr = bCurr->right;
		}
		bRowHead = bRowHead->next;
	}

	// 關掉最後一列、所有行串列，並把表頭節點串成環狀
	last->right = head[currentRow];
	for (int i = 0; i < s.col; i++) {
		head[i]->next->down = head[i];
	}
	for (int i = 0; i < p - 1; i++) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = headnode;
	headnode->right = head[0];

	delete[] head;
}
Matrix::Matrix(const Matrix& a) :headnode(nullptr) {
	Copy(a);
}
Matrix Matrix::AddorSub(const Matrix& b, int sign)const {// 把加減法共用邏輯寫一起 AddOrSub（sign = 1 為加，-1 為減）
	Matrix res;
	if (!headnode || !b.headnode) return res;
	if (headnode->triple.row != b.headnode->triple.row || headnode->triple.col != b.headnode->triple.col) {
		throw"陣列大小不符\n";
	}

	int rows = headnode->triple.row, cols = headnode->triple.col;
	int p = max(rows, cols);
	Triple dim = { rows,cols,0 };
	res.headnode = new MatrixNode(false, &dim);
	if (p == 0) { res.headnode->right = res.headnode; return res;}

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, nullptr);

	int total = 0;
	MatrixNode* aRow = headnode->right, * bRow = b.headnode->right;

	for (int r = 0; r < rows; r++) {
		MatrixNode* last = head[r];// 結果矩陣的第 r 列目前的最後一個節點
		MatrixNode* a = aRow->right, * b = bRow->right;

		//只要 a 或 b 還有東西就繼續跑(不用分三個while 迴圈)
		while (a != aRow || b != bRow) {
			int col, val;
			//把已經走完的行號當作cols(比aCol或bCol都大)
			int aCol = (a != aRow) ? a->triple.col : cols;
			int bCol = (b != bRow) ? b->triple.col : cols;

			if (aCol < bCol) {//如果A矩陣行小於B矩陣
				col = aCol;
				val = a->triple.value;
				a = a->right;
			}
			else if (aCol > bCol) {//如果A矩陣行小於B矩陣
				col = bCol;
				val = sign * b->triple.value;
				b = b->right;
			}
			else {//如果位置都一樣
				col = aCol;
				val = a->triple.value + sign * b->triple.value;
				a = a->right;
				b = b->right;
			}

			if (val != 0) {//如果為非零元素
				Triple t = { r,col,val };
				last = last->right = new MatrixNode(false, &t);
				/*
				1.建出新節點。

				2.讓目前第 r 列的最後一個節點 last->right 指向這個新節點。

				3.更新 last 指向這個新節點。
				*/
				head[col]->next = head[col]->next->down = last;
				total++;//累計實際新增了幾個非零項。
			}
		}
		//把 last->right 接回 head[r]，形成環狀列串列。
		last->right = head[r];
		//移動到下一列的表頭。
		aRow = aRow->next;
		bRow = bRow->next;
	}
	//關閉所有行串列，並把表頭節點串成環狀
	for (int i = 0; i < cols; i++) head[i]->next->down = head[i];
	for (int i = 0; i < p - 1; i++) head[i]->next = head[i + 1];
	head[p - 1]->next = res.headnode;
	res.headnode->right = head[0];
	res.headnode->triple.value = total;//更新總非零項數

	delete[] head;
	return res;
}

// (i) 稀疏矩陣轉置：建立並回傳 *this 的轉置矩陣
Matrix Matrix::Transpose() const {
	Matrix res;
	if (!headnode) return res;

	// 1. 轉置後維度互換：原本的 rows 變 cols，cols 變 rows，非零項數不變
	Triple s = { headnode->triple.col, headnode->triple.row, headnode->triple.value };
	int p = max(s.row, s.col);

	res.headnode = new MatrixNode(false, &s);
	if (p == 0) {
		res.headnode->right = res.headnode;
		return res;
	}

	// 2. 建立所有列/行的表頭節點
	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) {
		head[i] = new MatrixNode(true, nullptr);
	}

	// 3. 逐「行」走訪 *this（利用原本的 down 指標），就能直接依序建立 res 的每一「列」
	MatrixNode* aColHead = headnode->right;
	for (int c = 0; c < headnode->triple.col; c++) {
		MatrixNode* last = head[c]; // res 的第 c 列（即原本的第 c 行）目前的最後一個節點
		MatrixNode* aCurr = aColHead->down;

		while (aCurr != aColHead) {
			// 行列互換：(row, col, value) -> (col, row, value)
			Triple t = { aCurr->triple.col, aCurr->triple.row, aCurr->triple.value };

			// 建立新節點，同時串進 res 的列串列與行串列
			last = last->right = new MatrixNode(false, &t);
			head[t.col]->next = head[t.col]->next->down = last;

			aCurr = aCurr->down;
		}

		last->right = head[c];     // 關閉 res 的第 c 列
		aColHead = aColHead->next; // 移到 *this 的下一行表頭
	}

	// 4. 關閉所有行串列，並把表頭節點串成環狀
	for (int i = 0; i < s.col; i++) {
		head[i]->next->down = head[i];
	}
	for (int i = 0; i < p - 1; i++) {
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = res.headnode;
	res.headnode->right = head[0];

	delete[] head;
	return res;
}

istream& operator>>(istream& is, Matrix& matrix){//讀入一個矩陣並且建立它的鍊結表示法
	Triple s;
	is >> s.row >> s.col >> s.value;//矩陣維度
	int p = max(s.row, s.col);//建立標頭節點串列的標頭節點
	matrix.headnode = new MatrixNode(false, &s);
	if (p == 0) { matrix.headnode->right = matrix.headnode; return is;}//至少有一個行或列
	MatrixNode** head = new MatrixNode * [p];

	for (int i = 0; i < p; i++) {
		head[i] = new MatrixNode(true, nullptr);
	}
	int currentRow = 0;
	MatrixNode* last = head[0];//目前這一列的最後一個節點
	
	for (int i = 0; i < s.value; i++) {
		Triple t;
		is >> t.row >> t.col >> t.value;
		if (t.row > currentRow) {//關閉目前的列
			last->right = head[currentRow];
			currentRow = t.row;
			last = head[currentRow];
		}//結束if
		last = last->right = new MatrixNode(false, &t);//鏈結一個新的節點到目前的列
		head[t.col]->next = head[t.col]->next->down = last;//鏈結到行串列
	}//結束 for 迴圈
	last->right = head[currentRow];//關掉最後一列
	for (int i = 0; i < s.col; i++) {
		head[i]->next->down = head[i];//關掉所有的行串列
	}

	for (int i = 0; i < p - 1; i++) {//把標頭節點鏈結在一起
		head[i]->next = head[i + 1];
	}
	head[p - 1]->next = matrix.headnode;
	matrix.headnode->right = head[0];
	delete[] head;
	return is;
}

ostream& operator<<(ostream& os, const Matrix& m) {
	if (!m.headnode) {
		os << "(空稀疏矩陣)\n";
		return os;
	}

	int rows = m.headnode->triple.row;
	int cols = m.headnode->triple.col;

	// 指向第 0 列的表頭節點
	MatrixNode* rowHead = m.headnode->right;

	for (int r = 0; r < rows; r++) {
		// 指向這一列的第一個非零元素（若該列全為 0，curr 會等於 rowHead）
		MatrixNode* curr = (rowHead != m.headnode) ? rowHead->right : rowHead;
		for (int c = 0; c < cols; c++) {
			// 如果還沒走回表頭，且這個節點的行數剛好等於 c，就印出它的值並往右移一格
			if (curr != rowHead && curr->triple.col == c) {
				os << "\t" << curr->triple.value;
				curr = curr->right;
			}
			else {
				// 否則代表這個位置是 0
				os << "\t" << 0;
			}
		}
		os << "\n";

		// 移動到下一列的表頭節點
		if (rowHead != m.headnode) {
			rowHead = rowHead->next;
		}
	}

	return os;
}

Matrix& Matrix::operator=(const Matrix& b) {
	if (this == &b) return *this;//防止自我指派(a=a)
	this->~Matrix();//清空*this 原本有的舊節點;
	Copy(b);
	return *this;
}

//加法直接呼叫 sign = 1
Matrix Matrix::operator+(const Matrix& b) const {
	return AddorSub(b, 1);
}

//減法直接呼叫 sign = -1
Matrix Matrix::operator-(const Matrix& b) const {
	return AddorSub(b, -1);
}

//稀疏矩陣乘法：前列後行做內積
Matrix Matrix::operator*(const Matrix& b) const {
	Matrix res;

	//空矩陣與維度檢查：A 的行數 (col) 必須等於 B 的列數 (row)
	if (!headnode || !b.headnode) return res;
	int aRows = headnode->triple.row;
	int aCols = headnode->triple.col;
	int bRows = b.headnode->triple.row;
	int bCols = b.headnode->triple.col;

	if (aCols != bRows) {
		throw "矩陣維度不符，無法相乘\n";
	}

	//初始化結果矩陣 res（維度為 aRows x bCols）
	int p = max(aRows, bCols);
	Triple dim = { aRows, bCols, 0 };
	res.headnode = new MatrixNode(false, &dim);
	if (p == 0) {
		res.headnode->right = res.headnode;
		return res;
	}

	MatrixNode** head = new MatrixNode * [p];
	for (int i = 0; i < p; i++) head[i] = new MatrixNode(true, nullptr);

	int total = 0;
	MatrixNode* aRow = headnode->right;

	//逐列走訪 A 的第 r 列
	for (int r = 0; r < aRows; r++) {
		MatrixNode* last = head[r];
		MatrixNode* bCol = b.headnode->right; // 注意：B 的表頭串列同時也是「行」表頭

		//逐行走訪 B 的第 c 行
		for (int c = 0; c < bCols; c++) {
			int sum = 0;
			MatrixNode* aCurr = aRow->right; // A 第 r 列往右走
			MatrixNode* bCurr = bCol->down;  // B 第 c 行往下走

			//找 aCurr->col == bCurr->row 的項目相乘累加
			while (aCurr != aRow && bCurr != bCol) {
				if (aCurr->triple.col < bCurr->triple.row) {
					aCurr = aCurr->right;
				}
				else if (aCurr->triple.col > bCurr->triple.row) {
					bCurr = bCurr->down;
				}
				else {
					sum += aCurr->triple.value * bCurr->triple.value;
					aCurr = aCurr->right;
					bCurr = bCurr->down;
				}
			}

			// 如果累加結果不為 0，才建立節點串進 res
			if (sum != 0) {
				Triple t = { r, c, sum };
				last = last->right = new MatrixNode(false, &t);
				head[c]->next = head[c]->next->down = last;
				total++;
			}

			bCol = bCol->next; // 移到 B 的下一行表頭
		}

		last->right = head[r]; // 關閉 res 的第 r 列
		aRow = aRow->next;     // 移到 A 的下一列表頭
	}

	// 關閉所有行串列，串接表頭環，更新總非零項數
	for (int i = 0; i < bCols; i++) head[i]->next->down = head[i];
	for (int i = 0; i < p - 1; i++) head[i]->next = head[i + 1];
	head[p - 1]->next = res.headnode;
	res.headnode->right = head[0];
	res.headnode->triple.value = total;

	delete[] head;
	return res;
}

int main(void) {
	Matrix A, B, C;
	int choice;
	cout << "\n========= 稀疏矩陣測試 =========\n";
	cout << "1. 輸入矩陣 A (operator>>)\n";
	cout << "2. 輸入矩陣 B (operator>>)\n";
	cout << "3. 輸出矩陣 A 與 B (operator<<)\n";
	cout << "4. 測試加法: C = A + B\n";
	cout << "5. 測試減法: C = A - B\n";
	cout << "6. 測試乘法: C = A * B\n";
	cout << "7. 測試轉置: C = A.Transpose()\n";
	cout << "8. 測試複製建構子: Matrix D(A)\n";
	cout << "9. 測試指派運算子: B = A\n";
	cout << "0. 結束程式\n";
	cout << "====================================\n";
	while (true) {
		cout << "請輸入選項: ";
		if (!(cin >> choice)) break;

		if (choice == 0) {
			cout << "程式結束。\n";
			break;
		}

		try {
			switch (choice) {
			case 1:
				cout << "請輸入矩陣 A (格式: 列數 行數 非零項數，接著每行輸入 row col val):\n";
				cin >> A;
				cout << "矩陣 A 讀取完成：\n" << A;
				break;

			case 2:
				cout << "請輸入矩陣 B (格式: 列數 行數 非零項數，接著每行輸入 row col val):\n";
				cin >> B;
				cout << "矩陣 B 讀取完成：\n" << B;
				break;

			case 3:
				cout << "--- 矩陣 A ---\n" << A;
				cout << "--- 矩陣 B ---\n" << B;
				break;

			case 4:
				C = A + B;
				cout << "--- A + B 的結果 ---\n" << C;
				break;

			case 5:
				C = A - B;
				cout << "--- A - B 的結果 ---\n" << C;
				break;

			case 6:
				C = A * B;
				cout << "--- A * B 的結果 ---\n" << C;
				break;

			case 7:
				C = A.Transpose();
				cout << "--- A 的轉置矩陣 ---\n" << C;
				break;

			case 8: {
				Matrix D(A); // 呼叫複製建構子
				cout << "--- 複製建構 Matrix D(A) ---\n" << D;
				break;
			}

			case 9:
				B = A; // 呼叫指派運算子
				cout << "已執行 B = A，現在的 B 為：\n" << B;
				break;

			default:
				cout << "無效的選項，請重新輸入！\n";
				break;
			}
		}
		catch (const char* msg) {
			cout << "發生錯誤：" << msg;
		}
		cout << "====================================\n";
	}
}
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
- 這次的稀疏矩陣作業相當具有挑戰性，結合了前面幾次作業所學的寫法與邏輯。光是雙鏈結串列的指標操作就是一大難關，相較於先前單向環狀串列的實作複雜許多；不過在撰寫過程中也發現許多重複的程式碼（例如建構表頭、插入節點與關閉環狀串列），因此只要搞懂其中一部分的運作邏輯，後面的加減乘與轉置就大致相同，藉此能夠理解大半的程式碼。
- 當矩陣維度很大(例如: $10000 \times 10000$ )且零元素比例較高時，使用串列相較於二維陣列能大幅節省記憶體空間，還能在加減法與轉置上能夠跳過零元素，表現出更好的時間複雜度。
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

### 4. 建構子與解構子、複製建構子: 
- 預設建構子 `Matrix()`：將 `headnode` 初始化為 `nullptr`，避免未讀取資料前即觸發解構導致存取無效指標。
- 解構子 `~Matrix()`：
  - 1.利用環狀列串列特性，將 `headnode` 與每一列整串透過 `right` 欄位接回靜態 `av` 串列前端。
  - 2.不需逐一走訪每個非零元素，僅需走訪表頭節點即可完成整張矩陣的節點歸還，最後將 `headnode` 設為 `0`。
  
-複製建構子`Matrix(const Matrix& a)`：
 - 1.先製作 **輔助函式** `Copy(const Matrix& b)`：依 `b` 的結構重新配置全新的 `MatrixNode` 節點，逐列走訪 `b` 並同步建立列串列與行串列，確保複製後的物件擁有獨立記憶體，避免修改互相干擾或解構時重複釋放。
 - 2.再把 `headnode` 設為 `nullptr`，在複製建構子中呼叫 `Copy(a)` 即可完成。
---
### 5. 多載運算子: 
- 輸入 `operator>>`：
  - 1.先讀入矩陣維度 s.row、s.col 與非零項數 s.value，取 $p = \max(s.\text{row}, s.\text{col})$ 建立總標頭與 p 個列/行表頭節點。
  - 2.逐筆讀取結構`Triple`並判斷換列時機（t.row > currentRow），以 last->right 串進列串列，同時透過 head[t.col]->next 串進行串列。
  - 3.最後關閉最後一列與所有行串列，並將 head[0..p-1] 與 matrix.headnode 串成環狀表頭鏈後釋放暫存指標陣列 head。
  
- 輸出 `operator<<`：
  - 1.若 `headnode == nullptr` 則輸出 (`空稀疏矩陣`)。
  - 2.採完整二維矩陣表格格式輸出：逐列掃描 `r = 0..rows-1` 與 `c = 0..cols-1`，若當前節點行號等於 `c` 則輸出 `curr->triple.value` 並右移一格，否則輸出 `0`，以 `\t` 對齊。
  
- 指派運算子 `operator=`：
  - 1.先以 `if (this == &b) return *this;` 防止自我指派（`a = a`）。
  - 2.呼叫 `this->~Matrix()` 清空原本的舊節點後，再呼叫 `Copy(b)` 進行深層複製並回傳 `*this`。
  
- 加法運算子和減法運算子(`operator+`/`operator-`):
  - 1.因 `operator+` 與 `operator-` 邏輯相似所以撰寫`AddorSub(b, sign)`（sign = 1 為加、-1 為減）可減少程式碼。
  - 2.若兩矩陣列數或行數不同，透過 throw "陣列大小不符\n"; 拋出例外。
  - 3.逐列使用雙指標 `a`、`b` 往右走，當任一邊走回表頭時，將其暫時行號視為 `cols`（必大於大於 `aCol` 和 `bCol`），僅用單一 `while (a != aRow || b != bRow)` 迴圈即可完成合併。
  - 4.當兩者行號相同時計算 `a + sign * b`，僅在結果 `val != 0` 時才建立新節點並累加 `total`，最後寫回 `res.headnode->triple.value`。
  
- 乘法 `operator*`:
  - 1.確認 `aCols == bRows`，否則拋出例外 `throw "矩陣維度不符，無法相乘\n";`。
  - 2.外層固定 `A` 的第 `r` 列（`aRow`），內層依序走訪 `B` 的第 `c` 行（`bCol`）。
  - 3.橫列可往右走、直行可往下走，同時以 `aCurr->right` 往右與 `bCurr->down` 往下掃描，當 `aCurr->triple.col == bCurr->triple.row` 時相乘累加至 `sum`。
  - 4.僅在 `sum != 0` 時建立節點並同步串進 `res` 的列串列與行串列。
---
### 6. 轉置函式 Transpose():
- **行列互換** ：建立新維度 `{ col, row, value }` 的結果矩陣 `res`。
- **免排序線性轉置** ：逐行沿著 `*this` 的 `down` 指標走訪，遇到的節點原本即已依 `row` 由小到大排序；將 `row` 與 `col` 互換後，順序剛好對應 `res` 每一列所需的由小到大排列，直接串接即可完成轉置。
