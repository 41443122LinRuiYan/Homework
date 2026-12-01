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
	void RetNode(ChainNode<T>*& x);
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
void Chain<T>::RetNode(ChainNode<T>*& x) {
	//釋放x所指向的節點
	x->link = av;
	av = x;
	x = nullptr;
	//如果只寫 ChainNode<T>* x（傳值），外面呼叫端的那個指標變數仍然指著剛被丟進av的節點
	//加上& 變成 ChainNode<T>*& x（傳參考）後，外面傳進來的那個指標變數也會同步被設為nullptr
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
	Polynomial<double> A, B;
	int choice;

	cout << "=== 環狀鏈結串列多項式===" << endl;
	cout << "輸入格式：先輸入項數 n，接著依序輸入 n 組係數與指數（指數請由大到小輸入）" << endl;

	cout << "請輸入多項式 A-> "<<endl;
	cin >> A;
	cout << "請輸入多項式 B-> "<<endl;
	cin >> B;

	while (true) {
		cout << "\n----------------------------------------" << endl;
		cout << "目前多項式：" << endl;
		cout << "A(x) = " << A << endl;
		cout << "B(x) = " << B << endl;
		cout << "----------------------------------------" << endl;
		cout << "1. 重新輸入多項式 A 與 B" << endl;
		cout << "2. A + B" << endl;
		cout << "3. A - B" << endl;
		cout << "4. A * B" << endl;
		cout << "5. 代入 x 計算 A(x) 與 B(x) 之值" << endl;
		cout << "6. 測試複製建構子與指派運算子 (驗證 Available List 回收)" << endl;
		cout << "0. 結束程式" << endl;
		cout << "請選擇功能 (0-6): ";
		cin >> choice;

		if (choice == 0) {
			cout << "程式結束。" << endl;
			break;
		}

		switch (choice) {
		case 1:
			cout << "請輸入多項式 A: ";
			cin >> A;
			cout << "請輸入多項式 B: ";
			cin >> B;
			break;
		case 2:
			cout << "A + B = " << (A + B) << endl;
			break;
		case 3:
			cout << "A - B = " << (A - B) << endl;
			break;
		case 4:
			cout << "A * B = " << (A * B) << endl;
			break;
		case 5: {
			double x;
			cout << "請輸入 x 的數值: ";
			cin >> x;
			cout << "A(" << x << ") = " << A.Evaluate(x) << endl;
			cout << "B(" << x << ") = " << B.Evaluate(x) << endl;
			break;
		}
		case 6: {
			Polynomial<double> C(A); // 觸發複製建構子
			cout << "複製建構子 C(A): C(x) = " << C << endl;
			C = B;                   // 觸發 operator=（將舊節點歸還 av 並複製 B）
			cout << "執行 C = B 後: C(x) = " << C << endl;
			break;                   // 離開區塊時 C 自動解構，將節點歸還至 av
		}
		default:
			cout << "無效的選項，請重新輸入！" << endl;
			break;
		}
	}

	return 0;
}
