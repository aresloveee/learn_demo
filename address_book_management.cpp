#define MAX 1000
#include <iostream>
#include <string>
using namespace std;




struct Person
{
    string m_Name;
    string m_Sex;
    int M_Age;
    int m_Phone;
    string m_Addr;

};

struct AddressBook
{
     int m_Size;
    Person AddressbookArry[MAX];
};

void Addperson(AddressBook* abs)
{
    
    if(abs->m_Size<MAX)
    {
        abs->m_Size++;
        string name;
        cout << "请输入姓名" << endl;
        cin >> name;
        abs->AddressbookArry[abs->m_Size-1].m_Name = name;

        string sex;
        cout << "请输入性别" << endl;
        cin >> sex;
        abs->AddressbookArry[abs->m_Size-1].m_Sex = sex;

        int age;
        cout << "请输入年龄" << endl;
        cin >> age;
        abs->AddressbookArry[abs->m_Size-1].M_Age = age;

        int phone;
        cout << "请输入电话" << endl;
        cin >> phone;
        abs->AddressbookArry[abs->m_Size-1].m_Phone = phone;

        string address;
        cout << "请输入地址" << endl;
        cin >> address;
        abs->AddressbookArry[abs->m_Size-1].m_Addr = address;

    }
}

void Showperson(AddressBook*abs)
{
    for (int i = 0; i <abs->m_Size; i++)
    {
        cout << "姓名：" << abs->AddressbookArry[i].m_Name << "性别：" << abs->AddressbookArry[i].m_Sex << "年龄：" << abs->AddressbookArry[i].M_Age << "电话：" << abs->AddressbookArry[i].m_Phone << "住址：" << abs->AddressbookArry[i].m_Addr << endl;
    }
}

int Findperson(AddressBook* abs)

{
    string name;
    cout << "请输入查找的联系人姓名：" << endl;
    cin >> name;
    for (int i = 0; i <abs->m_Size; i++)
    {
        if (name == abs->AddressbookArry[i].m_Name)
        {
            return i;
        }
        
    }
    return -1;
}

void Modify(AddressBook* abs)
{
    int j = Findperson(abs);
    if (j != -1)
    {
        string name;
        cout << "请输入姓名" << endl;
        cin >> name;
        abs->AddressbookArry[j].m_Name = name;

        string sex;
        cout << "请输入性别" << endl;
        cin >> sex;
        abs->AddressbookArry[j].m_Sex = sex;

        int age;
        cout << "请输入年龄" << endl;
        cin >> age;
        abs->AddressbookArry[j].M_Age = age;

        int phone;
        cout << "请输入电话" << endl;
        cin >> phone;
        abs->AddressbookArry[j].m_Phone = phone;

        string address;
        cout << "请输入地址" << endl;
        cin >> address;
        abs->AddressbookArry[j].m_Addr = address;
    }
}


void Searchperson(AddressBook* abs)
{
    int j = Findperson(abs);
    if (j != -1)
    {
        cout << "姓名：" << abs->AddressbookArry[j].m_Name << "性别：" << abs->AddressbookArry[j].m_Sex << "年龄：" << abs->AddressbookArry[j].M_Age << "电话：" << abs->AddressbookArry[j].m_Phone << "住址：" << abs->AddressbookArry[j].m_Addr << endl;
    }
}

void Deleteperson(AddressBook* abs)
{
    
    int j = Findperson(abs);
    if(j!=-1)
    {
        for (; j < abs->m_Size-1; j++)
        {
            abs->AddressbookArry[j] = abs->AddressbookArry[j + 1];
        }
        abs->m_Size--;
    }

}
void ShowMenu()
{
    cout << "欢迎使用通讯录管理系统" << endl;
    cout << "     1.添加联系人    " << endl;
    cout << "     2.显示联系人    " << endl;
    cout << "     3.删除联系人    " << endl;
    cout << "     4.查找联系人    " << endl;
    cout << "     5.修改联系人    " << endl;
    cout << "     6.清空联系人    " << endl;
    cout << "     0.退出通讯录    " << endl;
    cout << "                    " << endl;
}
void Empty(AddressBook* abs)
{
    abs->m_Size = 0;
}
int main()
{
    
    AddressBook abs;
    abs.m_Size = 0;
    int select=-1;
    while (true)
    {
        ShowMenu();
        cout << "请选择您的需求";
        cin >> select;
        switch (select)
        {
        case 0:
            cout << "欢迎下次使用！" << endl;
            return 0;
            break;




        case 1:

            Addperson(&abs);
            break;

        case 2:
            Showperson(&abs);
            break;

        case 3:
            Deleteperson(&abs);
            break;

        case 4:
            Searchperson(&abs);
            break;

        case 5:
            Modify(&abs);
            break;

        case 6:
            Empty(&abs);
            break;


        default:
            cout << "输入错误，请重新选择！" << endl;
            break;

        }

    }

    return 0;

}

