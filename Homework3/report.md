### 41443122 林睿彥
作業三

#### 解題說明
#### 圖一:
<img width="514" height="736" alt="image" src="https://github.com/user-attachments/assets/e6e3eabd-9135-4f21-ba17-1d5e3de7ac59" />

1. 開發一個 C++ 類別 **Polynomial** ，用來表示並操作整數係數的單變數多項式（請使用帶有標頭節點的環狀鏈結串列）。多項式的每一項都將以一個節點來表示。
   因此，此系統中的每個節點將包含**coef（係數)、exp（指數）、link（指向下一節點的指標）** 三個資料成員。
2. 每個多項式都必須表示為一個帶有 **標頭節點（header node）** 的 **環狀串列（circular list）** 。為了能有效率地刪除多項式，我們需要使用**可用空間串列（available-space list）** 以及課本第 4.5 節中所描述的相關函式。
   單變數多項式的外部表示法（即用於輸入或輸出的格式）假設為一連串的整數序列，形式如下： $n$ , $c_1$, $e_1$, $c_2$, $e_2$, $c_3$, $e_3$,..., $c_n$, $e_n$，其中 $e_i$ 代表指數， $c_i$ 代表係數； $n$ 則給出該多項式的項數。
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

#### 程式實作
以下為主要程式碼:
```cpp
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <cmath>
using namespace std;

class Polynomial;//前向宣告
class Term {
    friend Polynomial;
    friend istream& operator>>(istream& input, Polynomial& a);
    friend ostream& operator<<(ostream& output, const Polynomial& a);
private:
    float coef; //紀錄係數
    int exp; //紀錄指數
};

class Polynomial
{
    friend istream& operator>>(istream& is, Polynomial& p);
    friend ostream& operator<<(ostream& os, const Polynomial& p);
private:
    Term* termArray; //儲存非零項的陣列。
    int capacity;//紀錄 termArry的陣列空間容量
    int terms;//記錄非零項的數量。
public:
    Polynomial() {
        capacity = 1;
        terms = 0;
        termArray = new Term[capacity];
    };
    Polynomial Add(Polynomial poly);//多項式加法
    void NewTerm(const float theCoeff, const int theExp);//termArry 擴充空間大小
    Polynomial Mulit(Polynomial poly);//多項式乘法
    float Eval(float f); //將數值f代入多項式中進行計算,並回傳其結果
    ~Polynomial() {};
};

void Polynomial::NewTerm(const float theCoeff, const int theExp) {
    if (terms == capacity) {//檢測空間是否充足
        capacity *= 2;//termArray的容量加倍
        Term* temp = new Term[capacity];
        copy(termArray, termArray + terms, temp);//把舊陣列內容複製到新陣列
        delete[] termArray; //釋放舊的陣列記憶體
        termArray = temp; //把新的記憶體位址指向原陣列
    }
    termArray[terms].coef = theCoeff; //把係數傳入,係數陣列
    termArray[terms++].exp = theExp; //把指數傳入,指數陣列後把 terms+1;
}

Polynomial Polynomial::Add(Polynomial b) {
    Polynomial c;//相加後的多項式
    int aPos = 0, bPos = 0;
    while ((aPos < terms) && (bPos < b.terms)) {
        if (termArray[aPos].exp == b.termArray[bPos].exp) {
            //對比指數是否一樣
            float t = termArray[aPos].coef + b.termArray[bPos].coef;//係數相加
            if (t) {//判斷此項係數是否為0,如果是則不執行
                c.NewTerm(t, termArray[aPos].exp); //傳入(*this)函數此項的係數與指數,藉此函式來傳入資料進對應矩陣以及判斷使否擴充大小
            }
            aPos++;
            bPos++;
        }
        else if (termArray[aPos].exp < b.termArray[bPos].exp) {//判斷是否(*this)的指數小於b(x)
            c.NewTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);//直接傳入b(x)的指數與係數
            bPos++;
        }
        else {
            c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);//直接傳入(*this)的指數與係數
            aPos++;
        }
    }
    //把(*this)與b(x)剩下的項給加進來
    for (; aPos < terms; aPos++) {
        c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);
    }
    for (; bPos < b.terms; bPos++) {
        c.NewTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);
    }
    return c;//回傳相加後的多項式
}

Polynomial Polynomial::Mulit(Polynomial b) {
    Polynomial c;//相乘後的多項式
    //多項式相乘後的總項數為aPos*bPos,所以使用for-for,使用前面所寫的Add 函式把每部分相乘的多項式相加
    for (int aPos = 0; aPos < terms; aPos++) {//走訪目前多項式(*this)的每一項
        
        for (int bPos = 0; bPos < b.terms; bPos++) {//走訪目前多項式b(x)的每一項
            if (b.termArray[bPos].coef == 0) continue;//如果係數為0則跳過此次迴圈，否則多項式結構可能會壞例如(5)(3x^2+0x^1+5)
            Polynomial temp;//設回初值
            float cf = termArray[aPos].coef * b.termArray[bPos].coef;
            int ep = termArray[aPos].exp + b.termArray[bPos].exp;
            if (cf != 0) {//如果係數是0,不執行
                temp.NewTerm(cf, ep);
                c = c.Add(temp);//將c矩陣與 temp矩陣相加後的值回傳給c類似c=c+temp
            }
        }
    }
    return c;
}

float Polynomial::Eval(float f) {
    float c = 0;
    for (int i = 0; i < terms; i++) {
        c += (termArray[i].coef * pow(f, termArray[i].exp));
    }
    return c;
}
istream& operator>>(istream& input, Polynomial& a) {
    Polynomial b;
    int numTerms;
    cout << "請輸入多項式項數:";
    input >> numTerms;
    for (int i = 0; i < numTerms; i++) {
        float coef;
        int exp;
        cout << "輸入第" << i + 1 << "項的係數與指數(用空格隔開):";
        input >> coef >> exp;
        a.NewTerm(coef, exp);
        
    }
    return input;
}

ostream& operator<<(ostream& output, const Polynomial& a) {
    bool First = false;
    int temp = 0;
   
    for (int i = 0; i < a.terms; i++) {
        if (a.termArray[i].coef == 0) {//如果係數是 0，直接計數並跳過這一項。
            temp++;
            continue;
        }
        //處理連接的正負號
        if (First) {//判斷前面有沒有印出東西(前項係數是不是0)
            if (a.termArray[i].coef > 0) output << "+";
            else if (a.termArray[i].coef < 0) output << "-";
        }
        else {//如果前面沒有印出東西(為0)且係數為負，需補上負號
            if (a.termArray[i].coef < 0) output << "-";
            First = true;
        }
        //印出係數的數字,使用abs取絕對值去除多餘的負號
        output << abs(a.termArray[i].coef);
       
        //判斷指數是否大於0,如果指數小於0則切換輸出樣式
        if (a.termArray[i].exp > 0) {
            output << "x^" << a.termArray[i].exp;
        }
        else if (a.termArray[i].exp < 0) {
            output << "/" << "x^" << abs(a.termArray[i].exp);
        }
    }
    if (temp == a.terms) {//迴圈全部跑完後，檢查是不是每一項都是 0
        output << "0";
    }
    return output;
}

int main(void) {
    Polynomial a, b, c, d;
    float e, f, g, h;
    cout << "***此程式只能輸入整理過後的多項式，否則輸出的多項式格式有可能跑出多筆相同次方相加的樣式，但並不影響帶入值運算的結果***" << endl;
    cout << endl;
    cout << "--- 輸入a(x)多項式:---" << endl;
    cin >> a;
    cout << "a(x)=" << a << endl;
    cout << endl;

    cout << "--- 輸入b(x)多項式---" << endl;
    cin >> b;
    cout << "b(x)=" << b << endl;
    cout << endl;

    cout << "--- 輸入帶入a(x)多項式的數字f---" << endl;
    cin >> f;//多載運算子已經定義輸入資料型態需為 Polynomial
    cout << endl;

    c = a.Add(b);
    d = a.Mulit(b);
    e = a.Eval(f);
    g = c.Eval(f);
    h = d.Eval(f);
    cout << "a(x)帶入" << f << "得:" << e << endl;
    cout << "相加結果 a(x)+b(x)=" << c << endl;
    cout << "相乘結果 a(x)*b(x)=" << d << endl;
    cout << "相加結果帶入f=" << g << endl;
    cout << "相乘結果帶入f=" << h << endl;
    return 0;
}
```

