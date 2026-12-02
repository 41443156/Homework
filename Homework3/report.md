## 41443156
___
作業三
## 解題說明 
___
### 問題與描述：
實作一個`Polynomail<T>`類別，表示整係數的單變書多項式，內不使用有headernode的環狀鏈結串列儲存。每一項是一個節點。包含三個資料成員：coef（係數）、exp（指數）、link（指向下一個節點）。多項式的一項依指數由大到小排列。
外部表示（輸入跟輸出）為一串整數:n,c1,e1,c2,e2......cn,en，其中n為項數，ci為係數，ei為指數e1>e2>....>en。
實作函式：
(a)operator>>:讀入多項式並轉成帶header node的環狀串列
(b)operator<<:將環狀串列轉回外部表示輸出
(c)複製建構子:以多項式a初始化* this
(d)賦值運算子:把多項式a指定給* this
(e)解構子:把* this的所有節點回收到可用空間串列
(f)operator+:回傳* this+b
(g)operator-:回傳* this-b
(h)operator*:回傳* this * b
(i)Evaluate(float x):代入x求值並回傳結果
### 解題策略
1. 基礎串列架構(ChainNode、Chain、ChainInterator):
	使用`template<class T>` 完成實作節點`ChainNode <T>`、單向鏈結點`Chain<T>`、迭代器`ChainIterator<T>`，透過Begin()跟End()走訪串列元素。
2. 儲存方式：
	    多項式使用有header Node的環狀單項鏈結串列儲存，每一項使用一個PolyNode節點，包含coef、exp、link。Polynomial類別私有成員指向head Node 的head，用來指向header Node。
	    header的exp設為-1、最後一個節點的link指迴header、空多項式是header指向自己。
3. 記憶體管理(Available List)：
	在`Polynomail<T>`類別內使用靜態成員(static)指標av指向可用空間串列的開頭，並將GetNode()跟RetNode()封裝成靜態函式，讓不再使用節點可以重複利用。
	GetNode():當av不是空的時候，取出av只項的節點，並讓av移到下一個節點；如果沒有可用的節點，才使用new配置新的節點。
	RetNode(x):將節點x接到av的前端，再讓av指向x。
	解構子不直接使用delete，而是逐一呼叫RetNode()，將多項式所有節點（包含header Node）放回Available List。回收節點，先使用next記住下一個節點，避免RetNode()修改link後造成走分錯誤。
4. 輸入(operator>>):
	 讀入之前先把多項式原本節點回收到Available List，所以可以連續輸入多組資量，先讀取相數n，在讀取n組係與指數。使用last指標記住串列尾端，每讀取一組資料，就使用GetNode()取得新節點、填入係數與指數，在接到尾端，最後讓尾端link指迴header Node。
5.  輸出(operator<<)：
    從head->link開始走訪，直到再次回到header Node。
    先走訪一次計算多項式的項數，再走訪一次依序輸出每一項的係數與指數，最後輸出成題目要求的外部表示格式。
6. 複製建構子跟賦值運算子：
	複製建構子先使用GetNode()建立header Node，再走訪來源多項式的每一項，逐一複製係數與指數，並接在新的串列尾端，讓兩個多項式各自擁有獨立的節點。
	
	 賦值運算子先判斷是否為自我賦值(this == &a)，如果是直接回傳。否則先將原本項目節點回收到Available List(保留原本的header Node)，並將head->link指向自己，最後使用與複製建構子相同法是，逐一複製多項式a的項目。
      
7. 加法與減法(operator+ operator-)：
	使用雙指標p、q分別走訪目前多項式與多項式b，並比較兩邊指數：
	    指數相同：將兩邊係數相加(減法就相減)，如果結果為0，就不建立新節點，兩邊指標都往前移動。
		p指數>q指數:直接取出p的項目，並讓p往下一個節點移動。
		p指數<q指數:直接取出q的項目，減法要將係數變號，並讓q往下一個節點移動。 
	header 的exp為-1，走到header時自然比任何項都小，所以迴圈條件是兩邊都走回header才結束。
   
8. 乘法(operator *)：
	 使用雙層迴圈進行多項式乘法，外層逐一走訪目前多項式每一項，內層則走訪多項式b所有項數，將兩個項目係數相乘、指數相加，並建立暫時得多項式temp。在用result=result+temp累加，同指數得像會在加法時自動合併。
