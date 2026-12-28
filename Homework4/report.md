### 41443122 林睿彥
作業三

#### 解題說明
[<img width="514" height="736" alt="image" src="https://github.com/user-attachments/assets/e6e3eabd-9135-4f21-ba17-1d5e3de7ac59" />
](https://github.com/41443122LinRuiYan/Homework/blob/main/Homework4/Picture/%E8%9E%A2%E5%B9%95%E6%93%B7%E5%8F%96%E7%95%AB%E9%9D%A2%202026-12-29%20003424.png?raw=true)
1. 開發一個 C++ 類別 **Polynomial** ，用來表示並操作整數係數的單變數多項式（請使用帶有標頭節點的環狀鏈結串列）。多項式的每一項都將以一個節點來表示。
   因此，此系統中的每個節點將包含**coef（係數)、exp（指數）、link（指向下一節點的指標）** 三個資料成員。
2. 每個多項式都必須表示為一個帶有 **標頭節點（header node）** 的 **環狀串列（circular list）** 。為了能有效率地刪除多項式，我們需要使用**可用空間串列（available-space list）** 以及課本第 4.5 節中所描述的相關函式。
   單變數多項式的外部表示法（即用於輸入或輸出的格式）假設為一連串的整數序列，形式如下： $n$ , $c_1$, $e_1$, $c_2$, $e_2$, $c_3$, $e_3$, $...$, $c_n$, $e_n$，其中 $e_i$ 代表指數， $c_i$ 代表係數； $n$ 則給出該多項式的項數。
   各個指數皆依嚴格遞減順序排列——即 $e_1 > e_2 > ... > e_n$。


##### 解題策略:
1. 製作節點類別 **ChainNode**
2. 製作第一版環狀串列類別 **Chain**
3. 製作迭代器類別 **ChainIterator**
4. 改寫第一版環狀串列類別 **Chain**
 - 使用先前製作的迭代器類別。
 - 在裡面實作 **可用空間串列** 也就是增加成員函式 **GetNode()** 、 **RetNode()**。
     
5. 運用先前製作的類別實作 **Polynomial** ,運算子多載的改寫邏輯與 **Homework2** 的成員函式實作
   邏輯相同。
---
#### 程式實作
以下為主要程式碼:
<details>
<summary>點擊展開查看完整程式碼 (PolynomialCircularList.cpp)</summary>