#### 效能分析
1. 環狀鏈結串列
   | 函式名稱 | 時間複雜度 | 空間複雜度 |
| --- | --- | --- |
| NewTerm | 空間足夠時 $O(1)$/最差 $O(m)$ | 一般 $O(1)$/擴充時 $O(m)$ |
| Add | $O(m+n)$ 跟 terms, b.terms 有關 | $O(m+n)$ |
| Mulit | 最差 $O(m^2n)$ 會有 $m^2$ 跟函式中運用到Add() 有關/最佳 $O(mn)$ | $O(mn)$/未釋放記憶體為 $O(m^2n)$ |
| Eval | $O(m)$ 單迴圈 | $O(1)$:回傳的c值 |
| operator>> | $O(m)$ 單迴圈 | $O(m)$:有幾項就多大 |
| operator<< | $O(m)$ 單迴圈  | $O(1)$:回傳的 output |

#### 效能量測
取用下圖執行結果的量測:
<img width="1115" height="628" alt="image" src="https://github.com/user-attachments/assets/b3451632-7f20-4771-b81f-fb3322b1c19b" />
GPU使用量如下圖:
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/a902d15d-ae9c-4642-8357-97a6928728c1" />
GPU使用率,CPU使用率，處理序記憶體如下圖:
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/a65ce028-d6e7-4252-9a7c-65ca5f5c2619" />
畫面格時間(FPS)如下圖:
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/b07360f1-19b3-4d74-917f-2768edbe5897" />