9. 多項式求值(Evaluate)：
	用sum儲存計算結果，並透過迴圈走訪多項式每一項。每一項使用coef * pow(x,exp)計算代入x數值，在累加sum最後回傳sum。



## 程式實作
___
以下為主要程式碼：
```cpp
#include <iostream>
#include<cmath>
using namespace std;
template<class T>class Chain;
template<class T>class ChainIterator;

template<class T>
class ChainNode{//單項鏈結串列節點類別
    friend class Chain<T>;
    friend class ChainIterator<T>;
public:
    ChainNode(const T& element,ChainNode<T>* next=0){
        data=element;//傳入的資料存入節點
        link=next;//設定指向下一個節點指標
    }
private:
    T data;//節點儲存資料
    ChainNode<T>* link;//指向下一個節點
};

template <class T>
class ChainIterator{//鏈結串列迭代器類別
public:
    ChainIterator(ChainNode<T>* startNode=0){//建構子，初始指向節點
        current =startNode;//目前位置設為startNode  
    }
    T& operator*() const {//解參考運算子
        return current->data;//回傳目前節點儲存資料
    }
    T* operator->() const {//箭頭運算子，取得目前節點資料指標
        return &current->data;//回傳目前節點資料記憶體位址
    }
    ChainIterator& operator++(){//前置遞增
        current=current->link;//移動到下一個節點
        return *this;
    }
    ChainIterator operator++(int){//遞增
        ChainIterator old=*this;//先記住移動前迭代器狀態
        current =current->link;//移動到下一個節點
        return old;//回傳移動前舊狀態 
    }
    bool operator!=(const ChainIterator right)const{//不等於運算子
        return current!=right.current;//比較兩邊current指標是否不同
    }
        bool operator==(const ChainIterator right)const{//等於運算子
        return current==right.current;//比較兩邊current指標是否相同
    }
private:
    ChainNode<T>* current;
};

template<class T>
class Chain{//單項鏈結串列類別
public:
    typedef ChainIterator<T> iterator;
    Chain():first(0),last(0){
    }
    Chain(const Chain<T>& other):first(0),last(0){//複製建構子
        CopyFrom(other);//把other節點複製過來
    }
    Chain<T>& operator=(const Chain<T>& other){//賦值運算子
        if (this !=&other){//防止自我賦值
            Clear();//青空自己原本所有節點
            CopyFrom(other);//把other節點全部複製過來
        }
        return *this;
    }
    ~Chain(){//解構子
        Clear();//釋放串列所有節點
    }
    bool IsEmpty()const{//判斷串列是不是空的
        return first==0;//如果first=0代表串列是空的
    }
    Chain<T>& InsertBack(const T& e){//
        ChainNode<T>* newNode=new ChainNode<T>(e);
        if (first){//串列不是空的
            last->link=newNode;//新節點接原本最後一個節點
        }
        else {
            first =newNode;//first指向新節點
        }
        last =newNode;//last是剛剛新增最後一個節點
        return *this;
}
void Clear(){//清空串列
    while(first){//first不是0，表示裡面還有東西要刪除
        ChainNode<T>* next =first->link;//先記著下一個節點位置
        delete first;//刪除目前最前面節點
        first=next;//first移動到下一個節點
    }
    last=0;//全部刪完後last要重設定為0
}
iterator Begin()const{//串列開頭迭代器
    return iterator(first);//回傳指向first迭代器
}
iterator End()const{//串列結尾迭代器
    return iterator(0);//回傳指向空指標(0)迭代器
}
private:
    void CopyFrom(const Chain<T>& other){//將other所有元素資序複製過來
        for (ChainNode<T>* p=other.first;p!=0;p=p->link){//other從頭走到尾
            InsertBack(p->data);//每個節點資料依序接到自己尾端
        }
    }
    ChainNode<T>* first;
    ChainNode<T>* last;
};

template <class T>
class PolyNode{//多項式節點類別
public:
    T coef;//係數
    int exp;//指數
    PolyNode<T>* link;//指向下一個節點
};

template<class T>
class Polynomial{//多項式類別
public:
     Polynomial();//建構子
    ~Polynomial();//解構子
    Polynomial(const Polynomial& other);//複製建構子
    const Polynomial& operator=(const Polynomial& a);//賦值建構子
    Polynomial operator+(const Polynomial& b) const;//加法運算子
    Polynomial operator-(const Polynomial& b) const;//減法運算子
    Polynomial operator*(const Polynomial& b) const;//乘法運算子
    float Evaluate(float x)const;//代入x求多項式值
    friend istream& operator>>(istream& is,Polynomial<T>& x){//輸入運算子
        PolyNode<T>* old=x.head->link;//指向原本第一個資料節點
        while (old!=x.head){//清空原本舊節點
            PolyNode<T> *next=old->link;//記住下一個節點位置
            RetNode(old);//把舊節點回收到Available List
            old=next;//移動到下一個節點
        }
        x.head->link=x.head;//重新設定為空的多項式header Node指向自己
        int n,e;//n是項數、e是指數
        T c;//c是係數
        if (!(is>>n)){
            return is;
        }
        PolyNode<T>* last =x.head;//last指向目前串列最後一個節點
        for(int i=0;i<n;i++){
            is>>c>>e;//讀取係數跟指數
            PolyNode<T>* p=GetNode();//取得新的節點
            p->coef=c;//將讀取的係數存入節點coef
            p->exp=e;//將讀取的指數存入節點exp
            last->link=p;//原本最後一個節點link指向新建立的節點p
            last=p;//last移動到剛剛新的節點
    }
        last->link=x.head;//將最後一格節點接回header Node，形成環狀鏈結串列
        return is;
    }
    friend ostream& operator<<(ostream& os,const Polynomial<T>& x){//輸出運算子
        int n=0;//計算多項式總項數
        for(PolyNode<T>* p=x.head->link;p!=x.head;p=p->link){//計算有幾項
            n++;
        }
        os<<n;
        for (PolyNode<T>* p=x.head->link;p!=x.head;p=p->link){//輸出每項係數跟指數
            os<<" "<<p->coef<<" "<<p->exp;
        }
    return os;
    }
private:
    PolyNode<T>* head;
    static PolyNode<T>* av;
    
    static PolyNode<T>* GetNode(){//取得一個可用節點
        PolyNode<T>* x;
        if(av!=nullptr){//目前有可的節點
            x=av;//av最前面節點給x
            av=x->link;//av往下一個節點移動
        }
        else{
            x=new PolyNode<T>;//av是空的，建立新的PolyNode節點給x
        }
    return x;
    }
    static void RetNode(PolyNode<T>* x){//不需要的節點放回Available List
        x->link=av;//收回的節點x指向原本Available List第一個節點
        av=x;//av指向收回的節點
    }
};
template<class T>
PolyNode<T>* Polynomial<T>::av=nullptr;//設定av一開始是空指標

template<class T>
Polynomial<T>::Polynomial(){//預設建構子
    head=GetNode();//取得一個節點當作header Node
    head->coef=0;//係數為0
    head->exp=-1;//指數為-1
    head->link=head;//指向自己形成環狀
}


template <class T>
Polynomial<T>::~Polynomial(){//解構子
PolyNode<T>*p=head->link;//p指向header Node後面的第一個節點
while(p!=head){//p還沒到header Node，代表還有節點還要處理
    PolyNode<T>* next=p->link;//next記住下一個節點位置
    RetNode(p);//目前節點先收回到Available List
    p=next;//移到下一個節點
    }
    RetNode(head);//把header Node也收回到Available List
}
template <class T>
Polynomial<T>::Polynomial(const Polynomial& other){//複製建構子
    head=GetNode();//建立自己的header Node
    head->coef=0;
    head->exp=-1;
    head->link=head;
    PolyNode<T>* last =head;//last 指向目前新串列最後一個節點
    for(PolyNode<T>* q=other.head->link;q!=other.head;q=q->link){//走過other每一項
        PolyNode<T>* p=GetNode();//取得新的節點
        p->coef=q->coef;//複製係數
        p->exp=q->exp;//複製指數
        last->link=p;//接到新串列尾端
        last=p;//更新last到新節點
    }
    last->link=head;//最後一個節點接回自己形成環狀
}
template <class T>
const Polynomial<T>& Polynomial<T>::operator=(const Polynomial& a){//賦值運算子
    if(this ==& a){//先檢查是否自我賦值
        return *this;//如果是自己指定給自己，直接回傳
    }
    PolyNode<T>* p=head->link;//先指向自己原本第一個資料節點
    while (p!=head){//所有資料節點回收到Available List
        PolyNode<T>* next=p->link;//記住下一個節點
        RetNode(p);//回收目前節點
        p=next;//移動到下一個節點
    }
    head->link=head;//重新設定為空串列
    PolyNode<T>* last =head;//last指向串列
    for(PolyNode<T>*q=a.head->link;q!=a.head;q=q->link){//走過a每一項然後複製
        PolyNode<T>* p=GetNode();//取得新節點
        p->coef=q->coef;//複製係數
        p->exp=q->exp;//複製指數
        last->link=p;//接到串列尾端
        last=p;//更新last到新節點
    }
    last->link=head;//最後一個節點接回header Node形成環狀
    return *this;
}
template <class T>
Polynomial<T> Polynomial<T>::operator+(const Polynomial& b) const{//加法運算子
    Polynomial c;//建立存放相加結果多項式c
    PolyNode<T>* last =c.head;//last指向結果串列c尾端
    PolyNode<T>* p=head->link;//p指向目前多項式
    PolyNode<T>* q=b.head->link;//q指向多項式b第一樣
    while (p!=head || q!=b.head){//兩邊都還有一邊沒有走完就繼續
        T cf;
        int ex;
        if(p->exp==q->exp){//兩邊指數相同
            cf=p->coef+q->coef;//係數相加
            ex=p->exp; //記錄指數
            p=p->link;//p移到下一項
            q=q->link;//q一到下一項
            if (cf==0){//相加後係數為0
                continue;//跳過迴圈不建立新節點
            }
        }
        else if(p->exp>q->exp){//p指數比較大
            cf=p->coef;//直接取p係數
            ex=p->exp;//直接取p指數
            p=p->link;//p移動到下一點
        }
        else{//q指數比較大
            cf=q->coef;//直接取q係數
            ex=q->exp;//直接取q指數
            q=q->link;//q移動到下一個節點
        }
        PolyNode<T>* t=GetNode();//取得新節點存放這一項結果
        t->coef=cf;//存入係數
        t->exp=ex;//存入指數
        last->link=t;//接到結果串列c尾端
        last=t;//last 接到新節點
    }
    last->link=c.head;//最後一個節點接到c的header Node 形成環狀
    return c;
}
template <class T>
Polynomial<T> Polynomial<T>::operator-(const Polynomial& b) const{//減法運算子
    Polynomial c;//建立存放相減結果多項式c
    PolyNode<T>* last =c.head;//last指向結果串列c尾端
    PolyNode<T>* p=head->link;//p指向目前多項式
    PolyNode<T>* q=b.head->link;//q指向多項式b第一樣
    while (p!=head || q!=b.head){//兩邊都還有一邊沒有走完就繼續
        T cf;
        int ex;
        if(p->exp==q->exp){//兩邊指數相同
            cf=p->coef-q->coef;//係數相減
            ex=p->exp;
            p=p->link;
            q=q->link;
            if (cf==0){//相減後係數=0，不建立節點
                continue;
            }
        }
        else if(p->exp>q->exp){//p指數比較大
            cf=p->coef;//直接取p係數
            ex=p->exp;
            p=p->link;
        }
        else{//q指數比較大
            cf=-q->coef;//減法要把q係數變好
            ex=q->exp;
            q=q->link;
        }
        PolyNode<T>* t=GetNode();//取得新節點
        t->coef=cf;
        t->exp=ex;
        last->link=t;//接到結果串列c尾端
        last=t;
    }
    last->link=c.head;//將最後一格節點接回header形成環狀
    return c;
}
template <class T>
Polynomial<T> Polynomial<T>::operator*(const Polynomial& b)const {//乘法運算子
    Polynomial result;//存放最終累加結果
    for(PolyNode<T>* p=head->link;p!=head;p=p->link){//
        Polynomial temp;
        PolyNode<T>* last=temp.head;//last指向temp尾端
        for(PolyNode<T>* q=b.head->link;q!=b.head;q=q->link){
            PolyNode<T>* t=GetNode();//取得新節點
            t->coef=p->coef*q->coef;//兩係數相乘
            t->exp=p->exp+q->exp;//兩指數相加
            last->link=t;//接到temp尾端
            last=t;
        }
        last->link=temp.head;//將temp接回header List形成環狀
        result=result+temp;//temp累加，同時合併同次方項
    }
    return result;
}
    template <class T>
    float Polynomial<T>::Evaluate(float x)const{//代入數值x求多項式值
    float sum=0;//累加每一次計算出的值
    for(PolyNode<T>* p=head->link;p!=head;p=p->link){//走訪多項式每一項
        sum+=p->coef*pow(x,p->exp);//計算係數＊(x的exp次方)並累加近sum
    }
    return sum;
}
int main()
{
    {//測試Chain/ChainIterator
        Chain<int> x;
        x.InsertBack(10).InsertBack(20).InsertBack(30);
        Chain<int>::iterator xHere=x.Begin();
        Chain<int>::iterator xEnd=x.End();
        cout<<"Chain:";
        for(;xHere!=xEnd;++xHere){
            cout<<" "<<*xHere;
        }
        cout<<endl<<endl;
    }
    
    Polynomial<int> a,b;
    float x;
    while(cin>>a>>b>>x){//輸入a跟b的多項式，最後輸入帶入的數值x
    cout<<"A="<<a<<endl;//輸出Ａ多項式
    cout<<"B="<<b<<endl;//輸出Ｂ多項式
    Polynomial<int> c=a+b;//Ａ＋Ｂ
    cout<<"A+B="<<c<<endl;//輸出Ａ＋Ｂ
    Polynomial<int> d=a-b;//Ａ-B
    cout<<"A-B="<<d<<endl;//輸出Ａ-B
    Polynomial<int> e=a*b;//Ａ＊Ｂ
    cout<<"A*B="<<e<<endl;//輸出Ａ＊Ｂ
    Polynomial<int> f(a);//使用複製建構子複製Ａ
    cout<<"Copy="<<f<<endl;
    f=b;//測試賦值運算子
    cout<<"Assign="<<f<<endl;
    f=f;//測試自我賦值
    cout<<"Self="<<f<<endl;
    cout<<"A("<<x<<")="<<a.Evaluate(x)<<endl;//計算Ａ多項式代入x結果
    }
    return 0;
}
```