```cpp
#include<iostream>
#include<cstdlib>
#include <cmath>
using namespace std;
template <class T>
class ChainNode;//向前宣告
template <class T>
class ChainIterator;//向前宣告
template <class T> 
class Polynomial;//向前宣告
template<class T>
class Chain {//環形鍊節點本身
private:
	ChainNode<T>* header;
	ChainNode<T>* last;
	static ChainNode<T>* av; // 在類別內部宣告 static 指標（所有物件共用所以需要使用static)
public:
	typedef ChainIterator<T> iterator;
	Chain() {
		header = GetNode();//先宣告一個位址給header
		header->link = header;//在把header指向自己的位址
		last = header;
	}
	~Chain() {
		//刪除整個環狀串列
		if (last) {
			ChainNode<T>* first = last->link;
			last->link = av;//最後一個節點連結至av
			av = first;//串列的第一個節點變成av串列的前端;
			last = nullptr;
			header = nullptr;
		}
	}
	ChainNode<T>* GetNode();//Available Lists (加分項) 參考課本4-30頁
	iterator Begin() const { return header->link; }//鍊的頭
	iterator End() const { return header; }//鍊的尾

	void Insert(const T& dataCoef, int dataExp);
	void Delete();
};
//在類別外部初始化為 nullptr
template<class T>
ChainNode<T>* Chain<T>::av = nullptr;

template<class T>
ChainNode<T>* Chain<T>::GetNode() {
	//提供一個節點供使用
	ChainNode <T>* x;
	if (av) {
		x = av;
		av = av->link;
	}
	else x = new ChainNode<T>;
	return x;
}

template<class T>
void Chain<T>::Insert(const T& datacoef,int dataExp){
	ChainNode<T>* newNode = GetNode();
	newNode->coef = datacoef;
	newNode->exp = dataExp;
	newNode->link = last->link;
	// 直接接在 last 後面，再把 newNode 的尾巴接回 header
	newNode->link = last->link;
	last->link = newNode;
	last = newNode;// 更新 last 指向最新的尾節點
}
template<class T>
void Chain<T>::Delete() {
	//保留 header 繼續使用
	if (header->link != header) {
		ChainNode<T>* first = header->link;
		last->link = av;//最後一個節點連結至av
		av = first;//串列的第一個節點變成av串列的前端;
		//讓他變成空的環形串列
		header->link = header;
		last = header;
	}
}
template<class T>
class ChainNode {//鍊的節點類別
	friend class Chain<T>;
	friend class ChainIterator<T>;
	friend class Polynomial<T>;
	friend ostream& operator<<(ostream& output, const Polynomial<T>& x);
private:
	T coef;//係數
	int exp;//指數(在數學定義上，如果指數是小數會變成根而非多項式)
	ChainNode<T>* link;//指向下一個節點的指標
public:
	ChainNode() :link(nullptr) {}
	ChainNode(T coef,int exp) :coef(coef),exp(exp),link(nullptr) {}
	ChainNode(T coef,int exp, ChainNode<T>* link) :coef(coef),exp(exp), link(link) {}
};
template <class T>
class ChainIterator {//參考課本4-22頁
	friend class Chain<T>;
private:
	ChainNode<T>* current;
public:
	//略過C++中向前疊代器所需的typedef(取別名)
	ChainIterator(ChainNode<T>* startNode = nullptr) { current = startNode; }//建構子
	//反參照運算子(C++ 裡的星號 *)備註:不要看指標或迭代器裡面存的記憶體位址，而是順著這個位址走過去，把裡面的實際資料本體抓出來。
	ChainNode<T>& operator *() const { return *current; }//這裡直接回傳 ChainNode<T>&，(*it).coef 和 (*it).exp 能夠直接存取 備註:簡單來說這裡回傳的是資料
	ChainNode<T>* operator ->() const { return current; }//箭頭運算子(it->)：能夠直接用 it->coef 與 it->exp 存取成員 備註:簡單來說這裡回傳的是位址
	//移動
	//前置遞增 (++this)：指標往下一格移動，並回傳自己
	ChainIterator& operator ++() { current = current->link; return *this; }

	ChainIterator operator ++(int) {//後置遞增 (this++)：先備份原本位置，自己往下一格移動，再回傳備份
		ChainIterator old = *this;
		current = current->link;
		return old;
	}
	//括號裡塞一個沒有變數名稱的 int，是 C++ 語法專門設計的「啞元參數（Dummy Parameter）」，它在函式裡面完全不會被用到，存在的唯一目的是讓編譯器區分「前置遞增」與「後置遞增」。
	//相等測試
	bool operator !=(const ChainIterator right)const { return current != right.current; }
	bool operator ==(const ChainIterator right)const { return current == right.current; }
};
template<class T>
class Polynomial {
private:
	Chain<T> poly;
public:
	Polynomial() {}//預設建構子
	Polynomial(const Polynomial<T>& b) {//複製建構子:避免兩個多項式共用同一條串列指標而重複解構當機
		typename Chain<T>::iterator bHere = b.poly.Begin();//typename在樣板中一定要加，不然會編譯錯誤
		typename Chain<T>::iterator bEnd = b.poly.End();
		while (bHere != bEnd) {
			poly.Insert(bHere->coef, bHere->exp);
			bHere++;
		}
	}
	//等於(=)運算子:先清空自己原本的節點，再逐項複製 b
	Polynomial<T>& operator=(const Polynomial<T>& b) {
		if (this != &b) {//判斷是否是相同的物件
			poly.Delete();//先清空
			typename Chain<T>::iterator bHere = b.poly.Begin();
			typename Chain<T>::iterator bEnd = b.poly.End();
			while (bHere != bEnd) {//複製
				poly.Insert(bHere->coef, bHere->exp);
				bHere++;
			}
		}
		return *this;
	}
	//加法(+)運算子:係數向等相加，指數較大者先放進去，剩下的由指數大到小丟入。且係數為零不存入係數與指數
	Polynomial<T> operator+(const Polynomial<T>& b) const{
		Polynomial<T> c;
		typename Chain<T>::iterator aHere = poly.Begin();
		typename Chain<T>::iterator aEnd = poly.End();
		typename Chain<T>::iterator bHere = b.poly.Begin();
		typename Chain<T>::iterator bEnd = b.poly.End();
		while (aHere != aEnd && bHere != bEnd) {
			if (aHere->exp == bHere->exp) {
				T ans = aHere->coef + bHere->coef;
				if (ans != 0)c.poly.Insert(ans, aHere->exp);//係數相加不為零再存入
				aHere++;
				bHere++;
			}
			else if (aHere->exp > bHere->exp) {
				c.poly.Insert(aHere->coef, aHere->exp);
				aHere++;
			}
			else {//aHere->exp < bHere->exp
				c.poly.Insert(bHere->coef, bHere->exp);
				bHere++;
			}
		}
		//剩下來的項全部由指數大到小丟入
		while (aHere != aEnd) {
			c.poly.Insert(aHere->coef, aHere->exp);
			aHere++;
		}
		while (bHere != bEnd) {
			c.poly.Insert(bHere->coef, bHere->exp);
			bHere++;
		}
		return c;
	}
	//減法(-)運算子:係數向等相減，指數較大者先放進去，剩下的由指數大到小丟入。且係數為零不存入係數與指數，須記得多項式b的係數需皆*-1
	Polynomial<T> operator-(const Polynomial<T>& b)const {
		Polynomial<T> c;
		typename Chain<T>::iterator aHere = poly.Begin();
		typename Chain<T>::iterator aEnd = poly.End();
		typename Chain<T>::iterator bHere = b.poly.Begin();
		typename Chain<T>::iterator bEnd = b.poly.End();
		while (aHere != aEnd && bHere != bEnd) {
			if (aHere->exp == bHere->exp) {
				T ans = aHere->coef - bHere->coef;
				if (ans != 0)c.poly.Insert(ans, aHere->exp);//係數相加不為零再存入
				aHere++;
				bHere++;
			}
			else if (aHere->exp > bHere->exp) {
				c.poly.Insert(aHere->coef, aHere->exp);
				aHere++;
			}
			else {//aHere->exp < bHere->exp
				c.poly.Insert(-(bHere->coef), bHere->exp);//剩餘項次要變號
				bHere++;
			}
		}
		//剩下來的項全部由指數大到小丟入
		while (aHere != aEnd) {
			c.poly.Insert(aHere->coef, aHere->exp);
			aHere++;
		}
		while (bHere != bEnd) {
			c.poly.Insert(-(bHere->coef), bHere->exp);//剩餘項次要變號
			bHere++;
		}
		return c;
	}
	//乘法(*)運算子:係數為零不存入係數與指數，係數相乘，指數相加，用while-while配對
	Polynomial<T> operator*(const Polynomial<T>& b)const {
		Polynomial<T> c;
		typename Chain<T>::iterator aHere = poly.Begin();
		typename Chain<T>::iterator aEnd = poly.End();
		while (aHere != aEnd) {
			Polynomial<T> temp;
			typename Chain<T>::iterator bHere = b.poly.Begin();
			typename Chain<T>::iterator bEnd = b.poly.End();
			while (bHere != bEnd) {
				T coef = aHere->coef * bHere->coef;
				int exp = aHere->exp + bHere->exp;
				if (coef != 0)temp.poly.Insert(coef, exp);//係數相加不為零再存入
				bHere++;
			}
			c = c + temp;//前面寫好的加法運算子
			aHere++;
		}
		return c;
	}
	T Evaluate(T x) const {
		T ans = 0;
		typename Chain<T>::iterator Here = poly.Begin();
		typename Chain<T>::iterator End = poly.End();
		while (Here != End) {
			ans += Here->coef *pow(x, Here->exp);
			Here++;
		}
		return ans;
	}
	//輸入(>>)運算子:依序輸入項數n與n組係數與指數，指數須由大到小數入
	friend istream& operator>>(istream& is, Polynomial<T>& x) {
		x.poly.Delete();//先清空環鏈
		int n;
		cout << "請輸入項數n:";
		if (!(is >> n))return is;//項數
		cout << "請輸入"<<n<<"組係數與指數（指數請由大到小輸入）:"<<endl;
		for (int i = 0; i < n; i++) {
			T c;
			int e;
			is >> c >> e;
			if (c != 0) {//係數為零不存入
				x.poly.Insert(c, e);
			}
		}
		return is;
	}
	//輸出(<<)運算子:改自Homework2
	friend ostream& operator<<(ostream& output, const Polynomial<T>& x) {
		typename Chain<T>::iterator Here = x.poly.Begin();
		typename Chain<T>::iterator End = x.poly.End();
		bool first = false;
		if (Here==End) {//空的環鏈，可知為零多項式
			output << "0";
			return output;
		}
		while(Here!=End){
			if (Here->coef == 0) {//如果係數是 0，直接計數並跳過這一項。
				Here++;
				continue;
			}
			//處理連接的正負號
			if (first) {//判斷前面有沒有印出東西(前項係數是不是0)
				if (Here->coef > 0) output << "+";
				else if (Here->coef < 0) output << "-";
			}
			else {//如果前面沒有印出東西(為0)且係數為負，需補上負號
				if (Here->coef < 0) output << "-";
				first = true;
			}
			//印出係數的數字,使用abs取絕對值去除多餘的負號
			output << abs(Here->coef);

			//判斷指數是否大於0,如果指數小於0則切換輸出樣式
			if (Here->exp > 0) {
				output << "x^" << Here->exp;
			}
			else if (Here->exp < 0) {
				output << "/" << "x^" << abs(Here->exp);
			}
			Here++;
		}
		if (!first) output << "0";
		return output;
	}
};
int main(void) {
	cout << "=== 環狀鏈結串列多項式 (Circular Linked List Polynomial) 功能展示 ===" << endl;
	cout << "輸入格式：先輸入項數 n，接著依序輸入 n 組「係數 指數」（指數請由大到小輸入）" << endl << endl;

	// (a) 輸入運算子 operator>> 與 (b) 輸出運算子 operator<<
	Polynomial<double> A, B;
	cout << "(a) 輸入運算子 >> 測試" << endl;
	cout << "請輸入多項式 A -> " << endl;
	cin >> A;
	cout << "請輸入多項式 B -> " << endl;
	cin >> B;

	cout << "\n(b) 輸出運算子 << 測試" << endl;
	cout << "A(x) = " << A << endl;
	cout << "B(x) = " << B << endl;

	// (c) 複製建構子 Copy Constructor
	cout << "\n(c) 複製建構子 Polynomial(const Polynomial&) 測試" << endl;
	Polynomial<double> C(A); // 以 A 初始化 C（深拷貝）
	cout << "建立 C(A) 後，C(x) = " << C << endl;

	// (d) 指派運算子 operator= 與 (e) 解構子 ~Polynomial() / Available List 回收
	cout << "\n(d) 指派運算子 = 與 (e) Available List 回收測試" << endl;
	C = B; // 先將 C 原本的節點歸還給 av，再複製 B
	cout << "執行 C = B 後，C(x) = " << C << endl;
	C = C; // 測試自我指派保護 (this != &b)
	cout << " C = C 後，C(x) = " << C << endl;

	{
		// 建立局部變數 D，離開此大括號區塊時會自動觸發 ~Polynomial() 將所有節點歸還給 av
		Polynomial<double> D = A;
		cout << "建立局部多項式 D(x) = " << D << "（離開區塊將自動解構並歸還節點至 av）" << endl;
	}

	// (f) 加法運算子 operator+
	cout << "\n(f) 多項式加法 + 測試" << endl;
	cout << "A + B = " << (A + B) << endl;

	// (g) 減法運算子 operator-
	cout << "\n(g) 多項式減法 - 測試" << endl;
	cout << "A - B = " << (A - B) << endl;
	cout << "A - A = " << (A - A) << "  (驗證所有項抵消後正確顯示為零多項式 0)" << endl;

	// (h) 乘法運算子 operator*
	cout << "\n(h) 多項式乘法 * 測試" << endl;
	cout << "A * B = " << (A * B) << endl;

	// (i) 代入求值 Evaluate(x)
	cout << "\n(i) 多項式代入求值 Evaluate(x) 測試" << endl;
	double x;
	cout << "請輸入要代入的數值 x: ";
	cin >> x;
	cout << "A(" << x << ") = " << A.Evaluate(x) << endl;
	cout << "B(" << x << ") = " << B.Evaluate(x) << endl;
}
```

