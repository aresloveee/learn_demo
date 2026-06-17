//
// Created by Zhang on 2026/1/1.


//我们需要开发一个小型的图书馆管理模块，主要功能需求如下：
//我们需要开发一个小型的图书馆管理模块，主要功能需求如下：
//1. 书籍管理： 能够添加、删除和查找书籍。
//2. 借阅管理： 书籍可以被借出或归还。
//3. 查询功能：
//• 按书名模糊搜索。
//• 按作者查找所有书籍。
//• 列出所有可借阅的书籍。
//4. 数据结构： 需要高效地存储和检索书籍信息。

/*为了满足上述需求，我们将运用以下 C++ 核心特性：
• 面向对象 (OOP):
‣ Book 类：封装书名、作者、ISBN 和借阅状态。
‣ Library 类：封装书籍集合和操作逻辑。
• STL 泛型编程 (GP):
‣ std::vector<Book>：作为书籍的主存储容器。
‣ std::find_if / std::copy_if：用于在容器中查找特定元素（结合 Lambda 表达式）。
‣ std::string：处理文本信息。*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

class Book
{
private:
    std::string BookName;
    std::string BookAuthor;
    int ISBNNumber;
    bool inlib;
public:
    Book(std::string name,std::string author, int number,bool state)
    {
        this->BookName = name;
        this->BookAuthor = author;
        this->ISBNNumber = number;
        this->inlib = state;
    }
    void ModifyState(bool bo)
    {
        this->inlib=bo;
    }
    bool getInLib()
    {
        return this->inlib;
    }
    int getISBNNumber()
    {
        return this->ISBNNumber;
    }
    std::string getBookName()
    {
        return this->BookName;
    }
    std::string getBookAuthor()
    {
        return this->BookAuthor;
    }



};

class Func1
{
    public:
    void operator()(Book &b)
    {
        if (b.getInLib()==true)
        {
            std::cout<<b.getBookName()<<std::endl;
        }
    }
};


class Library
{
private:
    std::vector <Book> booksvector;
public:


    //1.增加书籍
    void AddBooks(std::string name,std::string author,int num,bool bo)
    {
    this->booksvector.push_back(Book(name,author,num,bo));
    }


    //2.删除书籍 (按 ISBN)
    void DeleteBooks(int num)
    {
        this->booksvector.erase(std::remove_if(this->booksvector.begin(),this->booksvector.end(),[num](Book &b){return b.getISBNNumber()==num;}));

    }
    //•3.列出所有可借阅的书籍。
    void PrintBooks()
    {
        std::for_each(this->booksvector.begin(),this->booksvector.end(),Func1());

    }

    //•4.列出所有书籍。
    void PrintBooksAll()
    {
        std::for_each(this->booksvector.begin(),this->booksvector.end(),[](Book &b){std::cout<<b.getBookName()<<std::endl;});

    }

    // 5.按作者查找书籍
    void findBooksbyAuthor(std::string Author)
    {
        bool found = false;
        std::for_each(this->booksvector.begin(),this->booksvector.end(),[Author,&found](Book &b)
        {
            if (b.getBookAuthor()==Author)
            {
                std::cout<<b.getBookName()<<std::endl;
                found=true;
            }
        });
        if (!found)
        {
            std::cout<<"查无此书"<<std::endl;
        }

    }
    //6.借出
    void Lendingbooks(std::string name)

    {
        auto it = std::find_if(this->booksvector.begin(),this->booksvector.end(),[name](Book &b){return b.getBookName()==name;});
        if (it==this->booksvector.end())
        {
            std::cout<<"查无此书"<<std::endl;
        }
        else
        {
            it->ModifyState(false);
        }
    }
    //7.归还
    void ReturnBooks(std::string name)

    {
        auto it = std::find_if(this->booksvector.begin(),this->booksvector.end(),[name](Book &b){return b.getBookName()==name;});
        if (it==this->booksvector.end())
        {
            std::cout<<"此书不是本图书馆的书"<<std::endl;
        }
        else
        {
            it->ModifyState(true);
        }
    }
    //8.显示书籍信息
    void BookPrint(std::string name)
    {
        auto it = std::find_if(this->booksvector.begin(),this->booksvector.end(),[name](Book &b){return b.getBookName()==name;});
        std::cout<<it->getBookName()<<it->getBookAuthor()<<it->getISBNNumber()<<it->getInLib()<<std::endl;
    }

};
void ShowMenu()
{
    std::cout<<"0.退出系统\n1.增加书籍   2.删除书籍 (按 ISBN)\n3.列出所有可借阅的书籍    4.列出所有书籍\n5.按作者查找书籍    6.借出\n7.归还   8.显示书籍信息"<<std::endl;
}
void Operation()
{
    Library library;
    while(true)
    {
        int choice;
        std::cout<<"请输入您的操作数字"<<std::endl;
        std::cin>>choice;

        switch(choice)
        {
        case 1:
            {
                std::cout<<"请按顺序输入您想要添加的书籍的书籍名、作者名"<<std::endl;
                std::string name,author;
                int num;
                std::cin>>name>>author>>num;
                library.AddBooks(name,author,num,true);
                break;
            }
        case 2:
            {
                int num;
                std::cout<<"请输入想要删除书籍的ISBN"<<std::endl;
                std::cin>>num;
                library.DeleteBooks(num);
                break;
            }
        case 3:
            {
                std::cout<<"可借阅的书有"<<std::endl;
                library.PrintBooks();
                break;
            }
        case 4:
            {
                std::cout<<"图书馆的书有"<<std::endl;
                library.PrintBooksAll();
                break;
            }
        case 5:
            {
                std::string author;
                std::cout<<"请输入作者名"<<std::endl;
                std::cin>>author;
                library.findBooksbyAuthor(author);
                break;
            }
        case 6:
            {
                std::string name;
                std::cout<<"请输入书名"<<std::endl;
                std::cin>>name;
                library.Lendingbooks(name);
                break;
            }
        case 7:
            {
                std::string name;
                std::cout<<"请输入书名"<<std::endl;
                std::cin>>name;
                library.ReturnBooks(name);
                break;
            }
        case 8:
            {
                std::string name;
                std::cout<<"请输入书名"<<std::endl;
                std::cin>>name;
                library.BookPrint(name);
                break;
            }
        case 0:
            {
                std::cout<<"欢迎下次使用"<<std::endl;
                return;
            }

        }
    }
    }



int main()
{
    ShowMenu();
    Operation();
    return 0;
}



