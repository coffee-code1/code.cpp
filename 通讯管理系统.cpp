#include<iostream>
#include<vector>
using namespace std;
//打印目录的函数；
void showmeue(){
    cout<<"----------------------"<<endl;
    cout<<"|    1.添加联系人    |"<<endl;
    cout<<"|    2.显示联系人    |"<<endl;
    cout<<"|    3.删除联系人    |"<<endl;
    cout<<"|    4.查找联系人    |"<<endl;
    cout<<"|    5.清空联系人    |"<<endl;
    cout<<"|    0.退出通讯录    |"<<endl;
    cout<<"----------------------"<<endl;
}
//添加联系人的话，要新建一个结构体包含添加人的信息；
typedef struct{
    string name;
    string sex;
    int age;
    string address;
    string phone_num;
}person;
//通讯录的容量，用vector可以动态扩容；
typedef struct{
  vector<person>addressbook;
  int person_num;
}AddressBook;
//添加联系人的函数；
void add_person(AddressBook* p,int person_num){
    person person1;
    cout<<"请输入该联系人的姓名： ";
    cin>>person1.name;
    cout<<"请输入该联系人的性别： ";
    cin>>person1.sex;
    cout<<"请输入该联系人的地址： ";
    cin>>person1.address;
    cout<<"请输入该联系人的年龄： ";
    while(true){//小小优化，防止年龄胡乱输入；
        int age;
        cin>>person1.age;
        age=person1.age;
        if(age<0 || age>150){
            cout<<"输入有误请重新输入："<<endl;
        }
        else{
            break;
        }
    }
     cout<<"请输入该联系人的电话： ";
     cin>>person1.phone_num;
     p->addressbook.push_back(person1);
     p->person_num++;//别忘了加加；
     cout<<"添加完成！！！"<<endl;
     system("pause");
     system("cls");//清屏操作；
}
//显示联系人的函数（打印出来）
void show_person(AddressBook* p,int person_num){
    if(person_num==0){
        cout<<"当前并无联系人，赶紧去添加看看吧！"<<endl;
        system("pause");
    	system("cls");//清屏操作；
        return ;
    }
    for(int i=0;i<person_num;i++){
        cout<<"第"<<i+1<<"位"<<"联系人："<<"姓名："<<p->addressbook[i].name<<" "<<"性别："<<p->addressbook[i].sex<<" "<<" 年龄"
        <<p->addressbook[i].age<<" "<<"地址: "<<p->addressbook[i].address<<" "<<"电话: "<<p->addressbook[i].phone_num<<endl;
    }
    cout<<"当前的通讯录人数："<<person_num<<" ";
    cout<<"显示成功"<<endl;
    system("pause");
    system("cls");//清屏操作；
}
//删除联系人的函数
void delete_person(AddressBook* p,int person_num){
    if(person_num==0){
        cout<<"当前联系人数为0!!!"<<endl;
        return;
    }
    int a;
    cout<<"请输入您要删除的联系人序号,如果您忘记序号可输入'9'进行查看。"<<endl;
    cin>>a;
    if(a==9){
        show_person(p,person_num);
        showmeue();
        cout<<"输入您要删除的联系人序号：";
        cin>>a;
    }
    if(a<=person_num && a>0){
    p->addressbook.erase(p->addressbook.begin()+(a-1));//比起数组这个删除更快
    p->person_num--;//别忘记减去；
    }
    else{
        cout<<"查无此人！"<<endl;
        cout<<"请返回重新输入！"<<endl;
    }
    system("pause");
    system("cls");//清屏操作；

}
//查找联系人的操作函数；
void find_person(AddressBook*p,string name1){
    cout<<"输入你要查找的人名：";
    cin>>name1;
    bool isexit=false;
    for(auto it=p->addressbook.begin();it!=p->addressbook.end();it++){
        if(it->name==name1) {
            cout<<"已找到！"<<endl;
            cout<<"姓名："<<it->name<<" "<<"年龄："<<it->age<<" "<<"性别："<<it->sex<<" "<<"地址："<<it->address
            <<" "<<"电话："<<it->phone_num<<endl;
            isexit=true;
            break;
        }
    }
        if(!isexit) cout<<"查无此人！"<<" "<<"请返回重新输入人名"<<endl;
        system("pause");
        system("cls");//清屏操作；
}
//清空通讯录的操作
void clear_addressbook(AddressBook* p){
    p->addressbook.clear();
    p->person_num=0;
    cout<<"清空成功"<<endl;
    system("pause");
    system("cls");//清屏操作；
}
int main(){
    AddressBook book;//创建通讯录变量；
    book.person_num=0;//初始化人数；
    int x;//x为用户选择的功能；
    do{//用此循环确保至少执行一次，显示菜单；
        showmeue();
        cout<<"输入对应的数字进入相应功能:___"<<endl;
        cin>>x;
        if(x==1){
            add_person(&book,book.person_num);
        }
        else if(x==2){
            show_person(&book,book.person_num);
        }
        else if(x==3){
            delete_person(&book,book.person_num);
        }
        else if(x==4){
            string name;
            find_person(&book,name);
        }
        else if(x==5){
            clear_addressbook(&book);
        }
    }while(x!=0);
    cout<<"欢迎下次使用，如果您喜欢此产品，麻烦点一个好评哦！"<<endl;
}