</details>

#### 效能分析
1. 環狀鏈結串列( **Chain** )

| 函式名稱 | 時間複雜度 | 原因說明 |
| --- | --- | --- |
| Chain() | $O(1)$ | 僅配置一個 ``header`` 節點指向自己。 |
| ~Chain() | $O(1)$ | 利用 ``last`` 指標，直接將整串鏈並接入 ``av`` 用來回收記憶體，無須使用迴圈走訪串列。 |
| GetNode() | $O(1)$ | 僅常數次指標賦值。 |
| Begin() / End() | $O(1)$ | 直接回傳 ``header->link`` 與 ``header`` 位址。 |
| Insert() | $O(1)$ | 使用 ``last`` 指標直接從串列尾端插入新節點並更新 ``last`` ，不需使用迴圈走訪到最後一個。 |
| Delete() | $O(1)$  | 利用 ``last`` 指標將整條資料串列的頭尾直接併入 ``av`` 回收接入並重設 ``header``，無需用迴圈逐一釋放節點，與解構子的差別在於有保留 ``header`` 的位址。 |

| 函式名稱 | 空間複雜度 | 原因說明 |
| --- | --- | --- |
| **單一多項式儲存空間** | $O(m)$ | 僅為非零項配置節點，加上1個標頭節點（header），共需 $m + 1$ 個 ChainNode<T>。 |
| static ChainNode<T>* av | $O(1)$ | 全類別共用單一靜態指標作為回收串列前端，節點皆直接重複利用既有配置空間，不額外佔用新空間。 |
| Insert() / Delete() / ~Chain() | $O(1)$ | 僅使用常數個區域指標（newNode、first），不隨串列長度增加額外空間。 |

