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