#### 測試與驗證
##### 測試案例
##### 小黑窗
<img width="1115" height="628" alt="image" src="https://github.com/user-attachments/assets/859781a2-755f-4226-9ab6-4b967ec6cfa3" />


##### 編譯與執行指令
```shell
$ g++ Polynomial.cpp -std=c++17 -o Polynomial.exe
$ .\Polynomial.exe
```

##### 結論與心得
1. 程式能夠存入多項式的係數與指數。
2. 程式能夠進行多項式加法以及多項式乘法。
3. 程式能夠輸入數值f帶入多項式求值。
5. 此程式輸入多載運算子,不可判別輸入格式為 2x^2+x+1 ,如果需要判別此種輸入需引入函式庫string與sstream來幫助我們重新改寫輸入多載運算子。

- 在寫這些程式時比較需要注意的地方有**乘法分配律**時，兩係數相乘會等於0需要跳過，不然可能會破壞(填入過多的0係數項)多項式的結構，
還有**多載運算子輸出**部分，需要多宣告一些限制條件,才能讓輸出的多項式變得直觀一些。
此外這個程式只能輸入整理過後的多項式，否則輸出的多項式格式有可能跑出多筆相同次方相加的樣式。
可以改寫NewTerm函式把**同類項合併**，但就算不進行**同類項合併**經過數學運算，他們的帶入解也還是正確的。
在寫這份作業時，讓我理解到陣列與類別物件能夠讓整個程式寫起來更加靈活。