---

2. 多項式操作( **Polynomial** )

| 函式名稱 | 時間複雜度 | 原因說明 |
| --- | --- | --- |
| Polynomial() (預設建構子) | $O(1)$ | 呼叫 ``Chain<T>`` 預設建構子建立空串列。 |
| Polynomial(const Polynomial& b) (複製建構子) | $O(n)$ | 走訪多項式 $B$ 的 $n$ 個節點，每次執行 $O(1)$ 的 ``Insert()``。 |
| operator= (指派運算子) | $O(n)$ | 先花 $O(1)$ 執行 ``poly.Delete()`` 清空舊節點，再利用迴圈走訪並複製多項式 $B$ 的 $n$ 個節點。 |
| operator+ (加法) | $O(m+n)$ | 雙指標 ``aHere`` 與 ``bHere`` 同步線性走訪兩條串列，每個節點最多比較與插入一次。(假設: $A$ 多項式有m項， $B$ 多項式有n項) |
| operator- (減法) | $O(m+n)$ | 邏輯與加法相同，雙指標同步走訪兩條串列一次即可完成。 |
| operator* (乘法) | $O(m^2 n)$  | 外層迴圈執行 $m$ 次，每次內層產生一個長度最多為 $n$ 的 ``temp`` 多項式（$O(n)$），再執行 ``c = c + temp。``因為結果 ``c`` 的長度每次最多增加 $n$，所以內層迴圈最多為 $mn$ 次，由此雙層迴圈可知總次數為  $m^2 n$。|
| Evaluate(T x) (代入求值) | $O(m)$  | 走訪多項式 $A$ 的 $m$ 個節點，每次呼叫  ``pow() ``（硬體浮點數次方指令視為 $O(1)$）並累加。|
| operator>> (輸入) | $O(n)$  | 先以 $O(1)$ 清空原有串列，再依序讀入 $n$ 組資料並各以 $O(1)$ 插入尾端。|
| operator>> (輸入) | $O(n)$  | 單次走訪多項式 $x$ 的 $n$ 個項數並格式化輸出。|

 函式名稱 | 空間複雜度 | 原因說明 |