## 效能分析
___
時間複雜度：

| 函式                           |  時間複雜度  |                     說明                     |
| :--------------------------- | :-----: | :----------------------------------------: |
| 建構子                          |  O(1)   |               只取一個節點當作header               |
| GetNode\RetNode              |  O(1)   |         只改幾個指標，GetNode沒有可用節點時才new          |
| operator>>                   | O(k+n)  | 先收回原本k個舊節點，在讀n項，每項取一個節點接在尾端（有last指標，不避從頭找） |
| operator<<                   |  O(n)   |        先走一圈數相數，再走一圈輸出，共2n，依然還是O(n)         |
| 解構子~Polinomail()             |  O(n)   |       一個一個呼叫RetNode放回Availiable List       |
| 複製建構子                        |  O(n)   |                走訪來源每一項並複製節點                |
| operator=                    | O(k+n)  |            先收回原本的k個節點，再複製新的n個節點            |
| operator+、operatir-          | O(n+m)  |             A B各走一次，每一次最多處理一次              |
| operator*                    | O(n^2m) |               每次加法處理的相術會逐次增加               |
| Evaluate                     |  O(n)   |             走訪n項，每項再以pow計算次方。              |
| Chain:InsertBack             |  O(1)   |               有last指標直接接再尾端                |
| Chain:Begin、End              |  O(1)   |                 指回傳指向節點迭代器                 |
| ChainIterator                |  O(1)   |                 指讀取或移動一個指標                 |
| Chain::Clear、複製建構子、operator= |  O(n)   |                走訪每個節點刪除或複製                 |