- *多項式格式有可能跑出多筆相同次方相加的形式例圖如下*
- <img width="1115" height="628" alt="image" src="https://github.com/user-attachments/assets/ef233561-7a66-4c04-81de-8a303f91cbcc" />


#### 申論及開發報告
**一.類別 Polynomial 函式的開發細節**

1. **函式 void NewTerm(const float theCoeff, const int theExp);**

- 此函式主要處理新增多項式項目的邏輯與動態陣列的擴充：

- 寫一個條件式檢測空間是否充足。
  
- capacity *= 2;使原本的容量加倍。

- 定義新的動態空間(擴大後的capacity宣告進新空間)，把舊陣列內容複製到新陣列後，釋放舊的陣列記憶體,再來把新的記憶體位址指向原陣列。然後把係數傳入係數陣列,指數傳入指數陣列後，最後 terms 加 1。

2. **函式 Polynomial Add(Polynomial poly);**

- 此函式處理兩個多項式的相加：

- *while* 迴圈：當 a 和 b 的 terms 其中一個走訪完時結束。代表多項式較短的一方會讓此迴圈結束。

- *if* 條件：當指數一樣時，係數相加。如果此項係數為零，則不把此項列入物件 c。

- *else if* 條件：判斷是否 (*this) 的指數小於 b(x)，如果小於，則把此項係數與指數加進物件 c。

- *else* 條件：判斷是否 (*this) 的指數大於 b(x)，如果大於，則把此項係數與指數加進物件 c。

- 接著處理剩餘項目：因多項式較短一方使 while 迴圈提前結束，須將所剩下的項加入物件。
*範例說明 (Ex)*
```
假設有兩個多項式：
a(x) = 3x^3 + 2x^2 + 5
b(x) = -3x^3

當指數一樣時，係數相加。如果此項係數為零，則不把此項列入物件 c。

因 bPos == 1 所以跳出迴圈。

A (*this) 還有剩下的項（2x^2 和 5）還沒處理。

程式往下走，進入第一個 *for* 迴圈for (; aPos < terms; aPos++)，把 A 剩下的 2x^2 跟 5 直接加進結果多項式 c 裡面。

第二個 *for* 迴圈不滿足條件，直接跳過。
```
3. **函式 Polynomial Mulit(Polynomial poly);**

- 如果係數為0則跳過此次迴圈，否則多項式結構可能會壞,例如: (5) * (3x^2+0x^1+5)。

- 多項式相乘後的總項數為 aPos * bPos，所以使用巢狀迴圈 (for-for)，並使用前面所寫的 Add 函式把每部分相乘的項式相加（運用 c = c.Add(temp)，類似 c = c + temp）。

##### 圖三：
<img width="566" height="842" alt="image" src="https://github.com/user-attachments/assets/d8004590-1462-4df3-ad96-691e2f4cfab6" />


##### 4. **函式 float Eval(float f);**

- 此函式用於計算多項式代入數值後的結果：

1. 設定初值 c = 0;

2. 運用 for 迴圈走訪 (*this) 的每一項。

3. 運用 <cmath> 裡的 pow 來解決次方問題。

4. 用 c += (termArray[i].coef * pow(f, termArray[i].exp)); 儲存累加結果。

5. 回傳結果。

**二.多載運算子的細節**

1. 輸入多載運算子 **>>** :

- 先問使用者要輸入幾項,再依需輸入此項係數與指數以空格隔開,最後把輸入的數值存進物件 a。

2. 輸出多載運算子 **<<** : 
- 如果係數是 0，直接計數(temp)並跳過(continue)這一項。
- 判斷前面有沒有印出東西(前項係數是否為0),如果前面沒有印出東西(前項係數為0)且此項係數為負，需補上負號，並把布林(First)轉換成true,如果前面有印出東西，則判斷係數正負給予正號和負號。
- 印出係數的數字,使用abs取絕對值去除多餘的負號,然後判斷指數是否大於0,如果指數小於0則切換輸出樣式。