| --- | --- | --- |
| Polynomial() (預設建構子) | $O(1)$ | 僅建立 1 個空的 ``header`` 節點。 |
| Polynomial(const Polynomial& b) (複製建構子) | $O(n)$ | 拷貝需配置與 $B$ 等量的 $n$ 個新資料節點（與 1 個 header）。 |
| operator= (指派運算子) | $O(n)$ | 先將原有節點歸還 ``av``（$O(1)$ 空間），再複製出多項式 $B$的內容，所以會有 $n$ 項，可知會有 $n$個新節點。 |
| operator+ (加法) | $O(m+n)$ | 回傳多項式 ``c``，最壞情況下 $A$ 與 $B$ 指數完全不重疊，需配置 $m + n$ 個新節點。 |
| operator* (乘法) | $O(mn)$ | 回傳多項式 ``c`` 在兩者指數皆不重疊的最壞情況下最多有 $mn$ 個非零項。 |
| Evaluate(T x) (代入求值) | $O(1)$ | 僅宣告累加變數 ``ans`` 與兩個迭代器 ``Here``、``End``。 |
| operator>> (輸入) | $O(n)$ | 先清空舊串列，再依序為讀入的 $n$ 個非零項配置 $n$ 個節點。 |
| operator<< (輸出) | $O(1)$ |僅使用兩個迭代器 ``Here``、``End`` 與布林旗標 ``first`` |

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