空間複雜度：

| 函式                   | 空間複雜度  |                             說明                             |
| :------------------- | :----: | :--------------------------------------------------------: |
| 一個多項式                |  O(n)  |                       n個節點加1個header                        |
| GetNode()\RetNode()  |  O(1)  |                          只使用固定數量                           |
| operator>>           |  O(n)  |                           需要n個節點                           |
| operator<<           |  O(1)  |                     只用計數變數與走訪指標，不建立節點                      |
| 解構子~Polinomail()     |  O(1)  |                       迴圈逐一回收，不需要額外空間                       |
| 複製建構子、operator=      |  O(n)  |                          複製出n個節點                           |
| operator+、operatir-  | O(n+m) |                          結果最多n+m項                          |
| operator*            | O(nm)  | 結果最多nm項；temp(O(m))與result+temp產生的暫時物件O(nm)也佔用空間，單大概還是O(nm) |
| Evaluate             |  O(1)  |                       只使用sum等固定數量變數                        |
| Availiable List      |  不新增   |         回收的節點重複再次使用，不會額外配置；最大節點等於程式執行期間同時間存在的節點峰值          |
| 參數傳遞                 |  O(1)  |                 參數用const Polynomail& 傳參考。                  |
| Chain                |  O(n)  |                     n個節點另有first、last指標                     |
| ChainIterator        |  O(1)  |                        指存一個指向目前節點指標                        |
| Chain複製建構子、operator= |  O(n)  |                          複製出n個節點                           |
___
## 測試與驗證
___
### 測試案例

