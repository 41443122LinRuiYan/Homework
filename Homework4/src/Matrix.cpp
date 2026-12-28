#include <cstdlib>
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
	Matrix():headnode(nullptr) {}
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
		return res;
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