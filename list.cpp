#include<iostream>
#include <windows.h> // 需包含此头文件
// 程序入口main函数内的第一行
using namespace std;

//链表节点
template<typename T>
struct ListNode
{
    T value;//节点值
    ListNode<T>* next;
    ListNode(T val):value(val),next(nullptr){};
};
//链表类
template<class T>
class List
{
public:
    List();//构造函数
    List(const List<T> &list);//拷贝构造函数
    List& operator=(const List<T> &list);//拷贝赋值函数
    void insert_node(int index,const T &val);//增加节点
    void delete_node(int index);//删除节点
    void find_node(const T &val);//查找节点
    void change_node(int index,const T &val);//修改节点数据
    void print_list();//打印链表
    //获得链表长度
    void get_list_length()
    {
        cout<<"链表长度为:"<<this->length<<endl;
    } 
    ~List();//析构函数
private:
    int length;//链表长度
    ListNode<T>* head;//头结点
};
//构造函数
template<typename T>
List<T>::List()
{
    this->head = nullptr;
    this->length = 0;
}
//拷贝构造函数
template<typename T>
List<T>::List(const List<T> &list)
{
    this->head = nullptr;//将待复制链表头结点置空
    this->length = 0;//将链表的长度置空
    if(list->head == nullptr)
    {
        return;
    }
    this->head = new ListNode<T>(list.head->value);
    ListNode<T>* p1 = this->head;
    ListNode<T>* p2 = list.head->next;
    while(p2 != nullptr)
    {
        p1->next = new ListNode<T>(p2->value);
        p1 = p1->next;
        p2 = p2->next;
    }
    p1->next = nullptr;
    this->length = list->length;
}
//拷贝赋值函数
template<typename T>
List<T>& List<T>::operator= (const List<T> &list)
{
    //避免自己复制自己
    if(this == &list)
    {
        return *this;
    }
    //先将链表置空
    ListNode<T>* cur = this->head;
    while(cur != nullptr)
    {
        ListNode<T>* temp = cur;
        cur = cur->next;//先后移，再释放
        delete temp;
    }
    //如果源链表为空
    if(list.head == nullptr)
    {
        return *this;
    }
    //普通情况
    //先复制头结点避免默认构造和随机值
    this->head = new ListNode<T>(list.head->value);
    ListNode<T>* p1 = this->head;
    ListNode<T>* p2 = list.head->next;//指向头结点的下一个节点
    while(p2 != nullptr)
    {
        p1->next = new ListNode<T>(p2->value);
        p1 = p1->next;
        p2 = p2->next;
    }
    p1->next = nullptr;
    this->length = list.length;
    return *this;
}
//添加节点
template<typename T>
void List<T>::insert_node(int index,const T &val)
{
    if(index < 0 || index > this->length)
    {
        throw runtime_error("错误:索引非法");
    }
    //如果链表为空
    if((this->head == nullptr)&&(index == 0))
    {
       this->head = new ListNode<T>(val);
       this->head->next = nullptr;
    }
    //普通情况
    else
    {
        ListNode<T>* newnode = new ListNode<T>(val);
        ListNode<T>* p1 = this->head;
        for(int i=0;i<index-1;i++)
        {
            p1 = p1->next;
        }
        newnode->next = p1->next;
        p1->next = newnode;
    }
    this->length++;
}
//删除节点
template<typename T>
void List<T>:: delete_node(int index)
{
    if(index < 0 || index > this->length)
    {
        throw runtime_error("错误:索引非法");
    }
    //如果链表为空
    if(this->head == nullptr)
    {
       throw runtime_error("错误:链表为空");
    }
    ListNode<T>* cur = this->head;
    ListNode<T>* temp = nullptr;
    //删除头结点
    if(index == 0)
    {
        temp = this->head;//临时存储头结点
        this->head = this->head->next;//将头结点
        delete temp;
    }
    //普通删除
    else{
        for(int i=0;i<index-1;i++)
        {
            cur = cur->next;
        }
        temp = cur->next->next;
        delete cur->next;
        cur->next = temp;
    }
    this->length--;
}
//查找节点
template<typename T>
void List<T>:: find_node(const T &val)
{
    ListNode<T>* cur = this->head;
    int count = 1;
    bool found =false;
    while(cur != nullptr)
    {
        if(cur->value == val)
        {
            cout<<"数据在链表的第"<<count<<"个位置"<<endl;
            found = true;
        }
        cur = cur->next;
        count++;

    }
    if(!found)
    {
        cout<<"未找到"<<endl;
    }

}
//修改节点数据
template<typename T>
void List<T>:: change_node(int index,const T &val)
{
    if(index < 0 || index > this->length)
    {
        throw runtime_error("错误:索引非法");
    }
    ListNode<T>* change_node = this->head;
    for(int i=0;i<index-1;i++)
    {
        change_node = change_node->next;
    }
    change_node->value = val;
    cout<<"修改成功"<<endl;
}
//打印链表
template<typename T>
void List<T>::print_list()
{
    ListNode<T>* cur = this->head;
    while(cur != nullptr)
    {
        cout<<cur->value<<" ";
        cur = cur->next;
    }
    cout<<endl;
}
//析构函数
template<typename T>
List<T>::~List()
{
    //清空链表
    ListNode<T>* cur = this->head;
    while(cur != nullptr)
    {
        ListNode<T>* temp = cur;
        cur = cur->next;//先后移，再释放
        delete temp;
    }
    this->length = 0;
}
int main()
{
    SetConsoleOutputCP(65001); // 将控制台输出编码设为UTF-8
    List<int> list;
    for(int i=0;i<10;i++)
    {
        list.insert_node(i,i+1);
    }
    list.print_list();
    //测试函数insert_node()
    list.insert_node(10,20);
    list.print_list();
    List<int> list2;
    //测试拷贝赋值函数
    list2 = list;
    list2.print_list();
    list2.get_list_length();
    //测试函数delete_node()
    list.delete_node(0);
    list.print_list();
    list.get_list_length();
    list.delete_node(4);
    list.print_list();
    list.get_list_length();
    //测试函数find_node()
    list.find_node(10);
    list.find_node(5);
    //测试函数change_node()
    list.change_node(7,200);
    list.print_list();
    list.get_list_length();
    system("pause");
    return 0;
}