| 測試案例 |           輸入            |                                                                                      輸出                                                                                      |
| :--- | :---------------------: | :--------------------------------------------------------------------------------------------------------------------------------------------------------------------------: |
| 測試一  |  2 3 2 1 0 2 5 1 2 0 2  |    A=2 3 2 1 0<br>B=2 5 1 2 0 <br>A+B=3 3 2 5 1 3 0<br>A-B=3 3 2 -5 1 -1 0 <br>A*B=4 15 3 6 2 5 1 2 0<br>Copy=2 3 2 1 0<br>Assign=2 5 1 2 0<br>Self=2 5 1 2 0<br>A(2)=13     |
| 測試二  |      1 3 2 1 3 2 1      |                                 A=1 3 2<br>B=1 3 2<br>A+B=1 6 2<br>A-B=0<br>A*B=1 9 4<br>Copy=1 3 2<br>Assign=1 3 2<br>Self=1 3 2<br>A(1)=3                                  |
| 測試三  |          0 0 1          |                                               A=0<br>B=0<br>A+B=0<br>A-B=0<br>A*B=0<br>Copy=0<br>Assign=0<br>Self=0<br>A(1)=0                                                |
| 測試四  |        0 1 4 0 1        |                                    A=0<br>B=1 4 0 <br>A+B=1 4 0<br>A-B=1 -4 0<br>A*B=0<br>Copy=0<br>Assign=1 4 0<br>Self=1 4 0<br>A(1)=0                                     |
| 測試五  | 2 1 1 1 0 2 1 1 -1 0 1  |                 A=2 1 1 1 0<br>B=2 1 1 -1 0<br>A+B=1 2 1<br>A-B=1 2 0<br>A*B=2 1 2 -1 0 <br>Copy=2 1 1 1 0<br>Assign=2 1 1 -1 0<br>Self=2 1 1 -1 0<br>A(1)=2                 |
| 測試六  | 2 -2 3 7 1 2 3 3 -4 0 2 | A=2 -2 3 7 1<br>B=2 3 3 -4 0<br>A+B=3 1 3 7 1 -4 0<br>A-B=3 -5 3 7 1 4 0<br>A*B=4 -6 6 21 4 8 3 -28 1<br>Copy=2 -2 3 7 1 <br>Assign=2 3 3 -4 0<br>Self=2 3 3 -4 0<br>A(2)=-2 |

```text
Chain: 10 20 30

2 3 2 1 0 2 5 1 2 0 2
A=2 3 2 1 0
B=2 5 1 2 0 
A+B=3 3 2 5 1 3 0
A-B=3 3 2 -5 1 -1 0 
A*B=4 15 3 6 2 5 1 2 0
Copy=2 3 2 1 0
Assign=2 5 1 2 0
Self=2 5 1 2 0
A(2)=13

1 3 2 1 3 2 1
A=1 3 2
B=1 3 2
A+B=1 6 2
A-B=0
A*B=1 9 4
Copy=1 3 2
Assign=1 3 2
Self=1 3 2
A(1)=3

0 0 1
A=0
B=0
A+B=0
A-B=0
A*B=0
Copy=0
Assign=0
Self=0
A(1)=0

0 1 4 0 1
A=0
B=1 4 0 
A+B=1 4 0
A-B=1 -4 0
A*B=0
Copy=0
Assign=1 4 0
Self=1 4 0
A(1)=0

2 1 1 1 0 2 1 1 -1 0 1
A=2 1 1 1 0
B=2 1 1 -1 0
A+B=1 2 1
A-B=1 2 0
A*B=2 1 2 -1 0 
Copy=2 1 1 1 0
Assign=2 1 1 -1 0
Self=2 1 1 -1 0
A(1)=2

2 -2 3 7 1 2 3 3 -4 0 2
A=2 -2 3 7 1
B=2 3 3 -4 0
A+B=3 1 3 7 1 -4 0
A-B=3 -5 3 7 1 4 0
A*B=4 -6 6 21 4 8 3 -28  1
Copy=2 -2 3 7 1 
Assign=2 3 3 -4 0
Self=2 3 3 -4 0
A(2)=-2
```
### 編譯與執行指令
```text
$ g++ -std=c++17 -o hw3 main.cpp 
$ ./hw3
```
### 結論
1. Chin以迭代器走訪輸出10 20 30 結果正確。
2. 程式可以用template完成ChainNode、Chain、ChainIterator、Polynomial，且正確完成多項式輸入、輸出、加法、減法、乘法跟求值。
3. 測試案例包含一般情況、同指數係數相消、中間項相消、負係數、輸出結果都正確，複製建構子跟賦值運算子（包含自我賦值f=f），結果都是正確的。
4. 使用環狀鏈結串列加header node完成解構子、複製建構子、賦值運算子；解構時節點不會直接delete，而是由RetNode回收到Available List，再由GetNode重複取用。
5. 假設輸入項指數由大到小排列、沒有重複指數，也沒有係數為0的項，若不符合，加法、減法跟乘法的結果可能會不正確。
## 申論及開發報告
---
這次作業用header Node的環狀鏈串列來儲存多項式，並結合Available List進行節點的記憶體回收。

實作Chain的InserrtBack()時，發現幣薛要先個別處理列讓他變成空的，如果last是空指標，直接執行last->link=newNode空指標會存取錯誤，所以先判斷是否為空串列，如果不是的話才接在last->link。

實作ChainIterator時，我瞭解到為什麼要用Begin()是回傳第一個節點(first)，而End()是傳回空指標，因為迭代起走訪採用錢幣後開的概念，End()代表最後一個節點的下一個位置，當迴圈走到最後一個節點並執行++後，current會變成0，此時xHere!=xEnd就會剛好結速迴圈，這樣就不會漏掉最後一個元素

實作GetNode()時，一開始我把順序寫返了，先執行av=av->link然後x=av，這樣會導致最前面可用的節點直接不見；後來改成先用x=av記住要取出來的節點，在將av一到下一個節點解決。
實作解構子回收時，發現要先用next=p->link記住下一個節點位置，在呼叫RetNode(p)，否則RetNode()會把p->link改成指向av，這樣迴圈會錯亂。

實作operator>>連續輸入時，一開始忘記清空多項式原本資料，造成主程式while(cin>>a>>b>>x)跑到第二組資料時，上一輪就節點沒有回收到Available List，後來在讀取新資料前補上回收就節點的迴圈才成功。

實作operator+、-時，我忘記同指數相加或相減後係數=0的情況，導致輸出線係數為0，最後加入if(cf== 0) {continue;}後結果就對了。

作業有要求使用template實作ChainNode、Chain、ChainIterator、Polynomial，在實作過程實在類別外面定義成員函式會一直忘記加上 `<T>`，還有把friend運算子(>>、<<)寫在類別外導致錯誤，最後有把friend函式寫在`Polynomial<T>`內部，並打av、GetNode()、RetNode()封裝成類別static成員然後初始化。

這次作業我對環狀連結串列指標操作、header Node設計用法、Available List用法更加了解。這次使用鏈結串列不用擔心容量不作或是陣列越界問題，但只要指標賦值的順序寫反或是忘記下一節點，就很容易程式執行錯誤。